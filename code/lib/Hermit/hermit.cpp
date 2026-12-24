#include "hermit.h"
#include <driver/i2s.h>

#define LANTERN_CHANNEL     0
#define LANTERN_FREQ        100000
#define MIC_PORT            I2S_NUM_0
#define MIC_BLOCK           1024
#define SILENCE_DB          -120.0f

static volatile float sound_level = SILENCE_DB;


// The servos use all eight PWM channels of the ESP32-S3,
// so the lantern is dimmed with the sigma-delta peripheral instead.
static void lanternTask(void*){
    float brightness = 180;
    while (true){
        // Drift towards a new random brightness, with an occasional deeper dip
        float target = random(100) < 8 ? random(70, 120) : random(150, 256);
        int steps = random(3, 9);
        for (int i=0; i<steps; i++){
            brightness += (target - brightness) * 0.3;
            sigmaDeltaWrite(LANTERN_CHANNEL, (uint8_t)brightness);
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }
}

static void micTask(void*){
    static int32_t samples[MIC_BLOCK];
    while (true){
        size_t bytes = 0;
        i2s_read(MIC_PORT, samples, sizeof(samples), &bytes, portMAX_DELAY);
        int count = bytes / sizeof(samples[0]);
        if (count == 0) continue;

        // Remove the constant offset, then take the RMS
        double sum = 0, sum_sq = 0;
        for (int i=0; i<count; i++){
            float value = samples[i] / 2147483648.0f;
            sum += value;
            sum_sq += value * value;
        }
        double mean = sum / count;
        double variance = sum_sq / count - mean * mean;

        // A full-scale sine wave has a variance of 0.5 and reads 0 dB
        float level = variance > 0 ? 10 * log10(variance * 2) : SILENCE_DB;
        sound_level = max(level, SILENCE_DB);
    }
}

static bool micBegin(){
    i2s_config_t config = {};
    config.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX);
    config.sample_rate = MIC_SAMPLE_RATE;
    config.bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT;
    config.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;
    config.communication_format = I2S_COMM_FORMAT_STAND_I2S;
    config.dma_buf_count = 4;
    config.dma_buf_len = 256;

    i2s_pin_config_t pins = {};
    pins.mck_io_num = I2S_PIN_NO_CHANGE;
    pins.bck_io_num = MIC_SCK_PIN;
    pins.ws_io_num = MIC_WS_PIN;
    pins.data_out_num = I2S_PIN_NO_CHANGE;
    pins.data_in_num = MIC_SD_PIN;

    if (i2s_driver_install(MIC_PORT, &config, 0, NULL) != ESP_OK) return false;
    return i2s_set_pin(MIC_PORT, &pins) == ESP_OK;
}

void hermitBegin(){
    sigmaDeltaSetup(LANTERN_PIN, LANTERN_CHANNEL, LANTERN_FREQ);
    xTaskCreatePinnedToCore(lanternTask, "lantern", 2048, NULL, 1, NULL, 0);

    if (micBegin())
        xTaskCreatePinnedToCore(micTask, "mic", 4096, NULL, 1, NULL, 0);
    else
        Serial.println("Microphone setup failed");
}

float readBatteryVolts(){
    uint32_t total = 0;
    for (int i=0; i<16; i++) total += analogReadMilliVolts(BATTERY_PIN);
    return total / 16 / 1000.0 * BATTERY_DIVIDER;
}

int batteryPercentFromVolts(float volts){
    if (volts < BATTERY_MIN_VALID_VOLTS) return -1;
    float percent = (volts - BATTERY_EMPTY_VOLTS) / (BATTERY_FULL_VOLTS - BATTERY_EMPTY_VOLTS) * 100;
    return constrain((int)percent, 0, 100);
}

float readSoundLevel(){
    return sound_level;
}

String hermitStatusJson(){
    float volts = readBatteryVolts();
    return "{\"battery_volts\":" + String(volts, 2) +
           ",\"battery_percent\":" + String(batteryPercentFromVolts(volts)) +
           ",\"sound_db\":" + String(readSoundLevel(), 1) + "}";
}

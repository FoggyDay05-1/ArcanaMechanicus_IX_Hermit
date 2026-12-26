#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <web_template.h>
#include <kame.h>
#include <hermit.h>
#include <config.h>


Kame robot;
WebServer server(80);
String command = "";

String getBatteryIcon(int percent) {
    if (percent > 80)
        return "[█████]";
    else if (percent > 60)
        return "[████ ]";
    else if (percent > 40)
        return "[███  ]";
    else if (percent > 20)
        return "[██   ]";
    else
        return "[█    ]";
}

String generateHTML(String ip, float batteryVolts) {
    int batteryPercent = batteryPercentFromVolts(batteryVolts);
    String html = htmlTemplate;
    html.replace("{{IP}}", ip);
    if (batteryPercent < 0) {
        html.replace("{{BATT_PERCENT}}", "no reading");
        html.replace("{{BATT_ICON}}", "");
    } else {
        html.replace("{{BATT_PERCENT}}", String(batteryPercent) + "% (" + String(batteryVolts, 1) + " V)");
        html.replace("{{BATT_ICON}}", getBatteryIcon(batteryPercent));
    }
    return html;
}

void handleRoot() {
    String ip = WiFi.softAPIP().toString();
    server.send(200, "text/html", generateHTML(ip, readBatteryVolts()));
}

void handleCmd() {
    if (server.hasArg("val")) {
        command = server.arg("val");
        Serial.println("New command: " + command);
    }
    server.send(200, "text/plain", "OK");
}

void handleStatus() {
    server.send(200, "application/json", hermitStatusJson());
}

void spinner(uint32_t ms) {
    uint32_t start = millis();
    while (millis() - start < ms) {
        server.handleClient();
    }
}

void setup() {
    Serial.begin(115200);
    hermitBegin();

    WiFi.mode(WIFI_AP);
    WiFi.softAP(SSID, PASSWORD);
    //WiFi.mode(WIFI_STA);
    //WiFi.begin(SSID, PASSWORD);
    MDNS.begin(HOSTNAME);

    robot.init();
    robot.loadCalibration();
    //robot.setCalibration(servo_calibration);
    robot.home();

    server.on("/", handleRoot);
    server.on("/cmd", handleCmd);
    server.on("/status", handleStatus);
    server.begin();
}

void loop() {
    server.handleClient();
    if (command != "") {
        if (command == "forward") {
            robot.walk(1, 500);
        } else if (command == "left") {
            robot.turnL(1, 500);
        } else if (command == "right") {
            robot.turnR(1, 500);
        } else if (command == "backward") {
            robot.backward(1, 500);
        } else if (command == "hello") {
            robot.hello();
        } else if (command == "jump") {
            robot.jump();
        } else if (command == "pushup") {
            robot.pushUp(2, 2000);
        } else if (command == "dance") {
            robot.dance(1, 500);
        } else if (command == "moonwalk") {
            robot.moonwalkL(1, 500);
        } else if (command == "frontback") {
            robot.frontBack(1, 500);
        } else {
            robot.home();
        }
    }
}
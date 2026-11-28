// MAX30100 ESP8266 WebServer
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <MAX30100_PulseOximeter.h>

#define REPORTING_PERIOD_MS     3000

float BPM, SpO2;

/* Put your SSID & Password */
const char* ssid = "YOUR_WIFI_SSID";          // Enter SSID here
const char* password = "YOUR_WIFI_PASSWORD";  // Enter Password here

PulseOximeter pox;
uint32_t tsLastReport = 0;

ESP8266WebServer server(80);

void setup() {
  Serial.begin(115200);
  pinMode(16, OUTPUT);
  delay(100);

  Serial.println("Connecting to ");
  Serial.println(ssid);

  // Connect to your local Wi-Fi network
  WiFi.begin(ssid, password);

  // Check Wi-Fi is connected to Wi-Fi network
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi Connected..!");
  Serial.print("Got IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handle_OnConnect);
  server.onNotFound(handle_NotFound);

  server.begin();
  Serial.println("HTTP server started");
  Serial.print("Initializing pulse oximeter..");

  if (!pox.begin()) {
    Serial.println("FAILED");
    for (;;);
  } else {
    Serial.println("SUCCESS");
  }
  pox.setIRLedCurrent(MAX30100_LED_CURR_24MA);
}

void loop() {
  server.handleClient();
  pox.update();
  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {

    BPM = pox.getHeartRate();
    SpO2 = pox.getSpO2();

    Serial.print("BPM: ");
    Serial.println(BPM);

    Serial.print("SpO2: ");
    Serial.print(SpO2);
    Serial.println("%");

    Serial.println("*********************************");
    Serial.println();
    tsLastReport = millis();
  }
}

void handle_OnConnect() {
  server.send(200, "text/html", SendHTML(BPM, SpO2));
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not found");
}

String SendHTML(float BPM, float SpO2) {
  String ptr = "<!DOCTYPE html>";
  ptr += "<html>";
  ptr += "<head>";
  ptr += "<title>PULSE OXIMETER</title>";
  ptr += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  ptr += "<style>";
  ptr += "body { background-color: #fff; font-family: Helvetica, sans-serif; color: #333333; font-size: 14px; box-sizing: border-box;}";
  ptr += "#page { margin: 20px; background-color: #fff;}";
  ptr += ".header { padding: 20px;}";
  ptr += ".header h1 { padding-bottom: 0.3em; color: #9a49bf; font-size: 36px; font-weight: bold; text-align: center;}";
  ptr += "h2 { padding-bottom: 0.2em; border-bottom: 1px solid #eee; margin: 2px; text-align: center;}";
  ptr += ".box-full { padding: 20px; border: 1px solid #ddd; border-radius: 1em; box-shadow: 1px 7px 7px 1px rgba(0,0,0,0.4); background: #fff; margin: 20px auto; max-width: 380px;}";
  ptr += ".sensor { margin: 16px 0px; font-size: 2.2rem;}";
  ptr += ".sensor-labels { font-size: 1rem; vertical-align: middle; font-weight: bold;}";
  ptr += "hr { height: 1px; color: #eee; background-color: #eee; border: none;}";
  ptr += "</style>";

  // Ajax Code Start
  ptr += "<script>\n";
  ptr += "setInterval(loadDoc, 1000);\n";
  ptr += "function loadDoc() {\n";
  ptr += "  var xhttp = new XMLHttpRequest();\n";
  ptr += "  xhttp.onreadystatechange = function() {\n";
  ptr += "    if (this.readyState == 4 && this.status == 200) {\n";
  ptr += "      document.body.innerHTML = this.responseText;\n";
  ptr += "    }\n";
  ptr += "  };\n";
  ptr += "  xhttp.open(\"GET\", \"/\", true);\n";
  ptr += "  xhttp.send();\n";
  ptr += "}\n";
  ptr += "</script>\n";
  // Ajax Code END

  ptr += "</head>";
  ptr += "<body>";
  ptr += "<div id='page'>";
  ptr += "<div class='header'>";
  ptr += "<h1><u>WEB SERVER BASED PULSE OXIMETER</u></h1>";
  ptr += "</div>";
  ptr += "<div id='content' align='center'>";
  ptr += "<div class='box-full' align='left'>";
  ptr += "<h2><u>Sensor Data</u></h2>";
  ptr += "<div class='sensors-container'>";

  // For Heart Rate
  ptr += "<p class='sensor'>";
  ptr += "<span style='color:#ed0000'>&#9829;</span>";
  ptr += "<span class='sensor-labels'> Heart Rate: </span>";
  ptr += (int)BPM;
  ptr += "<span class='sensor-labels'> BPM</span>";
  ptr += "</p>";
  ptr += "<hr>";

  // For SpO2
  ptr += "<p class='sensor'>";
  ptr += "<span style='color:#0d05ff'>&#9679;</span>";
  ptr += "<span class='sensor-labels'> SpO2: </span>";
  ptr += (int)SpO2;
  ptr += "<span class='sensor-labels'> %</span>";
  ptr += "</p>";
  ptr += "<hr>";

  ptr += "</div>";
  ptr += "</div>";
  ptr += "</div>";
  ptr += "</div>";
  ptr += "</body>";
  ptr += "</html>";
  return ptr;
}

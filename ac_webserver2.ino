

//==========Kincony AG8==========
#include <EasyWiFiMDNS.h>
#include "WiFi.h"
#include "Arduino.h"
#include "IRremoteESP8266.h"
#include "IRac.h"
#include "IRutils.h"

const int irPin1 = 10;   // BEDROOM AC
const int irPin2 = 9;    //LIVING ROOM AC
//‐‐-------------- Change ssid and pass below to match your network
const char* ssid = "ssid";
const char* password = "pass";

// Static IP
IPAddress local_IP(192, 168, 1, 204);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 0, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

WiFiServer server(80);

IRac ac1(irPin1);  // Midea(BR Furrion Chill Cube 18K)
IRac ac2(irPin2);  // LR Minisplit

void setup_wifi() {
  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
    Serial.println("STA Failed to configure");
  }
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected. IP: " + WiFi.localIP().toString());
  server.begin();
}

void setup_ac(IRac &ac, decode_type_t protocol) {
  ac.next.protocol = protocol;
  ac.next.model = 1;
  ac.next.mode = stdAc::opmode_t::kCool;
  ac.next.celsius = false;  // Fahrenheit
  ac.next.degrees = 68;
  ac.next.fanspeed = stdAc::fanspeed_t::kMedium;
  ac.next.swingv = stdAc::swingv_t::kOff;
  ac.next.swingh = stdAc::swingh_t::kOff;
  ac.next.light = false;
  ac.next.beep = false;
  ac.next.turbo = false;
  ac.next.quiet = false;
  ac.next.sleep = -1;
  ac.next.clean = false;
  ac.next.clock = -1;
  ac.next.power = false;
}

void sendAc(IRac &ac, const char* name) {
  ac.sendAc();
  Serial.printf("%s Sent -> Power:%d Mode:%d Temp:%d Fan:%d Turbo:%d\n",
                name, ac.next.power, ac.next.mode, ac.next.degrees, 
                ac.next.fanspeed, ac.next.turbo);
}

void ac_power(IRac &ac, bool isOn, const char* name) {
  ac.next.power = isOn;
  sendAc(ac, name);
}

void ac_turbo(IRac &ac, bool isOn, const char* name) {
  ac.next.turbo = isOn;
  sendAc(ac, name);
}

void ac_temp_up(IRac &ac, const char* name) {
  if (ac.next.degrees < 90) ac.next.degrees += 1;
  sendAc(ac, name);
}

void ac_temp_down(IRac &ac, const char* name) {
  if (ac.next.degrees > 60) ac.next.degrees -= 1;
  sendAc(ac, name);
}

void ac_fan(IRac &ac, stdAc::fanspeed_t speed, const char* name) {
  ac.next.fanspeed = speed;
  sendAc(ac, name);
}

void ac_mode(IRac &ac, stdAc::opmode_t mode, const char* name) {
  ac.next.mode = mode;
  sendAc(ac, name);
}


const char* html = R"rawliteral(
HTTP/1.1 200 OK
Content-type:text/html

<!DOCTYPE html>
<html>
<head>
  <title>AC Control</title>
  <style>
    body { background-color: black; color: lightgrey; text-align: center; font-family: Arial, sans-serif; }
    h1 { color: #4CAF50; }
    h2 { color: #4CAF50; margin-top: 30px; }
    button { background-color: #333; color: white; border: none; width: 140px; height: 60px; 
             margin: 8px; border-radius: 12px; font-size: 16px; }
    button:hover { background-color: #555; }
    button:active { background-color: #888; }
    .group { margin: 25px 0; }
  </style>
</head>
<body>
  <h1>AC CONTROL</h1>
  

  <h2>BEDROOM AC</h2>
  <div class="group">
    <p>Power</p>
    <a href="/ac1/power/on"><button>ON</button></a>
    <a href="/ac1/power/off"><button>OFF</button></a>
  </div>
  <div class="group">
    <p>Mode</p>
    <a href="/ac1/mode/cool"><button>COOL</button></a>
    <a href="/ac1/mode/heat"><button>HEAT</button></a>
    <a href="/ac1/mode/dry"><button>DRY</button></a>
  </div>
  <div class="group">
    <p>Turbo</p>
    <a href="/ac1/turbo/on"><button>ON</button></a>
    <a href="/ac1/turbo/off"><button>OFF</button></a>
  </div>
  <div class="group">
    <p>Temperature</p>
    <a href="/ac1/temp/up"><button>TEMP UP</button></a>
    <a href="/ac1/temp/down"><button>TEMP DOWN</button></a>
  </div>
  <div class="group">
    <p>Fan Speed</p>
    <a href="/ac1/fan/auto"><button>AUTO</button></a>
    <a href="/ac1/fan/low"><button>LOW</button></a>
    <a href="/ac1/fan/med"><button>MED</button></a>
    <a href="/ac1/fan/high"><button>HIGH</button></a>
  </div>

  <hr style="border: 1px solid #444; margin: 40px 0;">


  <h2>LIVING ROOM AC</h2>
  <div class="group">
    <p>Power</p>
    <a href="/ac2/power/on"><button>ON</button></a>
    <a href="/ac2/power/off"><button>OFF</button></a>
  </div>
  <div class="group">
    <p>Mode</p>
    <a href="/ac2/mode/cool"><button>COOL</button></a>
    <a href="/ac2/mode/heat"><button>HEAT</button></a>
    <a href="/ac2/mode/dry"><button>DRY</button></a>
  </div>
  <div class="group">
    <p>Turbo</p>
    <a href="/ac2/turbo/on"><button>ON</button></a>
    <a href="/ac2/turbo/off"><button>OFF</button></a>
  </div>
  <div class="group">
    <p>Temperature</p>
    <a href="/ac2/temp/up"><button>TEMP UP</button></a>
    <a href="/ac2/temp/down"><button>TEMP DOWN</button></a>
  </div>
  <div class="group">
    <p>Fan Speed</p>
    <a href="/ac2/fan/auto"><button>AUTO</button></a>
    <a href="/ac2/fan/low"><button>LOW</button></a>
    <a href="/ac2/fan/med"><button>MED</button></a>
    <a href="/ac2/fan/high"><button>HIGH</button></a>
  </div>
</body>
</html>
)rawliteral";

void execute(const String& command) {
  if (command.indexOf("GET /ac1/power/on") != -1) ac_power(ac1, true, "Midea");
  else if (command.indexOf("GET /ac1/power/off") != -1) ac_power(ac1, false, "Midea");

  else if (command.indexOf("GET /ac1/turbo/on") != -1) ac_turbo(ac1, true, "Midea");
  else if (command.indexOf("GET /ac1/turbo/off") != -1) ac_turbo(ac1, false, "Midea");

  else if (command.indexOf("GET /ac1/temp/up") != -1) ac_temp_up(ac1, "Midea");
  else if (command.indexOf("GET /ac1/temp/down") != -1) ac_temp_down(ac1, "Midea");

  else if (command.indexOf("GET /ac1/fan/auto") != -1) ac_fan(ac1, stdAc::fanspeed_t::kAuto, "Midea");
  else if (command.indexOf("GET /ac1/fan/low") != -1) ac_fan(ac1, stdAc::fanspeed_t::kLow, "Midea");
  else if (command.indexOf("GET /ac1/fan/med") != -1) ac_fan(ac1, stdAc::fanspeed_t::kMedium, "Midea");
  else if (command.indexOf("GET /ac1/fan/high") != -1) ac_fan(ac1, stdAc::fanspeed_t::kHigh, "Midea");

  else if (command.indexOf("GET /ac1/mode/cool") != -1) ac_mode(ac1, stdAc::opmode_t::kCool, "Midea");
  else if (command.indexOf("GET /ac1/mode/heat") != -1) ac_mode(ac1, stdAc::opmode_t::kHeat, "Midea");
  else if (command.indexOf("GET /ac1/mode/dry") != -1) ac_mode(ac1, stdAc::opmode_t::kDry, "Midea");
  else if (command.indexOf("GET /ac1/mode/fan") != -1) ac_mode(ac1, stdAc::opmode_t::kFan, "Midea");
  else if (command.indexOf("GET /ac1/mode/auto") != -1) ac_mode(ac1, stdAc::opmode_t::kAuto, "Midea");


  else if (command.indexOf("GET /ac2/power/on") != -1) ac_power(ac2, true, "TCL");
  else if (command.indexOf("GET /ac2/power/off") != -1) ac_power(ac2, false, "TCL");

  else if (command.indexOf("GET /ac2/turbo/on") != -1) ac_turbo(ac2, true, "TCL");
  else if (command.indexOf("GET /ac2/turbo/off") != -1) ac_turbo(ac2, false, "TCL");

  else if (command.indexOf("GET /ac2/temp/up") != -1) ac_temp_up(ac2, "TCL");
  else if (command.indexOf("GET /ac2/temp/down") != -1) ac_temp_down(ac2, "TCL");

  else if (command.indexOf("GET /ac2/fan/auto") != -1) ac_fan(ac2, stdAc::fanspeed_t::kAuto, "TCL");
  else if (command.indexOf("GET /ac2/fan/low") != -1) ac_fan(ac2, stdAc::fanspeed_t::kLow, "TCL");
  else if (command.indexOf("GET /ac2/fan/med") != -1) ac_fan(ac2, stdAc::fanspeed_t::kMedium, "TCL");
  else if (command.indexOf("GET /ac2/fan/high") != -1) ac_fan(ac2, stdAc::fanspeed_t::kHigh, "TCL");

  else if (command.indexOf("GET /ac2/mode/cool") != -1) ac_mode(ac2, stdAc::opmode_t::kCool, "TCL");
  else if (command.indexOf("GET /ac2/mode/heat") != -1) ac_mode(ac2, stdAc::opmode_t::kHeat, "TCL");
  else if (command.indexOf("GET /ac2/mode/dry") != -1) ac_mode(ac2, stdAc::opmode_t::kDry, "TCL");
  else if (command.indexOf("GET /ac2/mode/fan") != -1) ac_mode(ac2, stdAc::opmode_t::kFan, "TCL");
  else if (command.indexOf("GET /ac2/mode/auto") != -1) ac_mode(ac2, stdAc::opmode_t::kAuto, "TCL");
}

void run_server() {
  WiFiClient client = server.accept();
  if (!client) return;

  String currentLine = "";
  bool isFirstLine = true;

  while (client.connected()) {
    if (client.available()) {
      char c = client.read();
      Serial.write(c);

      if (c == '\n') {
        if (currentLine.length() == 0) {
          client.print(html);
          break;
        } else {
          if (isFirstLine) {
            execute(currentLine);
            isFirstLine = false;
          }
          currentLine = "";
        }
      } else if (c != '\r') {
        currentLine += c;
      }
    }
  }
  client.stop();
}

void setup() {
  Serial.begin(115200);
  
  pinMode(irPin1, OUTPUT);
  pinMode(irPin2, OUTPUT);
  
  setup_ac(ac1, decode_type_t::MIDEA);
  setup_ac(ac2, decode_type_t::TCL112AC);
  
  setup_wifi();

  if (!MDNS.begin("ac")) { 
    Serial.println("Error setting up mDNS responder!");
  } else {
    Serial.println("mDNS responder started: http://ac.local");
  }// This let's you use ac.local instead of typing IP address 192.168.1.204
}

void loop() {
  run_server();
}
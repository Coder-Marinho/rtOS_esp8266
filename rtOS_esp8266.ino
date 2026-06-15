#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP8266WiFi.h>


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_SDA 14  // D6
#define OLED_SCL 12  // D5
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

String command = "";
String statusBar; 
String mainScreen; 
String ssid;
String passwordWifi;

void alertBar(String alert);
void clear();
void printFormated(String msg);
void wifiManager();
void echo();
//WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  delay(2000); // evita lixo do boot

  Serial.println();
  Serial.println("Iniciando...");

  Serial.println();
  Serial.println(WiFi.localIP());



  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    while(true);
  }

  display.clearDisplay();
  display.display();


}

void loop() {
  
  
  display.display();
  delay(2000);

  

  while (Serial.available()) {
    
    char c = Serial.read();

    if (c == '\n'){
      command.trim();

      if (command == "nmcli"){
          wifiManager();
      }

      else if (command == "clear"){
        clear();
      }

      else if (command == "echo") {   // quando apertar Enter
        echo();
      }

      command = "";
    }
    else{
      command += c;
    }

    }
  }


void wifiManager(){
//  const char* ssid;
//  const char* password;

  WiFi.mode(WIFI_STA);


  
  const char* ssidMsg = ("Insira o nome (ssid) da rede Wi-fi no serial monitor:");
  const char* passwordMsg = ("Insira a senha no serial monitor:");

  
  
  alertBar("Network Manager CLI");

  mainScreen = "Insert SSID:";

  Serial.println(ssidMsg);
  drawScreen(mainScreen);
  
  while(!Serial.available());
  ssid = Serial.readStringUntil('\n');

  Serial.println(passwordMsg);
  mainScreen = "Insert SSID:";
  drawScreen(mainScreen);


  while(!Serial.available());
  passwordWifi = Serial.readStringUntil('\n');

  ssid.trim();
  passwordWifi.trim();

  WiFi.begin(ssid.c_str(), passwordWifi.c_str());
  
  Serial.println("Iniciando WiFi");

  int contador = 0;

  mainScreen = "Conectado";

  Serial.print("Conectando");
  drawScreen(mainScreen);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");

    contador++;

    if(contador>30){
      Serial.println("\nFalha ao conectar");
      alertBar("Falha ao conectar");
      break;
    }
  }

  Serial.println();
  Serial.println(WiFi.localIP());

    alertBar(WiFi.localIP().toString());



}

void echo(){
  String text = "";
   while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {   // quando apertar Enter
      printFormated(text);
      text = "";
    } else {
      text += c;
    }
  }
}

void clear(){
  display.clearDisplay();
}

void drawScreen(){
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  //status bar
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(statusBar);

  //main screen
  display.setTextSize(1);
  display.setCursor(0, 20);
  display.print(mainScreen);

  display.display();
}

void alertBar(String alert){
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(alert);
  display.display();
}

void printFormated(String msg) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println(msg);
  display.display();
}
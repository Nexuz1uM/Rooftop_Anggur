#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

#define RXD2  16 
#define TXD2  17 

 

float humidity,temperature,conductivity,ph,nitrogen,phosphorus,potassium;

const char* ssid = "Farhan";
const char* password = "55443322";

const char* apiUrl = "https://farhan8818.pythonanywhere.com/api/ingest";
const char* apiKey = "4f9a-6c3e-9b2a-7c8d-1f4e";

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600, SERIAL_8N1, RXD2, TXD2);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
}

void loop() {
  
  read_send_NPK(0x01);
  delay(5000);
  read_send_NPK(0x04);
  delay(5000); // send every 10 seconds
}

void read_send_NPK(byte addr){
  if (WiFi.status() == WL_CONNECTED) {

    WiFiClientSecure client;
    client.setInsecure(); // skip TLS cert validation

    HTTPClient http;
    http.begin(client, apiUrl);

    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-API-Key", apiKey);

    StaticJsonDocument<256> doc;
    if (addr == 0x01)
    {
      read_NPK1();
    }
    if (addr == 0x04)
    {
      read_NPK2();
    }
    doc["mcu_id"] = "client_1";
    doc["sensor_id"] = addr;
    doc["temperature"] = temperature;
    doc["humidity"] = humidity;
    doc["conductivity"] = conductivity;
    doc["ph"] = ph;
    doc["nitrogen"] = nitrogen;
    doc["phosphorus"] = phosphorus;
    doc["potassium"] = potassium;
    
    String payload;
    serializeJson(doc, payload);

    int httpResponseCode = http.POST(payload);

    Serial.print("HTTP response: ");
    Serial.println(httpResponseCode);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println(response);
    }

    http.end();
  }
}

void read_NPK1(){

  byte humi[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x01, 0x84, 0x0a}; 
  byte temp[] = {0x01, 0x03, 0x00, 0x01, 0x00, 0x01, 0xd5, 0xca}; 
  byte cond[] = {0x01, 0x03, 0x00, 0x02, 0x00, 0x01, 0x25, 0xca}; 
  byte phph[] = {0x01, 0x03, 0x00, 0x03, 0x00, 0x01, 0x74, 0x0a}; 
  byte nitro[] = {0x01, 0x03, 0x00, 0x04, 0x00, 0x01, 0xc5, 0xcb}; 
  byte phos[] = {0x01, 0x03, 0x00, 0x05, 0x00, 0x01, 0x94, 0x0b}; 
  byte pota[] = {0x01, 0x03, 0x00, 0x06, 0x00, 0x01, 0x64, 0x0b}; 
  byte values[11];
  
  for (uint8_t i = 0; i < sizeof(humi); i++ ) Serial1.write( humi[i]); //HUMIDITY
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  humidity = int(values[3]<<8|values[4]); 
  humidity = humidity/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(temp); i++ ) Serial1.write( temp[i]); //TEMPERATURE
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  temperature = int(values[3]<<8|values[4]); 
  temperature = temperature/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(cond); i++ ) Serial1.write( cond[i]); //CONDUCTIVITY
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  conductivity = int(values[3]<<8|values[4]); 
  conductivity = conductivity/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(phph); i++ ) Serial1.write( phph[i]); //PH
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  ph = int(values[3]<<8|values[4]); 
  ph = ph/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(nitro); i++ ) Serial1.write( nitro[i]); //NITROGEN
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  nitrogen = int(values[3]<<8|values[4]); 
  nitrogen = nitrogen/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(phos); i++ ) Serial1.write( phos[i]); //PHOSPHORUS
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  phosphorus = int(values[3]<<8|values[4]); 
  phosphorus = phosphorus/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(pota); i++ ) Serial1.write( pota[i]); //POTASSIUM
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  potassium = int(values[3]<<8|values[4]); 
  potassium = potassium/10;
  delay(100);
}
void read_NPK2(){

  byte humi[] = {0x03, 0x03, 0x00, 0x00, 0x00, 0x01, 0x85, 0xe8}; 
  byte temp[] = {0x03, 0x03, 0x00, 0x01, 0x00, 0x01, 0xd4, 0x28}; 
  byte cond[] = {0x03, 0x03, 0x00, 0x02, 0x00, 0x01, 0x24, 0x28}; 
  byte phph[] = {0x03, 0x03, 0x00, 0x03, 0x00, 0x01, 0x75, 0xe8}; 
  byte nitro[] = {0x03, 0x03, 0x00, 0x04, 0x00, 0x01, 0xc4, 0x29}; 
  byte phos[] = {0x03, 0x03, 0x00, 0x05, 0x00, 0x01, 0x95, 0xe9}; 
  byte pota[] = {0x03, 0x03, 0x00, 0x06, 0x00, 0x01, 0x65, 0xe9}; 
  byte values[11];
  
  for (uint8_t i = 0; i < sizeof(humi); i++ ) Serial1.write( humi[i]); //HUMIDITY
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  humidity = int(values[3]<<8|values[4]); 
  humidity = humidity/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(temp); i++ ) Serial1.write( temp[i]); //TEMPERATURE
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  temperature = int(values[3]<<8|values[4]); 
  temperature = temperature/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(cond); i++ ) Serial1.write( cond[i]); //CONDUCTIVITY
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  conductivity = int(values[3]<<8|values[4]); 
  conductivity = conductivity/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(phph); i++ ) Serial1.write( phph[i]); //PH
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  ph = int(values[3]<<8|values[4]); 
  ph = ph/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(nitro); i++ ) Serial1.write( nitro[i]); //NITROGEN
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  nitrogen = int(values[3]<<8|values[4]); 
  nitrogen = nitrogen/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(phos); i++ ) Serial1.write( phos[i]); //PHOSPHORUS
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  phosphorus = int(values[3]<<8|values[4]); 
  phosphorus = phosphorus/10;
  delay(100);

  for (uint8_t i = 0; i < sizeof(pota); i++ ) Serial1.write( pota[i]); //POTASSIUM
  Serial1.flush();
  delay(100);
  for (byte i = 0; i < 7; i++) { 
      values[i] = Serial1.read(); 
     } 
  potassium = int(values[3]<<8|values[4]); 
  potassium = potassium/10;
  delay(100);
}

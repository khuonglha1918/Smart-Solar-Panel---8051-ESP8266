#include <ESP8266WiFi.h> // For ESP8266
#include <PubSubClient.h>
//#include <ArduinoJson.h>
#include <SoftwareSerial.h>

#define TX_PIN 5 //D1
#define RX_PIN 4 //D2

#define clk_adc 14 //D5

SoftwareSerial mySerial(RX_PIN, TX_PIN); // RX, TX

const char* ssid = "FAI'S EXAM 2.4GHz";
const char* password = "Fptacademy@2023";
const char* token = "gGRNhXh2v9Ut85wTCHIl";

const int lightPin1 = 12; // Change this to your LED pin number
const int lightPin2 = 14; //ESP8266
//const int lightPin2 = 12; //ESP32
WiFiClient espClient;
PubSubClient client(espClient);


// void setup_wifi() 
// {
//   WiFi.begin(ssid, password);


//   while (WiFi.status() != WL_CONNECTED) 
//   {
//     delay(500);
//     Serial.print(".");
//   }
//   Serial.println("");
//   Serial.println("Connected to Wifi");
// }


// void callback(char* topic, byte* payload, unsigned int length) 
// {
//   String payloadStr;
//   for (unsigned int i = 0; i < length; i++) 
//   {
//     payloadStr += (char)payload[i];
//   }


//   DynamicJsonDocument doc(256);
//   DeserializationError error = deserializeJson(doc, payloadStr);
//   if (error) 
//   {
//     return;
//   }


//   // Extract the "params" value and "method"
//   bool state = doc["params"];
//   String method = doc["method"];

//   if (method == "setLight1")
//   {
//     if (state)
//     {
//       client.publish("v1/devices/me/attributes", "{\"value1\": \"true\"}");
//       mySerial.println("OnLed1\n");
//       Serial.println("Led 1 On");
//       if (mySerial.available()) 
//       {
//         String received = mySerial.readStringUntil('\n');
//         Serial.print("Received from 8051: ");
//         Serial.println(received);
//       }
//     }
//     else 
//     {
//       client.publish("v1/devices/me/attributes", "{\"value1\": \"false\"}");
//       mySerial.println("OffLed1\n");
//       Serial.println("Led 1 Off");
//       if (mySerial.available()) 
//       {
//         String received = mySerial.readStringUntil('\n');
//         Serial.print("Received from 8051: ");
//         Serial.println(received);
//       }
//     }
    
//   }

//   if (method == "setLight2")
//   {
//     if (state)
//     {
//       client.publish("v1/devices/me/attributes", "{\"value2\": \"true\"}");
//       mySerial.println("OnLed2\n");
//       Serial.println("Led 2 On");
//       if (mySerial.available()) 
//       {
//         String received = mySerial.readStringUntil('\n');
//         Serial.print("Received from 8051: ");
//         Serial.println(received);
//       }
//     }
//     else
//     {
//       client.publish("v1/devices/me/attributes", "{\"value2\": \"false\"}");
//       mySerial.println("OffLed2\n");
//       Serial.println("Led 2 Off");
//       if (mySerial.available()) 
//       {
//         String received = mySerial.readStringUntil('\n');
//         Serial.print("Received from 8051: ");
//         Serial.println(received);
//       }
//     }
//   }
// }

// void reconnect() 
// {
//   while (!client.connected()) 
//   {
//     if (client.connect("ESP8266Client", token, NULL)) 
//     {
//       client.subscribe("v1/devices/me/rpc/request/+");
//       Serial.println("Connected to ThingsBoard");
//       Serial.println("Connected to Thiên Ân");
//     } 
//     else 
//     {
//       delay(5000);
//     }
//   }
// }

void setup() 
{
  // put your setup code here, to run once:
  Serial.begin(9600);
  mySerial.begin(9600);
  // setup_wifi();
  // client.setServer("thingsboard.cloud", 1883);
  // client.setCallback(callback);


  // pinMode(lightPin1, OUTPUT);
  // pinMode(lightPin2, OUTPUT);
  pinMode(clk_adc, OUTPUT);
}

void loop() 
{
  // put your main code here, to run repeatedly:
  digitalWrite(clk_adc, HIGH);
  delayMicroseconds(1);
  digitalWrite(clk_adc, LOW);
  delayMicroseconds(1);

  // if (!client.connected()) 
  // {
  //   reconnect();
  // }
  // client.loop();
  // // digitalWrite(lightPin1, LOW);
  // // delay(300);
  // // digitalWrite(lightPin1, HIGH);
  // // delay(300);
  // if (mySerial.available()) 
  // {
  //   String received = mySerial.readStringUntil('\n');
  //   received.trim();
  //   if (received == "OnLed1")
  //   {
  //     client.publish("v1/devices/me/attributes", "{\"value1\": \"true\"}");
      
  //   }
  //   else if (received == "OffLed1") 
  //   {
  //     client.publish("v1/devices/me/attributes", "{\"value1\": \"false\"}");
  //   }

  //   if (received == "OnLed2")
  //   {
  //     client.publish("v1/devices/me/attributes", "{\"value2\": \"true\"}");
      
  //   }
  //   else if (received == "OffLed2") 
  //   {
  //     client.publish("v1/devices/me/attributes", "{\"value2\": \"false\"}");
  //   }
  // }
}


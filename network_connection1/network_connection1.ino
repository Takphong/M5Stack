#include <M5CoreS3.h>
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiMulti.h>
#include <HTTPClient.h>

#define RLED 0                 // pin "D3" --> RED LED
#define GLED 4                 // pin "D2" --> GREEN LED
#define BLED 5                 // pin "D1" --> BLUE LED

char ssid[] = "「JAITP」";  // my network SSID (you must change it)
char pass[] = "UseThisWhenNoWifi";      // enter a valid value for a network password
int keyIndex = 0;              // your network key Index number (needed only for WEP)
int status = WL_IDLE_STATUS;

WiFiServer server(8001);       // port

void printWifiStatus() {
  // print the SSID of the network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your WiFi shield's IP address:
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  // print the received signal strength:
  long rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.print(rssi);
  Serial.println(" dBm");

  // print where to go in a browser:
  Serial.print("To see this page in action, open a browser to http://");
  Serial.println(ip);
}

void setup() {
  M5.begin(); //Init M5Core.
  M5.Lcd.fillScreen(WHITE); //Set the screen background color to white.

  // put your setup code here, to run once:
  Serial.begin(115200); // initialize serial communication
  delay(10);
  pinMode(RLED, OUTPUT); // set the LED's pin mode
  pinMode(GLED, OUTPUT);
  pinMode(BLED, OUTPUT);
  digitalWrite(RLED, LOW);
  digitalWrite(GLED, LOW);
  digitalWrite(BLED, LOW);

  // Connect to WiFi network
  Serial.println();
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  server.begin(); // start the web server on port 8001
  printWifiStatus(); // you're connected now, so print out the status
}

void loop() {
  WiFiClient client = server.available(); // listen for incoming requests

  if (client) { // if you get a new client connection
    Serial.println("new client"); // print a message out the serial port
    String currentLine = "";      // make a String object to hold incoming data

    while (client.connected()) {    // loop while the client's connected
      if (client.available()) {     // if there's bytes to read from the client
        char c = client.read();     // read a byte, then
        Serial.write(c);            // print it out the serial monitor

        if (c == '\n') {            // if the byte is a newline character
          // if the current line is blank, you got two newline characters in a row.
          // that's the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println();

            //Header title
            client.print("<!DOCTYPE html><html><head>");
            client.print("<title>Takphong Zaza007</title>");
            client.print("</head><body>");

            client.print("<h1>Takphong Zaza007</h1>");
            client.print("<hr>");

            // the content of the HTTP response follows the header:
            client.print("<a href=\"/Pin/D3/HIGH\">Switch RED LED ON</a>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<a href=\"/Pin/D3/LOW\">Switch RED LED OFF</a><br>");
            client.print("<br>");
            client.print("<a href=\"/Pin/D2/HIGH\">Switch GREEN LED ON</a>&nbsp;&nbsp;&nbsp; <a href=\"/Pin/D2/LOW\">Switch GREEN LED OFF</a><br>");
            client.print("<br>");
            client.print("<a href=\"/Pin/D1/HIGH\">Switch BLUE LED ON</a>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<a href=\"/Pin/D1/LOW\">Switch BLUE LED OFF</a><br>");
            client.print("<br>");

            client.println(); // The HTTP response ends with another blank line
            break;            // break out of the while loop
          } else {
            currentLine = ""; // if you got a newline, then clear current Line
          }
        } else if (c != '\r') {
          currentLine += c; // if you got anything else but a carriage return, add it to the line
        }

        // Check a client request to control LEDs and M5 LCD Screen
        if (currentLine.endsWith("GET /Pin/D3/HIGH")) {
          digitalWrite(RLED, HIGH);
          digitalWrite(GLED, LOW);
          digitalWrite(BLED, LOW);
          M5.Lcd.fillScreen(RED);
        }
        
        if (currentLine.endsWith("GET /Pin/D3/LOW")) {
          digitalWrite(RLED, LOW);
          M5.Lcd.fillScreen(WHITE);
        }

        if (currentLine.endsWith("GET /Pin/D2/HIGH")) {
          digitalWrite(RLED, LOW);
          digitalWrite(GLED, HIGH);
          digitalWrite(BLED, LOW);
          M5.Lcd.fillScreen(GREEN);
        }

        if (currentLine.endsWith("GET /Pin/D2/LOW")) {
          digitalWrite(GLED, LOW);
          M5.Lcd.fillScreen(WHITE);
        }

        if (currentLine.endsWith("GET /Pin/D1/HIGH")) {
          digitalWrite(RLED, LOW);
          digitalWrite(GLED, LOW);
          digitalWrite(BLED, HIGH);
          M5.Lcd.fillScreen(BLUE);
        }

        if (currentLine.endsWith("GET /Pin/D1/LOW")) {
          digitalWrite(BLED, LOW);
          M5.Lcd.fillScreen(WHITE);
        }
      }
    }
    // close the connection:
    client.stop();
    Serial.println("client disconnected");
  }
}
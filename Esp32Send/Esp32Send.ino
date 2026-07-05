// WiFi Clint Demo1 by Min => Auto Send and Command Receive

#include <WiFi.h>

// ** Start WiFi Config Zone
char ssid[] = "kan2.4G";
char pass[] = "0837747897";

const char* host = "192.168.1.44";
const uint16_t port = 2000;
// ** End WiFi Config Zone

unsigned long previousMillis = 0;
long SendTime = 2000; // เวลาในการส่งทุกๆ 2000 ms (2 วินาที)
WiFiClient client;

void setup() 
{
  Serial.begin(115200);  //Initialize serial

  WiFi.mode(WIFI_STA);

  Serial.println("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) 
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");

  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("Your Local IP address is: ");
  Serial.println(WiFi.localIP()); /*Print the Local IP*/
  Serial.print("MAC address: ");
  Serial.println(WiFi.macAddress());

  previousMillis = millis();
}

void SendInfo()
{
  // สุ่มตัวเลขตั้งแต่ 0 ถึง 10 (random(11) จะได้ค่า 0-10)
  int randomNum = random(11); 
  String Info = String(randomNum);
  
  client.println(Info);
  
  // แสดงผลทาง Serial Monitor ว่าส่งค่าอะไรไป
  Serial.print("Sent random number: ");
  Serial.println(Info);
}

void loop() 
{
  Serial.print("Connecting to ");
  Serial.println(host);

  if (client.connect(host, port)) {
    Serial.println("Connected to server");

    String message = "Hello from ESP-32 client!";
    client.println(message);
    Serial.print("Sent: ");
    Serial.println(message);

    while (client.connected() || client.available()) 
    {
      unsigned long currentMillis = millis();
      
      // ส่งข้อมูลเมื่อเวลาผ่านไปทุกๆ 2 วินาที
      if ((currentMillis - previousMillis) >= SendTime)
      {
        previousMillis = currentMillis;
        SendInfo();
      }

      // ตรวจสอบข้อความตอบกลับจาก Server
      if (client.available()) 
      {
        String response = client.readStringUntil('#');
        Serial.print("Received from server: ");
        Serial.println(response);
        client.println("ok");

        // ข้อควรระวัง: readStringUntil('#') จะตัดตัว '#' ออกไป 
        // ดังนั้นค่าที่ได้จะเป็น "on" หรือ "off" เพียวๆ ครับ
        if (response == "on")
          Serial.println("Motor ON");
        else if (response == "off")
            Serial.println("Motor OFF");
          else
            Serial.println("Command Error!");
      }
    }

    client.stop();
    Serial.println("Disconnected from server");
  } else 
  {
    Serial.println("Connection failed");
    delay(2000); // หน่วงเวลา 2 วินาทีก่อนพยายามเชื่อมต่อใหม่ ป้องกันการวนลูปเร็วเกินไป
  }
}
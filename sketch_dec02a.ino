// กำหนดขาที่จะใช้เชื่อมต่อกับ STM32
// เช็คที่บอร์ด ESP32-S3 ของคุณว่าเสียบสายที่ขาเลขอะไร (GPIO)


#define BLYNK_TEMPLATE_ID "TMPL637jIi9H9"
#define BLYNK_TEMPLATE_NAME "projEmbed"
#define BLYNK_AUTH_TOKEN "zViu9ZB1x-iwEBybrJVdQyFxeBg_8-Kn"
// --- ตั้งค่า WiFi ---
#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "iPhone ของ ";
char pass[] = "00000000";



#define RX_PIN 18  // ให้สาย TX ของ STM32 มาเข้าที่ขานี้
#define TX_PIN 17  // ให้สาย RX ของ STM32 มาเข้าที่ขานี้

BlynkTimer timer;
String inputString = "";
bool stringComplete = false;
bool isAlertSent = false;

void setup() {
  // 1. Serial หลัก (USB) เอาไว้ดูผลในคอมพิวเตอร์
  // หมายเหตุ: สำหรับ ESP32-S3 บางบอร์ดต้องเปิดโหมด USB CDC On Boot ในเมนู Tools
  Serial.begin(115200);
  delay(1000); 
  Serial.println("ESP32-S3 Ready...");

  // 2. Serial1 ที่จะคุยกับ STM32 (Hardware Serial)
  // รูปแบบ: Serial1.begin(baud_rate, config, rx_pin, tx_pin);
  // ความเร็วต้องตรงกับ STM32 (9600)
  Serial1.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  
  Serial.println("Waiting for data from STM32...");
}

void checkSTM32Data() {
  
  if (Serial1.available()) {
    // อ่านข้อมูลจนจบประโยค (\n)
    String message = Serial1.readStringUntil('\n');
    message.trim(); // ตัดช่องว่างหัวท้ายออก

    // เช็คว่าข้อความขึ้นต้นด้วยคำว่า "Light:" หรือไม่?
    // เพราะ STM32 เราส่งมาว่า "Light: 4095"
    if (message.startsWith("Light:")) {
      
      // ตัดคำว่า "Light:" ออก (6 ตัวอักษรแรก) เพื่อเอาแต่ตัวเลข
      // substring(7) คือเริ่มเอาตั้งแต่ตัวอักษรที่ 7 เป็นต้นไป (เว้นวรรคหลัง : นับเป็นตัวที่ 6)
      String valueStr = message.substring(7); 
      
      // แปลง String เป็นตัวเลข (Integer)
      int lightValue = valueStr.toInt();
      float lightPercent = (lightValue*100)/4095;

      // ปริ้นท์ดูในคอมเพื่อเช็ค
      Serial.print("Sending to Blynk V0(Light): ");
      Serial.println(lightPercent);

      // --- ส่งค่าขึ้น Blynk (ที่ช่อง V0) ---
      Blynk.virtualWrite(V0, lightPercent);
      if (lightValue > 3500) {
        if (isAlertSent == false) {
          Serial.println("NOTIFICATION Alert!");
          Blynk.logEvent("notification", "อันตราย! High LightValue แล้ว");
          isAlertSent = true; 
          Blynk.virtualWrite(V3, isAlertSent);
        }
      }

      
    }

    
    //Temperature part.
      if (message.startsWith("Temp:")) {
      String valueStr = message.substring(6); 
      int tempValue = valueStr.toInt();

      Serial.print("Sending to Blynk V1(Temp): ");
      Serial.println(tempValue);

      // --- ส่งค่าขึ้น Blynk (ที่ช่อง V0) ---
      Blynk.virtualWrite(V1, tempValue);
      if (tempValue > 30) {
        if (isAlertSent == false) {
          Serial.println("NOTIFICATION Alert!");
          Blynk.logEvent("notification", "อันตราย! High Temp แล้ว");
          isAlertSent = true; 
          Blynk.virtualWrite(V3, isAlertSent);
        }
      }
    }

    
     if (message.startsWith("Humid:")) {
      
      String valueStr = message.substring(7); 
      float humidValue = valueStr.toFloat();

      
      if (humidValue > 60.0) {
        if (isAlertSent == false) {
          Serial.println("NOTIFICATION Alert!");
          Blynk.logEvent("notification", "อันตราย! High humid แล้ว");
          isAlertSent = true; 
          Blynk.virtualWrite(V3, isAlertSent);
        }
      }
      // ปริ้นท์ดูในคอมเพื่อเช็ค
      Serial.print("Sending to Blynk V2(Humid): ");
      Serial.println(humidValue);

      // --- ส่งค่าขึ้น Blynk (ที่ช่อง V0) ---
      Blynk.virtualWrite(V2, humidValue);
    }

    //Button part
     if (message.startsWith("Button:")) {
      String valueStr = message.substring(8); 
      int buttonValue = valueStr.toInt();
        if (isAlertSent == true && buttonValue == 0) {
          isAlertSent = false; 
          Blynk.virtualWrite(V3, isAlertSent);
        }
      // ปริ้นท์ดูในคอมเพื่อเช็ค
      Serial.print("Sending to Blynk V3(Button): ");
      Serial.println(buttonValue);
      Serial.println("Solving Problem ");
    }


 
  }
    
}
void loop() {
  Blynk.run();
  
  // เช็คข้อมูลจาก STM32
  checkSTM32Data();
  // เช็คว่ามีข้อมูลส่งมาจาก STM32 ทาง Serial1 ไหม

  }

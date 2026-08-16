#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// أقطاب متباعدة جداً عن بعضها لمنع التلامس وآمنة تماماً عند التشغيل
const int RELAY_SWITCH  = 25;  // المرحل 1: سويتش
const int RELAY_FLASHER = 14;  // المرحل 2: إشارات
const int RELAY_STARTER = 32;  // المرحل 3: سلف
const int RELAY_KILL    = 23;  // المرحل 4: إطفاء

char receivedChar;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("Motorcycle_Control"); 

  pinMode(RELAY_SWITCH, OUTPUT);
  pinMode(RELAY_FLASHER, OUTPUT);
  pinMode(RELAY_STARTER, OUTPUT);
  pinMode(RELAY_KILL, OUTPUT);

  // إطفاء جميع المرحلات عند البدء (HIGH = OFF)
  digitalWrite(RELAY_SWITCH, HIGH);
  digitalWrite(RELAY_FLASHER, HIGH);
  digitalWrite(RELAY_STARTER, HIGH);
  digitalWrite(RELAY_KILL, HIGH);

  // اطبع عنوان الـ MAC الخاص بالشريحة (تحتاجه في شاشة الدخول بالتطبيق)
  Serial.print("عنوان MAC للاقتران: ");
  Serial.println(SerialBT.getBtAddressString());
}

void loop() {
  if (SerialBT.available()) {
    receivedChar = SerialBT.read();
    
    switch (receivedChar) {
      
      // فتح السويتش + رمشتين قصيرتين
      case 'O': 
        digitalWrite(RELAY_SWITCH, LOW); 
        digitalWrite(RELAY_FLASHER, LOW); delay(200); digitalWrite(RELAY_FLASHER, HIGH); delay(200);
        digitalWrite(RELAY_FLASHER, LOW); delay(200); digitalWrite(RELAY_FLASHER, HIGH);
        break;
        
      // قفل السويتش + رمشة طويلة
      case 'F': 
        digitalWrite(RELAY_SWITCH, HIGH); 
        digitalWrite(RELAY_FLASHER, LOW); delay(1000); digitalWrite(RELAY_FLASHER, HIGH);
        break;
        
      case 'E': // إطفاء المحرك
        digitalWrite(RELAY_KILL, LOW);
        delay(1000);
        digitalWrite(RELAY_KILL, HIGH);
        break;
        
      case 'S': // ضغط زر السلف
        digitalWrite(RELAY_STARTER, LOW);
        break;
        
      case '8': // رفع الإصبع عن السلف
        digitalWrite(RELAY_STARTER, HIGH);
        break;
    }
  }
}

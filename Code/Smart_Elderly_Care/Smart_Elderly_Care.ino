#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <virtuabotixRTC.h> 

LiquidCrystal_I2C lcd(0x27, 20, 4); 
virtuabotixRTC myRTC(D6, D7, D8); 
const int buzzerPin = D5;

String days[] = {"", "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
String messages[10] = {
  " HAVE A NICE DAY ", "  STAY HEALTHY   ", "  YOU ARE LOVED  ", " DONT FORGET H2O ", " SMILE EVERYDAY  ",
  "   GOOD HEALTH   ", "  TIME TO RELAX  ", "  HAPPY FAMILY   ", " TAKE CARE ALWAYS", " ENJOY YOUR DAY  "
};

byte heartBig[8]   = {0x00, 0x0A, 0x1F, 0x1F, 0x1F, 0x0E, 0x04, 0x00}; 
byte heartSmall[8] = {0x00, 0x00, 0x0A, 0x0E, 0x0E, 0x04, 0x00, 0x00}; 
byte bell[8]       = {0x04, 0x0E, 0x0E, 0x0E, 0x1F, 0x00, 0x04, 0x00}; 
byte clockIcon[8]  = {0x00, 0x0E, 0x15, 0x17, 0x11, 0x0E, 0x00, 0x00}; 
byte block[8]      = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; // กล่องสี่เหลี่ยมตันๆ (ไว้ทำ Loading)

void setup() {
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  lcd.init();
  lcd.backlight();
  
  lcd.createChar(0, heartBig);
  lcd.createChar(1, heartSmall);
  lcd.createChar(2, bell);
  lcd.createChar(3, clockIcon);
  lcd.createChar(4, block);

  // --- Intro: Loading Bar Animation (ความเท่ระดับ 10) ---
  lcd.setCursor(2, 1);
  lcd.print("SYSTEM STARTING");
  lcd.setCursor(0, 2);
  
  // วิ่งหลอดโหลด 20 ช่อง
  for(int i=0; i<20; i++) {
    lcd.write(4); // พิมพ์กล่องสี่เหลี่ยม
    delay(50);    // ความเร็วการวิ่ง
    // เสียงประกอบเบาๆ
    if(i%2==0) { digitalWrite(buzzerPin, HIGH); delay(10); digitalWrite(buzzerPin, LOW); } 
  }
  delay(500);
  lcd.clear();
  
  // *** ถ้าเวลายังไม่ตรง เอา // ออกเพื่อตั้งค่า ***
  // myRTC.setDS1302Time(00, 31, 14, 7, 31, 1, 2026); 
}

void loop() {
  myRTC.updateTime(); 

  // Sleep Mode
  bool isNight = (myRTC.hours >= 20 || myRTC.hours < 6);
  bool alarm = (myRTC.hours == 8 || myRTC.hours == 12 || myRTC.hours == 18) && (myRTC.minutes == 0);

  if (isNight && !alarm) lcd.noBacklight(); 
  else lcd.backlight();   

  if (alarm && myRTC.seconds < 30) { 
    showAlarmScreen();
  } 
  else {
    showNormalScreen();
  }
  
  delay(1000);
}

void showNormalScreen() {
  // Line 1: ข้อความหมุนเวียน
  int msgIndex = myRTC.seconds / 6; 
  lcd.setCursor(0, 0);
  lcd.print(messages[msgIndex]); 

  // Line 2: เวลา
  lcd.setCursor(6, 1);
  if(myRTC.hours < 10) lcd.print("0");
  lcd.print(myRTC.hours);
  lcd.print(":");
  if(myRTC.minutes < 10) lcd.print("0");
  lcd.print(myRTC.minutes);
  lcd.print(":"); 
  if(myRTC.seconds < 10) lcd.print("0");
  lcd.print(myRTC.seconds); 

  // Line 3: วันที่
  lcd.setCursor(3, 2);
  lcd.print(days[myRTC.dayofweek]); 
  lcd.print(" ");
  if(myRTC.dayofmonth < 10) lcd.print("0");
  lcd.print(myRTC.dayofmonth);
  lcd.print("/");
  if(myRTC.month < 10) lcd.print("0");
  lcd.print(myRTC.month);
  lcd.print("/");
  lcd.print(myRTC.year);

  // Line 4: Smart Dashboard
  lcd.setCursor(0, 3);
  if (myRTC.seconds % 10 < 5) {
    lcd.print(" ");
    if(myRTC.seconds % 2 == 0) lcd.write(0); else lcd.write(1); 
    
    if (myRTC.hours >= 5 && myRTC.hours < 12) lcd.print(" GOOD MORNING ");
    else if (myRTC.hours >= 12 && myRTC.hours < 17) lcd.print(" GOOD AFTERNOON ");
    else if (myRTC.hours >= 17 && myRTC.hours < 20) lcd.print("  GOOD EVENING  ");
    else lcd.print("  SWEET DREAMS  ");
    
    if(myRTC.seconds % 2 == 0) lcd.write(0); else lcd.write(1); 
  } 
  else {
    lcd.write(3); 
    lcd.print(" NEXT MED: ");
    String nextTime = "08:00";
    if (myRTC.hours < 8) nextTime = "08:00";
    else if (myRTC.hours < 12) nextTime = "12:00";
    else if (myRTC.hours < 18) nextTime = "18:00";
    else nextTime = "08:00"; 
    lcd.print(nextTime);
    lcd.print("  ");
  }
}

// --- หน้าจอเตือนแบบระบุชื่อมื้ออาหาร (Smart Meal) ---
void showAlarmScreen() {
  lcd.backlight(); 
  if (myRTC.seconds % 2 == 0) lcd.noDisplay(); else lcd.display();

  lcd.setCursor(0, 0);
  // เช็คว่ามื้อไหน แล้วขึ้นชื่อมื้อนั้น
  if (myRTC.hours == 8)      lcd.print("!! BREAKFAST MEDS !!");
  else if (myRTC.hours == 12) lcd.print("!!  LUNCH MEDS    !!");
  else if (myRTC.hours == 18) lcd.print("!!  DINNER MEDS   !!");
  else                        lcd.print("!! TIME FOR MEDS  !!"); // กันเหนียว
  
  lcd.setCursor(0, 1);
  lcd.write(2); lcd.print(" PLEASE TAKE PILL "); lcd.write(2); 
  lcd.setCursor(2, 2);
  lcd.print("DRINK WARM WATER"); 
  lcd.setCursor(0, 3);
  lcd.write(0); lcd.print(" LOVE & CARE "); lcd.write(0);

  beep();
}

void beep() {
  digitalWrite(buzzerPin, HIGH);
  delay(150);
  digitalWrite(buzzerPin, LOW);
  delay(100);
  digitalWrite(buzzerPin, HIGH);
  delay(150);
  digitalWrite(buzzerPin, LOW);
  delay(600); 
}
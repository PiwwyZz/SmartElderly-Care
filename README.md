# 🏥 Smart Medicine Reminder System (ระบบแจ้งเตือนทานยาอัจฉริยะ)

![Platform](https://img.shields.io/badge/Platform-NodeMCU%20ESP8266-blue)
![Language](https://img.shields.io/badge/Language-C%2B%2B%20%2F%20Arduino-orange)
![Status](https://img.shields.io/badge/Status-Completed-success)

ระบบแจ้งเตือนการทานยาสำหรับผู้สูงอายุ ที่มาพร้อมกับหน้าจอ Smart Dashboard และระบบแจ้งเตือนตามมื้ออาหาร (Breakfast/Lunch/Dinner) พัฒนาเพื่อช่วยดูแลคนที่คุณรักให้ทานยาตรงเวลา

## ✨ Features (คุณสมบัติเด่น)

- **🕒 Real-Time Clock:** แสดงเวลาและวันที่แม่นยำด้วยโมดูล DS1302 (มีแบตเตอรี่สำรอง)
- **💊 Smart Meal Alert:** แจ้งเตือนระบุชื่อมื้ออาหาร (เช้า/กลางวัน/เย็น) พร้อมคำแนะนำให้ดื่มน้ำอุ่น
- **🖥️ Smart Dashboard:** หน้าจอ LCD 20x4 แสดงคำทักทายตามช่วงเวลา, ไอคอนหัวใจเต้น, และเวลานัดหมายยาครั้งถัดไป
- **🌙 Sleep Mode:** ระบบปิดไฟหน้าจออัตโนมัติในช่วง 20:00 - 06:00 น. เพื่อประหยัดพลังงาน
- **🚨 Visual & Audio:** แจ้งเตือนผ่านเสียง Buzzer และหน้าจอกะพริบ (Flash) เพื่อดึงดูดความสนใจ

## 🛠️ Hardware Requirements (อุปกรณ์ที่ใช้)

| Component | Description | Pin Connection |
|-----------|-------------|----------------|
| **Microcontroller** | NodeMCU V3 (ESP8266) | - |
| **RTC Module** | DS1302 (Timekeeping) | CLK->D6, DAT->D7, RST->D8 |
| **Display** | LCD 2004 (I2C Module) | SDA->D2, SCL->D1 |
| **Audio** | Active Buzzer (3.3V) | Positive->D5 |
| **Power** | 4x AA Battery Holder | Vin / GND |

## 📦 Libraries Used

โปรเจกต์นี้ต้องติดตั้งไลบรารีผ่าน Arduino IDE Library Manager:
1. `LiquidCrystal_I2C` by Frank de Brabander
2. `virtuabotixRTC` by Christer Neilson

## 🚀 How to Use

1. ต่อวงจรตามตาราง Pin Connection ด้านบน
2. เปิดไฟล์ `Smart_Elderly_Care.ino` ด้วย Arduino IDE
3. ติดตั้ง Driver CH340 และเลือกบอร์ด `NodeMCU 1.0 (ESP-12E)`
4. ตั้งค่าเวลาปัจจุบันในโค้ดส่วน `setup()` (ทำครั้งแรก)
5. Upload โค้ดลงบอร์ด


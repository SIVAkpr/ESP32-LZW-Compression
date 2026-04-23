# ESP32 LZW File Compression

## 📌 Overview
This project implements **LZW (Lempel-Ziv-Welch) lossless compression** on an **ESP32-WROOM microcontroller**.

The system reads a `.txt` file stored in ESP32 flash memory (LittleFS), compresses it using LZW, and then decompresses it to verify correctness.

---

## 🚀 Features
- File-based compression using ESP32
- LZW dictionary-based compression
- Decompression and verification
- No SD card required (uses LittleFS)
- Real-time output via Serial Monitor

---

## 🧠 Algorithm Used
### LZW (Lempel-Ziv-Welch)
- Lossless compression technique
- Uses a dynamically built dictionary
- Replaces repeated patterns with shorter codes

---

## ⚙️ Hardware Requirements
- ESP32-WROOM (ESP32 Dev Module)
- USB Cable
- Laptop with Arduino IDE

---

## 💻 Software Requirements
- Arduino IDE
- ESP32 Board Package
- LittleFS support

---

## 📁 File Structure
📝 Sample Input File

`data/input.txt`
e.g. ABABABABABABABABABBAS

---

## 🔧 Setup & Execution Steps

### Step 1: Install ESP32 Board
- Open Arduino IDE
- Go to Preferences
- Add:
  https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json

---

### Step 2: Install Board
- Tools → Board → Boards Manager
- Search "ESP32"
- Install

---

### Step 3: Select Board
- Tools → Board → ESP32 Dev Module

---

### Step 4: Upload Code
- Open `.ino` file
- Click Upload

---

### Step 5: Upload File System
- Ensure `data/input.txt` exists
- Use LittleFS uploader tool
- Upload filesystem

(first check does you have .vsix file in C:\Users\(USER_NAME)\.arduinoIDE\plugins\
   if not available download from "https://github.com/earlephilhower/arduino-littlefs-upload/releases" under "Assert"

---

### Step 6: Open Serial Monitor
- Baud rate: 115200
- Press RESET

---

## 📈 Results
- Successfully compressed and decompressed text
- Achieved lossless reconstruction
- Demonstrated embedded implementation of LZW

---

## ⚠️ Limitations
- Works with small files due to memory limits
- Not optimized for large-scale compression
- Designed for educational/demo purposes

## 📌 Conclusion
This project demonstrates how classical compression algorithms like LZW can be implemented on embedded systems such as ESP32, even with limited resources.

---

## 👨‍💻 Author
Sivabalan R

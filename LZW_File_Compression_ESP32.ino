#include <Arduino.h>
#include "LittleFS.h"

#define MAX_DICT_SIZE 512
#define MAX_CODES 512

struct DictEntry {
  String str;
  int code;
};

DictEntry compressDict[MAX_DICT_SIZE];
DictEntry decompressDict[MAX_DICT_SIZE];

int compressedCodes[MAX_CODES];
int compressedCount = 0;

// -------------------- File Read --------------------
String readFile(const char * path) {
  File file = LittleFS.open(path, "r");
  if (!file || file.isDirectory()) {
    Serial.println("Failed to open file");
    return "";
  }

  String content = "";
  while (file.available()) {
    content += (char)file.read();
  }
  file.close();

  content.trim(); // remove newline/spaces at ends
  return content;
}

// -------------------- Dictionary Init --------------------
int initCompressDictionary() {
  for (int i = 0; i < 256; i++) {
    compressDict[i].str = String((char)i);
    compressDict[i].code = i;
  }
  return 256;
}

int initDecompressDictionary() {
  for (int i = 0; i < 256; i++) {
    decompressDict[i].str = String((char)i);
    decompressDict[i].code = i;
  }
  return 256;
}

// -------------------- Dictionary Search --------------------
int findInCompressDict(String s, int dictSize) {
  for (int i = 0; i < dictSize; i++) {
    if (compressDict[i].str == s) {
      return compressDict[i].code;
    }
  }
  return -1;
}

String findInDecompressDict(int code, int dictSize) {
  for (int i = 0; i < dictSize; i++) {
    if (decompressDict[i].code == code) {
      return decompressDict[i].str;
    }
  }
  return "";
}

// -------------------- LZW Compression --------------------
int lzwCompress(String input, int outputCodes[]) {
  int dictSize = initCompressDictionary();
  String w = "";
  int outIndex = 0;

  for (int i = 0; i < input.length(); i++) {
    char c = input[i];
    String wc = w + c;

    if (findInCompressDict(wc, dictSize) != -1) {
      w = wc;
    } else {
      if (w != "") {
        outputCodes[outIndex++] = findInCompressDict(w, dictSize);
      }

      if (dictSize < MAX_DICT_SIZE) {
        compressDict[dictSize].str = wc;
        compressDict[dictSize].code = dictSize;
        dictSize++;
      }

      w = String(c);
    }
  }

  if (w != "") {
    outputCodes[outIndex++] = findInCompressDict(w, dictSize);
  }

  return outIndex;
}

// -------------------- LZW Decompression --------------------
String lzwDecompress(int codes[], int codeCount) {
  if (codeCount <= 0) return "";

  int dictSize = initDecompressDictionary();

  String result = "";
  String w = findInDecompressDict(codes[0], dictSize);
  result += w;

  for (int i = 1; i < codeCount; i++) {
    int k = codes[i];
    String entry;

    if (k < dictSize) {
      entry = findInDecompressDict(k, dictSize);
    } else if (k == dictSize) {
      entry = w + w[0];
    } else {
      return "DECOMPRESSION_ERROR";
    }

    result += entry;

    if (dictSize < MAX_DICT_SIZE) {
      decompressDict[dictSize].str = w + entry[0];
      decompressDict[dictSize].code = dictSize;
      dictSize++;
    }

    w = entry;
  }

  return result;
}

// -------------------- Print Codes --------------------
void printCompressedCodes(int codes[], int count) {
  Serial.println("Compressed Output Codes:");
  for (int i = 0; i < count; i++) {
    Serial.print(codes[i]);
    Serial.print(" ");
  }
  Serial.println();
}

// -------------------- Setup --------------------
void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("=======================================");
  Serial.println("ESP32 LZW File Compression Demo");
  Serial.println("=======================================");

  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS mount failed");
    return;
  }

  Serial.println("LittleFS mounted successfully");

  String inputText = readFile("/input.txt");

  if (inputText == "") {
    Serial.println("File empty or not found.");
    return;
  }

  Serial.print("Original Input Text: ");
  Serial.println(inputText);

  Serial.print("Original Length: ");
  Serial.println(inputText.length());

  compressedCount = lzwCompress(inputText, compressedCodes);

  printCompressedCodes(compressedCodes, compressedCount);

  Serial.print("Number of Compressed Codes: ");
  Serial.println(compressedCount);

  String decompressedText = lzwDecompress(compressedCodes, compressedCount);

  Serial.print("Decompressed Text: ");
  Serial.println(decompressedText);

  if (inputText == decompressedText) {
    Serial.println("Verification: SUCCESS");
  } else {
    Serial.println("Verification: FAILED");
  }

  float ratio = (float)inputText.length() / (float)compressedCount;
  Serial.print("Compression Ratio (approx): ");
  Serial.println(ratio, 2);

}

void loop() {
}
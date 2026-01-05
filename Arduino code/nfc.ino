#include <Wire.h>
#include <Adafruit_PN532.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <TimeLib.h>
#include <WiFiUdp.h>
#include <NTPClient.h>

// PN532 configuration
#define PN532_IRQ (2) // D1
#define PN532_RESET (3) // D2

Adafruit_PN532 nfc(PN532_IRQ, PN532_RESET);
const char* ssid = "JAFFERALLAJ";
const char* password = "9843190040";
const char* serverUrl = "http://192.168.1.6:5000/save_nfc_data";
const char* transactionUrl = "http://192.168.1.6:5000/save_transaction";

WiFiClient wifiClient;
WiFiUDP udp;
NTPClient timeClient(udp, "pool.ntp.org", 3600, 60000); 

void connectToWiFi() {
    Serial.print("\nConnecting to WiFi\n");
    WiFi.begin(ssid, password);
    int retryCount = 0;
    while (WiFi.status() != WL_CONNECTED && retryCount < 10) {
        delay(500);
        Serial.print(".");
        retryCount++;
    }
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWiFi connected successfully...!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\nFailed to connect to WiFi. Restarting...");
        ESP.restart();
    }
}

bool initializeNFC() {
    uint32_t versionData = nfc.getFirmwareVersion();
    if (!versionData) {
        Serial.println("PN532 NFC board not found. Please check it....");
        return false;
    }
    nfc.SAMConfig();
    return true;
}

String readNFCData() {
    uint8_t uid[] = {0, 0, 0, 0, 0, 0, 0};
    uint8_t uidLength;
    if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength)) {
        Serial.println("----------------------------------------");
        Serial.println("\nNFC tag detected...!");
        String uidData = "";
        for (uint8_t i = 0; i < uidLength; i++) {
            uidData += String(uid[i], HEX);
        }
        // Gather additional data
        String cardType = "Type A"; // Assuming MIFARE card
        String uidLengthStr = String(uidLength);
        String expirationDate = "08/29"; // Example expiration date
        
        // Get current date and time from NTP
        timeClient.update();
        time_t currentTime = timeClient.getEpochTime();
        
        String dateTime = String(day(currentTime)) + "/" + String(month(currentTime)) + "/" + String(year(currentTime)) + " " + 
                          String(hour(currentTime)) + ":" + String(minute(currentTime)) + ":" + String(second(currentTime));
        
        // Print all details
        Serial.print("NFC UID: ");
        Serial.println(uidData);
        Serial.print("Card Type: ");
        Serial.println(cardType);
        Serial.print("UID Length: ");
        Serial.println(uidLengthStr);
        Serial.print("Expiration Date: ");
        Serial.println(expirationDate);
        Serial.print("Date and Time: ");
        Serial.println(dateTime);
        
        // Format data for sending
        return uidData + "," + cardType + "," + uidLengthStr + "," + expirationDate + "," + dateTime;
    }
    return ""; // Return empty if no UID detected
}

bool sendDataToServer(const String &nfcData) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin(wifiClient, serverUrl);
        http.addHeader("Content-Type", "application/x-www-form-urlencoded");

        String postData = "nfc_data=" + nfcData;
        int httpResponseCode = http.POST(postData);

        if (httpResponseCode > 0) {
            String response = http.getString();
            Serial.print("Server Response: ");
            Serial.println(response);
            http.end();
            return true;
        } else {
            Serial.print("\nHTTP POST failed, Error Code: ");
            Serial.println(httpResponseCode);
            http.end();
            return false;
        }
    } else {
        Serial.println("WiFi Disconnected...");
        return false;
    }
}
void getUserData(uint8_t *data, uint8_t maxLength) {
    Serial.println("---------------------------------------");
    Serial.println("Enter Your NFC data for the NFC tag:");
    while (Serial.available() == 0) {
        delay(10);  // Wait until data is available
    }
    
    String input = Serial.readStringUntil('-');  // Read input up to newline
    uint8_t length = min((uint8_t)input.length(), maxLength);

    for (uint8_t i = 0; i < length; i++) {
        data[i] = input[i];
    }
    for (uint8_t i = length; i < maxLength; i++) {
        data[i] = 0;  // Pad with zeros if input is less than 16 characters
    }
    Serial.print("Data to be written: ");
    Serial.println(input);
}

// Function to handle NFC writing
void handleNFC() {
    uint8_t uid[7];
    uint8_t uidLength;
    uint8_t data[16];

    // Get user data input
    getUserData(data, sizeof(data));

    // Detect and read NFC UID
    if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength)) {
        Serial.print("NFC Tag detected with UID:");
        for (uint8_t i = 0; i < uidLength; i++) {
            Serial.print(" 0x"); Serial.print(uid[i], HEX);
        }
        Serial.println();

        // Write data to NFC tag
    if (nfc.mifareclassic_WriteDataBlock(4, data)) { // Write to block 4
            Serial.println("Data written successfully...");
            Serial.println("---------------------------------------");
        } else {
            Serial.println("Failed to write data...");
        }
    } else {
        Serial.println("No NFC tag found.");
    }
}

bool sendTransactionToServer(const String &nfcData, const String &amount) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin(wifiClient, transactionUrl);
        http.addHeader("Content-Type", "application/x-www-form-urlencoded");

        String postData = "nfc_data=" + nfcData + "&amount=" + amount;
        int httpResponseCode = http.POST(postData);

        if (httpResponseCode > 0) {
            String response = http.getString();
          
            http.end();
            return true;
        } else {
            Serial.print("\nHTTP POST failed, Error Code: ");
            Serial.println(httpResponseCode);
            http.end();
            return false;
        }
    } else {
        Serial.println("WiFi Disconnected...");
        return false;
    }
}

void handleTransactionMode() {
    while (true) {
        Serial.println("Enter the amount to send (or) type 'back' to return:");
        while (Serial.available() == 0) {
            delay(10);
        }
        String amount = Serial.readStringUntil('\n');

        if (amount == "back") {
            Serial.println("Returning to main menu...");
            break;
        }

        String uidData = readNFCData();
        if (uidData != "") {
            if (sendTransactionToServer(uidData, amount)) {
                Serial.println("Card swipe successfully...!");
            } else {
                Serial.println("Failed to send transaction.");
            }
        } else {
            Serial.println("No NFC tag detected.");
        }
    }
}

void handleReadingMode() {
    while (true) {
        Serial.println("Press any key to start NFC reading (or) type 'back' to return:");
        while (Serial.available() == 0) {
            delay(10);
        }
        String input = Serial.readStringUntil('\n');

        if (input == "back") {
            Serial.println("Returning to main menu...");
            break;
        }

        String uidData = readNFCData();
        if (uidData != "") {
            if (!sendDataToServer(uidData)) {
                Serial.println("Failed to send NFC data to server.");
            } else {
                Serial.println("NFC data sent successfully!");
                Serial.println("---------------------------------------");
            }
        } else {
            Serial.println("No NFC tag detected.");
        }
        delay(2000);
    }
}

void handleWritingMode() {
    while (true) {
        Serial.println("Enter data to write (or) type 'back' to return:");
        while (Serial.available() == 0) {
            delay(10);
        }
        String input = Serial.readStringUntil('\n');

        if (input == "back") {
            Serial.println("Returning to main menu...");
            break;
        }

        uint8_t data[16];
        uint8_t length = min((uint8_t)input.length(), (uint8_t)16);
        for (uint8_t i = 0; i < length; i++) {
            data[i] = input[i];
        }
        for (uint8_t i = length; i < 16; i++) {
            data[i] = 0;
        }

          if (nfc.mifareclassic_WriteDataBlock(4, data)) {
            Serial.println("Data written successfully to NFC tag.");
        } else {
            Serial.println("Failed to write data to NFC tag.");
        }
    }
}

void setup() {
    Serial.begin(9600);
    connectToWiFi();
    nfc.begin();
    if (!initializeNFC()) {
        Serial.println("NFC initialization failed.");
        while (0);
    }
    timeClient.begin();
    timeClient.update();
    Serial.println("NFC initialized. Ready for options.");
}

void loop() {
    Serial.println("---------------------------------------");
    Serial.println("Select an option:\n1 - NFC Reading\n2 - NFC Writing\n3 - NFC Transaction");
    Serial.println("---------------------------------------");
    while (Serial.available() == 0) {
        delay(10);
    }
    char choice = Serial.read();

    if (choice == '1') {
        Serial.println("Starting NFC reading program...");
        handleReadingMode();
    } else if (choice == '2') {
        Serial.println("Starting NFC writing program...");
        handleWritingMode();
    } else if (choice == '3') {
        Serial.println("Starting NFC transaction program...");
        handleTransactionMode();
    } else {
        Serial.println("Invalid option. Please try again.");
    }
}

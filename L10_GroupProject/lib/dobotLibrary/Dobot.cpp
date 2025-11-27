#include "Dobot.h"

Dobot::Dobot() {
    // Using pins 2 and 3 for SoftwareSerial as specified
    softSerial = new SoftwareSerial(2, 3); // RX, TX
}

void Dobot::begin(long baudRate) {
    softSerial->begin(baudRate);
}

void Dobot::commandFrame(byte data[], int len) {
    sendBytes(data, len);
}

void Dobot::sendBytes(byte data[], int len) {
    for (int i = 0; i < len; i++) {
        softSerial->write(data[i]);
    }
}

void Dobot::printPose() {
    // Command to get current pose (GetPose command)
    byte getPoseCmd[] = {0xAA, 0xAA, 2, 10, 1, 0, 0, 0, 0, 244};
    commandFrame(getPoseCmd, sizeof(getPoseCmd));
    
    // Read and print response
    delay(100); // Wait for response
    while (softSerial->available()) {
        byte response = softSerial->read();
        Serial.print("0x");
        if (response < 16) Serial.print("0"); // Leading zero
        Serial.print(response, HEX);
        Serial.print(" ");
    }
    Serial.println();
}

bool Dobot::waitForResponse(int timeout) {
    unsigned long startTime = millis();
    while (millis() - startTime < timeout) {
        if (softSerial->available()) {
            return true;
        }
    }
    return false;
}
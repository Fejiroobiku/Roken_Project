#include <Arduino.h>
#include "Config.h"
#include <Dobot.h>

Dobot dobot;

// State variables
bool isHomed = false;
int currentBlock = 0;

void setup() {
    // Initialize PC serial communication for debugging
    Serial.begin(115200);
    
    // Initialize software serial for Dobot communication
    dobot.begin(9600);
    
    // Crucial delay to avoid reset issues when opening Serial Monitor
    Serial.println("Initializing... DO NOT OPEN SERIAL MONITOR YET!");
    Serial.println("Waiting 5 seconds for Serial Monitor...");
    delay(5000);
    Serial.println("Ready! Serial Monitor is now active.");
    Serial.println("=== Dobot Storage/Retrieval System ===");
    
    // Display menu
    printMenu();
}

void loop() {
    if (Serial.available()) {
        char command = Serial.read();
        processCommand(command);
    }
}

void printMenu() {
    Serial.println();
    Serial.println("=== COMMAND MENU ===");
    Serial.println("H - Home Arm");
    Serial.println("P - Print Current Pose");
    Serial.println("S - Test Suction Cup");
    Serial.println("1 - Store Block to Position 1");
    Serial.println("2 - Retrieve Block from Position 1");
    Serial.println("3 - Store Block to Position 2");
    Serial.println("4 - Retrieve Block from Position 2");
    Serial.println("5 - Store Block to Position 3");
    Serial.println("6 - Retrieve Block from Position 3");
    Serial.println("A - Auto Demo Sequence");
    Serial.println("M - Show this Menu");
    Serial.println("====================");
}

void processCommand(char cmd) {
    switch(toupper(cmd)) {
        case 'H':
            homeArm();
            break;
        case 'P':
            printCurrentPose();
            break;
        case 'S':
            testSuction();
            break;
        case '1':
            storeBlock(1);
            break;
        case '2':
            retrieveBlock(1);
            break;
        case '3':
            storeBlock(2);
            break;
        case '4':
            retrieveBlock(2);
            break;
        case '5':
            storeBlock(3);
            break;
        case '6':
            retrieveBlock(3);
            break;
        case 'A':
            autoDemo();
            break;
        case 'M':
            printMenu();
            break;
        default:
            Serial.println("Unknown command. Press 'M' for menu.");
    }
}

void homeArm() {
    Serial.println("Homing Dobot arm...");
    byte homeCmd[] = {0xAA, 0xAA, 6, 31, 1, 0, 0, 0, 0, 224};
    dobot.commandFrame(homeCmd, sizeof(homeCmd));
    delay(5000);
    isHomed = true;
    Serial.println("Homing complete!");
}

void printCurrentPose() {
    Serial.println("Getting current pose...");
    dobot.printPose();
}

void testSuction() {
    Serial.println("Testing suction cup: ON");
    setSuctionCup(true);
    delay(2000);
    Serial.println("Testing suction cup: OFF");
    setSuctionCup(false);
}

void storeBlock(int storagePosition) {
    if (!isHomed) {
        Serial.println("Error: Arm not homed! Press 'H' first.");
        return;
    }
    
    Serial.print("Storing block to position ");
    Serial.println(storagePosition);
    
    float targetX, targetY, targetZ;
    
    // Select storage position coordinates
    switch(storagePosition) {
        case 1:
            targetX = STORAGE1_X; targetY = STORAGE1_Y; targetZ = STORAGE1_Z;
            break;
        case 2:
            targetX = STORAGE2_X; targetY = STORAGE2_Y; targetZ = STORAGE2_Z;
            break;
        case 3:
            targetX = STORAGE3_X; targetY = STORAGE3_Y; targetZ = STORAGE3_Z;
            break;
        default:
            Serial.println("Invalid storage position!");
            return;
    }
    
    pickAndPlace(LOAD_X, LOAD_Y, LOAD_Z, targetX, targetY, targetZ);
    Serial.println("Storage operation complete!");
}

void retrieveBlock(int storagePosition) {
    if (!isHomed) {
        Serial.println("Error: Arm not homed! Press 'H' first.");
        return;
    }
    
    Serial.print("Retrieving block from position ");
    Serial.println(storagePosition);
    
    float sourceX, sourceY, sourceZ;
    
    // Select storage position coordinates
    switch(storagePosition) {
        case 1:
            sourceX = STORAGE1_X; sourceY = STORAGE1_Y; sourceZ = STORAGE1_Z;
            break;
        case 2:
            sourceX = STORAGE2_X; sourceY = STORAGE2_Y; sourceZ = STORAGE2_Z;
            break;
        case 3:
            sourceX = STORAGE3_X; sourceY = STORAGE3_Y; sourceZ = STORAGE3_Z;
            break;
        default:
            Serial.println("Invalid storage position!");
            return;
    }
    
    pickAndPlace(sourceX, sourceY, sourceZ, LOAD_X, LOAD_Y, LOAD_Z);
    Serial.println("Retrieval operation complete!");
}

void autoDemo() {
    Serial.println("Starting auto demo sequence...");
    
    if (!isHomed) homeArm();
    
    // Demo: Store to all positions and retrieve
    for (int i = 1; i <= 3; i++) {
        storeBlock(i);
        delay(2000);
        retrieveBlock(i);
        delay(2000);
    }
    
    Serial.println("Auto demo complete!");
}

void setSuctionCup(bool state) {
    byte suctionCmd[] = { 
        0xAA, 0xAA,        // Header
        7,                 // Length
        62,                // Command ID
        1,                 // Control
        (byte)state,       // State
        0, 0, 0,           // Reserved
        0                  // Checksum placeholder
    };
    
    byte checksum = calculateChecksum(suctionCmd, 3, 6);
    suctionCmd[9] = checksum;
    
    dobot.commandFrame(suctionCmd, sizeof(suctionCmd));
    delay(500);
}

void moveToPosition(float x, float y, float z) {
    // Convert float to bytes (little endian)
    uint32_t x_bytes = *(uint32_t*)&x;
    uint32_t y_bytes = *(uint32_t*)&y;
    uint32_t z_bytes = *(uint32_t*)&z;
    
    byte moveCmd[] = {
        0xAA, 0xAA,        // Header
        23,                // Length
        84,                // SetPTPCmd ID
        1,                 // Control (queued)
        0,                 // MOVJ_XYZ mode
        
        // X coordinate (little endian)
        (byte)(x_bytes >> 0),  (byte)(x_bytes >> 8),
        (byte)(x_bytes >> 16), (byte)(x_bytes >> 24),
        
        // Y coordinate
        (byte)(y_bytes >> 0),  (byte)(y_bytes >> 8),
        (byte)(y_bytes >> 16), (byte)(y_bytes >> 24),
        
        // Z coordinate
        (byte)(z_bytes >> 0),  (byte)(z_bytes >> 8),
        (byte)(z_bytes >> 16), (byte)(z_bytes >> 24),
        
        // R coordinate (0)
        0, 0, 0, 0,
        
        0  // Checksum placeholder
    };
    
    byte checksum = calculateChecksum(moveCmd, 3, 19);
    moveCmd[22] = checksum;
    
    dobot.commandFrame(moveCmd, sizeof(moveCmd));
    delay(1500); // Wait for movement
}

void pickAndPlace(float pickX, float pickY, float pickZ, 
                  float placeX, float placeY, float placeZ) {
    Serial.println("Starting pick and place sequence...");
    
    // Approach pick position
    moveToPosition(pickX, pickY, pickZ + APPROACH_HEIGHT);
    moveToPosition(pickX, pickY, pickZ);
    
    // Pick up object
    setSuctionCup(true);
    delay(1000);
    
    // Lift object
    moveToPosition(pickX, pickY, pickZ + APPROACH_HEIGHT);
    
    // Approach place position
    moveToPosition(placeX, placeY, placeZ + APPROACH_HEIGHT);
    moveToPosition(placeX, placeY, placeZ);
    
    // Release object
    setSuctionCup(false);
    delay(500);
    
    // Move to safe height
    moveToPosition(placeX, placeY, placeZ + APPROACH_HEIGHT);
    
    Serial.println("Pick and place sequence complete!");
}

byte calculateChecksum(byte packet[], int startIndex, int length) {
    unsigned int sum = 0;
    
    for (int i = startIndex; i < startIndex + length; i++) {
        sum += packet[i];
    }
    
    return (byte)(256 - (sum % 256));
}
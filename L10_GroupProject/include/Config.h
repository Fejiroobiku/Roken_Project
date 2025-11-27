#ifndef CONFIG_H
#define CONFIG_H

// === STORAGE POSITIONS ===
// Position 1
const float STORAGE1_X = 200.0;
const float STORAGE1_Y = 100.0;
const float STORAGE1_Z = -50.0;

// Position 2
const float STORAGE2_X = 200.0;
const float STORAGE2_Y = 0.0;
const float STORAGE2_Z = -50.0;

// Position 3
const float STORAGE3_X = 200.0;
const float STORAGE3_Y = -100.0;
const float STORAGE3_Z = -50.0;

// === LOADING AREA ===
const float LOAD_X = 150.0;
const float LOAD_Y = 0.0;
const float LOAD_Z = -50.0;

// === SAFETY PARAMETERS ===
const float APPROACH_HEIGHT = 20.0; // mm above target position

// Function declarations
void homeArm();
void printCurrentPose();
void testSuction();
void storeBlock(int storagePosition);
void retrieveBlock(int storagePosition);
void autoDemo();
void setSuctionCup(bool state);
void moveToPosition(float x, float y, float z);
void pickAndPlace(float pickX, float pickY, float pickZ, 
                  float placeX, float placeY, float placeZ);
byte calculateChecksum(byte packet[], int startIndex, int length);
void printMenu();
void processCommand(char cmd);

#endif
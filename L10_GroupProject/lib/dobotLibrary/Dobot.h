#ifndef DOBOT_H
#define DOBOT_H

#include <Arduino.h>
#include <SoftwareSerial.h>

class Dobot {
private:
    SoftwareSerial *softSerial;
    
public:
    Dobot();
    void begin(long baudRate);
    void commandFrame(byte data[], int len);
    void printPose();
    
    // Utility methods
    void sendBytes(byte data[], int len);
    bool waitForResponse(int timeout = 1000);
};

#endif
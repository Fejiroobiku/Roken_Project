Dobot Magician Robotic Storage/Retrieval System
Project Overview
This project implements an automated storage and retrieval system using the Dobot Magician robotic arm controlled by an Arduino microcontroller. The system can store and retrieve wooden blocks from three designated storage areas using a suction cup end-effector.

Hardware Requirements
Components
Dobot Magician robotic arm with suction cup end-effector

Arduino Uno (or compatible) microcontroller

Dobot interface board

PC with USB port

Wooden blocks for testing

Wiring Connections
text
Arduino Uno → Dobot Interface Board
Pin 2       → Tx
Pin 3       → Rx
GND         → GND
Important: The Dobot must have its own separate power supply connected and turned ON.

Software Requirements
Required Software
Visual Studio Code - Download from code.visualstudio.com

PlatformIO Extension - Install within VS Code

Dobot Communication Protocol Document - Available on Moodle

Installation Steps
Install VS Code:

bash
Download from: https://code.visualstudio.com/
Use the "User Installer" version
Install PlatformIO:

Open VS Code

Go to Extensions (Ctrl+Shift+X)

Search for "PlatformIO IDE"

Click Install

Project Setup:

bash
# Create new project in PlatformIO
- Click PlatformIO icon in left sidebar
- Select "New Project"
- Name: "DobotStorageSystem"
- Board: Arduino Uno
- Framework: Arduino
Project File Structure
Create the following file structure in your PlatformIO project:

text
DobotStorageSystem/
├── lib/
│   └── dobotLibrary/
│       ├── Dobot.h
│       └── Dobot.cpp
├── src/
│   └── main.cpp
├── include/
│   └── Config.h
└── platformio.ini
File Contents
Copy the code from the provided files:

platformio.ini - PlatformIO configuration

src/main.cpp - Main application code

include/Config.h - Configuration and coordinates

lib/dobotLibrary/Dobot.h - Dobot library header

lib/dobotLibrary/Dobot.cpp - Dobot library implementation

Configuration and Calibration
Coordinate Setup
Before running the system, you must calibrate the storage positions:

Upload the initial code to Arduino

Use the 'P' command to get current pose

Manually position the arm to each storage location

Record the X, Y, Z coordinates for:

Loading area

Storage position 1

Storage position 2

Storage position 3

Update coordinates in Config.h:

cpp
// Example coordinates (replace with your measured values)
const float STORAGE1_X = 200.0;
const float STORAGE1_Y = 100.0;
const float STORAGE1_Z = -50.0;

const float LOAD_X = 150.0;
const float LOAD_Y = 0.0;
const float LOAD_Z = -50.0;
Running the System
Step 1: Build the Project
Open project in VS Code with PlatformIO

Click Build (checkmark icon) or press Ctrl+Alt+B

Verify SUCCESS message with no errors

Step 2: Upload to Arduino
Ensure Arduino is connected via USB

Click Upload (right arrow icon) or press Ctrl+Alt+U

Wait for SUCCESS message

Step 3: Test the System
Important: Wait 5 seconds after upload before opening Serial Monitor!

Open Serial Monitor (plug icon) or press Ctrl+Shift+M

Set baud rate to 115200

Use the following commands:

Available Commands:
text
H - Home Arm (must do this first!)
P - Print Current Pose (for calibration)
S - Test Suction Cup
1 - Store Block to Position 1
2 - Retrieve Block from Position 1  
3 - Store Block to Position 2
4 - Retrieve Block from Position 2
5 - Store Block to Position 3
6 - Retrieve Block from Position 3
A - Auto Demo Sequence
M - Show Command Menu
Step 4: Basic Testing Sequence
Type H - Home the arm

Type S - Test suction cup

Type 1 - Store block to position 1

Type 2 - Retrieve block from position 1

Type A - Run complete demo sequence

Troubleshooting
Common Issues and Solutions
Problem: Dobot doesn't move

✅ Check Dobot power supply is ON

✅ Verify wiring: Pin 2→Tx, Pin 3→Rx, GND→GND

✅ Ensure separate Dobot power supply is connected

Problem: Serial Monitor shows garbage/no output

✅ Set baud rate to 115200

✅ Wait 5 seconds after upload before opening Serial Monitor

✅ Check USB cable connection

Problem: Commands execute twice

✅ The 5-second delay should prevent this

✅ Don't open Serial Monitor immediately after upload

Problem: "Checksum error" or commands rejected

✅ Verify checksum calculation in code

✅ Check command packet structure matches Dobot protocol

Problem: Arm moves to wrong positions

✅ Recalibrate coordinates using 'P' command

✅ Update values in Config.h

✅ Ensure homing is done first

Dobot Communication Protocol Notes
Commands use little-endian byte order

Checksum = 256 - (sum of payload bytes mod 256)

Always home the arm first for predictable positioning

Use queued commands (isQueued=1) for sequential operations

Safety Precautions
Always home the arm before running sequences

Keep clear of the arm during operation

Secure wiring to prevent entanglement

Emergency stop: Turn off Dobot power supply if needed

Don't interrupt movements - let sequences complete

Project Structure Explanation
main.cpp - Core logic and command processing

Config.h - Storage positions and system parameters

Dobot.h/cpp - Communication library with Dobot

platformio.ini - Build configuration

Extension Ideas
Add multiple block types with different storage strategies

Implement position validation using sensors

Add web interface for remote control

Create logging system for operation history

Implement collision detection and avoidance

Support
For technical issues:

Check the Dobot Communication Protocol document

Verify all wiring connections

Ensure correct coordinate calibration

Check Serial Monitor for error messages

This system provides a complete foundation for automated storage and retrieval operations using the Dobot Magician robotic arm.
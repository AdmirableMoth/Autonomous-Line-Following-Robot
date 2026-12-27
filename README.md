# Autonomous-Line-Following-Robot

## Overview

This repository contains relevant files and information pertaining to our final project in EC ENGR 3 at UCLA.

Instructions for this final project were to write code for an autonomous robot powered by a TI MSP432 microcontroller in order to successfully navigate a test course under strict time constraints. Additionally, we gathered calibration data for the robot's infrared sensors to determine sensor values for appropriate white and black strip detection. Our robot ran the course in 27.9 seconds, earning a score of 98%. A further extra credit track was completed in under 9 seconds and earned a score of 100%. 

## Software and Applications

Our code was compiled in the Arduino IDE application. If reproducing the project, please ensure the latest version of this software is installed on your device. A Microsoft Office subscription may be required to open the attached calibration data.

A provided helper file from the UCLA library, ECE3.h, was used for sensor initialization and readings. Due to distribution limitations, we do not include it in this repository.

## File Directory

**LineFollowingRobot.ino**: A reconstructed version of our final code. 

**SensorFusion.xlsx**: Calibration data used to determine sensor values embedded in our code. If issues opening the file in Excel arise:
1. Navigate to Google Sheets in your browser
2. Open a new sheet
3. Click "File" --> "Import"
4. Select "SensorFusion.xlsx" to open in Google Sheets

**ECE 3 Final Project Report.pdf**: A PDF document of our final report containing descriptions of issues we encountered during development, graphs detailing our results, and our official logbook.

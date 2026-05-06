# esp32-state-machine-security-system

ESP32 Edge AI Intrusion Detection System
## Overview

This project implements an edge-based intrusion detection system using ESP32.
Instead of reacting to single sensor readings, the system analyzes patterns using a sliding window and state machine.

## Features
Edge-based decision making (no cloud dependency)
Sliding window pattern detection
State machine implementation
Non-blocking timing using millis()
Reduced false alarms

## System Design
IR Sensor → ESP32 → Pattern Analysis → State Machine → Buzzer Alert

## Components
ESP32
IR Sensor Module
Buzzer

## How It Works
Sensor readings are stored in a buffer of size 5
System counts motion occurrences
Decision is made based on threshold
State machine controls system behavior

## States
IDLE → No motion
MONITOR → Checking activity
ALERT → Intrusion detected
RESET → Stabilization

## Key Concepts Used
Sliding Window Algorithm
State Machine
Non-blocking Programming (millis())
Edge Computing

## Applications
Security systems
Smart surveillance
Industrial monitoring

## Output Example
State: 2 | Count: 5
⚠️ ALERT TRIGGERED

## Future Improvements
Add FreeRTOS tasks
Integrate with web dashboard
Add machine learning model

## Author
Harsha G

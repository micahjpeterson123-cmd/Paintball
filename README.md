# Paintball

An Arduino-powered physical strategy game inspired by paintball combat. Players authenticate using RFID cards and then battle against a computer opponent by choosing hiding locations and attack targets. Servo motors, LEDs, buttons, and an LCD display work together to create an interactive tabletop paintball experience.

[![Paintball Demo](https://img.youtube.com/vi/CUwAG6yQuLk/maxresdefault.jpg)](https://youtube.com/shorts/CUwAG6yQuLk)

## Overview

Paintball is a single-player Arduino game where the player competes against a computer-controlled opponent. Both sides have three health points and must strategically choose where to hide and where to attack each round.

The game begins when an authorized RFID card is scanned. After logging in, the player selects hiding positions and attack locations using buttons while the computer makes random decisions. Servo motors physically aim toward attack locations, LEDs indicate hiding spots, and an LCD display provides game feedback and health updates.

The game continues until either the player, the computer, or both run out of health.

## Features

* RFID player authentication
* Interactive LCD user interface
* Physical servo-motor aiming system
* LED indicators for player and computer positions
* Three-position hide-and-attack gameplay
* Randomized computer opponent
* Health tracking and hit detection
* Animated login sequence
* Automatic game reset after completion

## Hardware Components

* Arduino Uno
* MFRC522 RFID Reader
* RFID Cards/Key Fobs
* 16×2 LCD Display
* 2 Servo Motors
* 6 LEDs
* 3 Push Buttons
* Breadboard and jumper wires

## How to Play

1. Scan an authorized RFID card.
2. Choose one of three hiding locations.
3. Choose one of three attack locations.
4. Watch the servos aim toward the selected targets.
5. Successful attacks reduce the opponent's health.
6. Continue until someone reaches zero health.

Each player begins with three health points.

### Possible Outcomes

* **YOU WIN!**
* **YOU LOSE!**
* **TIE GAME!**

After the game ends, the system returns to the RFID login screen and waits for the next player.

## Technologies Used

* Arduino C++
* SPI Communication
* RFID Authentication
* Servo Motor Control
* LCD Interface Programming
* Embedded Systems Design

## What I Learned

This project provided hands-on experience with:

* Hardware/software integration
* RFID communication protocols
* State-based game design
* Servo motor control
* User interface design for embedded systems
* Managing multiple hardware peripherals simultaneously

## Author

Micah Peterson

// Include statements
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>
#include <Servo.h>
#define SS_PIN 10 // Define the DIO used for the SDA (SS) and RST (reset) pins
#define RST_PIN 9
// Set button pins
int location1 = 8;
int location2 = 11;
int location3 = 13;
String name = "";                          // String for player name
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5); // LCD Pins
// Servo names
Servo P1Servo;
Servo ComServo;
// LED locations
#define P1L1 0
#define P1L2 1
#define P1L3 2
#define P2L1 3
#define P2L2 4
#define P2L3 7
// RFID Setup
MFRC522 rfid(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;
void setup()
{
    SPI.begin();     // Initialize Servo
    rfid.PCD_Init(); // Initialize RFID
    // Connect servos to their pins
    P1Servo.attach(5);
    ComServo.attach(6);
    lcd.begin(16, 2); // Initialise the LCD to 16x2 Character  Format
    // Set LED pins to output and set to LOW
    pinMode(P1L1, OUTPUT);
    pinMode(P1L2, OUTPUT);
    pinMode(P1L3, OUTPUT);
    pinMode(P2L1, OUTPUT);
    pinMode(P2L2, OUTPUT);
    pinMode(P2L3, OUTPUT);
    digitalWrite(P1L1, LOW);
    digitalWrite(P1L2, LOW);
    digitalWrite(P1L3, LOW);
    digitalWrite(P2L1, LOW);
    digitalWrite(P2L2, LOW);
    digitalWrite(P2L3, LOW);
    pinMode(location1, INPUT_PULLUP); // Set button 1 to low when pushed
    lcd.clear();                      // Clear LCD
    lcd.print("Scan Your Card");      // Print to LCD
} // setup()
void loop()
{
    // check if card is present
    if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
        return;
    // Get card type
    MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);
    // Check if card/fob is the PICC of Classic MIFARE type
    if (piccType != MFRC522::PICC_TYPE_MIFARE_MINI && piccType != MFRC522::PICC_TYPE_MIFARE_1K && piccType != MFRC522::PICC_TYPE_MIFARE_4K)
    {
        Serial.println(F("Your tag is not of type MIFARE Classic. "));
        return;
    }
    // build card’s ID string
    String strID = "";
    for (byte i = 0; i < 4; i++)
    {
        strID +=

            (rfid.uid.uidByte[i] < 0x10 ? "0" : "") +
            String(rfid.uid.uidByte[i], HEX) +
            (i != 3 ? ":" : "");
    }
    strID.toUpperCase();
    lcd.clear();                 // Clear LCD
    lcd.print("Scan Your Card"); // Print to LCD
    // Card: D4:1A:20:03
    // Fob: 91:D3:AE:02
    if (strID.indexOf("91:D3:AE:02") >= 0)
    {                               // Check if ID Matches Nick ID
        lcd.clear();                // Clear LCD
        lcd.print("Welcome Nick!"); // Print to LCD
        name = "Nick";              // Set variable name to player
        // turn on LEDs to indicate a successful login
        digitalWrite(P1L1, HIGH);
        digitalWrite(P1L2, HIGH);
        digitalWrite(P1L3, HIGH);
        digitalWrite(P2L1, HIGH);
        digitalWrite(P2L2, HIGH);
        digitalWrite(P2L3, HIGH);
        // sweep servos back-and-forth 3 times while logging in
        int times = 3;
        while (times > 0)
        {
            int pos;
            for (pos = 0; pos <= 180; pos++)
            {                       // goes from 0 degrees to 180 degrees
                P1Servo.write(pos); // tell servos to go to position in variable 'pos'

                ComServo.write(pos);
                delay(3); // waits 3ms for the servos to reach the positions
            }
            for (pos = 180; pos >= 0; pos--)
            {                       // goes from 180 degrees to 0 degrees
                P1Servo.write(pos); // tell servos to go to position in variable 'pos'
                ComServo.write(pos);
                delay(3); // waits 3ms for the servos to reach the positions
            }
            times--;
        }

        // turn off LEDs
        digitalWrite(P1L1, LOW);
        digitalWrite(P1L2, LOW);
        digitalWrite(P1L3, LOW);
        digitalWrite(P2L1, LOW);
        digitalWrite(P2L2, LOW);
        digitalWrite(P2L3, LOW);
        game(); // enter the game
    }
    else if (strID.indexOf("D4:1A:20:03") >= 0)
    {                                // Check if ID Matches Micah ID
        lcd.clear();                 // Clear LCD
        lcd.print("Welcome Micah!"); // Print to LCD
        name = "Micah";              // Set variable name to player
        // turn on LEDs to indicate a successful login
        digitalWrite(P1L1, HIGH);
        digitalWrite(P1L2, HIGH);
        digitalWrite(P1L3, HIGH);
        digitalWrite(P2L1, HIGH);
        digitalWrite(P2L2, HIGH);
        digitalWrite(P2L3, HIGH);

        // sweep servos back-and-forth 3 times while logging in
        int times = 3;
        while (times > 0)
        {
            int pos;
            for (pos = 0; pos <= 180; pos++)
            {                       // goes from 0 degrees to 180 degrees
                P1Servo.write(pos); // tell servos to go to position in variable 'pos'
                ComServo.write(pos);
                delay(3); // waits 3ms for the servos to reach the positions
            }
            for (pos = 180; pos >= 0; pos--)
            {                       // goes from 180 degrees to 0 degrees
                P1Servo.write(pos); // tell servos to go to position in variable 'pos'
                ComServo.write(pos);
                delay(3); // waits 3ms for the servos to reach the positions
            }
            times--;
        }

        // turn off LEDs
        digitalWrite(P1L1, LOW);
        digitalWrite(P1L2, LOW);
        digitalWrite(P1L3, LOW);
        digitalWrite(P2L1, LOW);
        digitalWrite(P2L2, LOW);
        digitalWrite(P2L3, LOW);
        game(); // enter the game
    }
    else
    {
        lcd.print("Card Not Recognized"); // If not either Nick or Micah’s ID, not recognized
    }
} // loop()
// function that runs the game
void game()
{
    int playerlives = 3;
    int computerlives = 3;
    lcd.clear();
    // loop to begin instance of game
    while (true)
    {
        // display "HIDING POSITION?" and lives on LCD
        lcd.setCursor(0, 0); // set cursor to row 0 column 0
        lcd.print(String("HIDING CHP: ") + String(computerlives));
        lcd.setCursor(0, 1); // set cursor to row 1 column 0
        lcd.print(String("POSITION? HP: ") + String(playerlives);

        int playerhide; // player hiding location
        int computerhide; // computer player hiding location
        //player chooses where to hide 
        while(true) {
            if (digitalRead(location1) == LOW)
            {
                // Hide Pos 1
                playerhide = 1;
                break;
            }
            else if (digitalRead(location2) == LOW)
            {
                // Hide Pos 2
                playerhide = 2;
                break;
            }
            else if (digitalRead(location3) == HIGH)
            {
                // Hide Pos 3
                playerhide = 3;
                break;
            } 
        } // while 
        delay(500); // prevent player from accidentally hitting button twice

        // computer chooses where to hide 
        int num = random(3); // Random number (0, 1, or 2)
        if(num == 0) {
            // Hide Pos 1
            computerhide = 1; 
        } else if(num == 1) {
            // Hide Pos 2
            computerhide = 2; 
        } else {
            // Hide Pos 3
            computerhide = 3; 
        } 
        // display "ATTACKING LOCATION?" on LCD  
        lcd.setCursor(0, 0); // set cursor to row 0 column 0
        lcd.print(String(“ATTACKING”));
        lcd.setCursor(0, 1); // set cursor to row 1 column 0
        lcd.print(String("LOCATION?"));
        int playerattack; // player attacking location
        int computerattack; // computer player attacking location
        // player chooses where to attack 
        while(true) {
            if (digitalRead(location1) == LOW)
            {
                // Attack Pos 1
                playerattack = 1;
                break;
            }
            else if (digitalRead(location2) == LOW)
            {
                // Attack Pos 2
                playerattack = 2;
                delay(500); // prevents display from glitching
                break;
            }
            else if (digitalRead(location3) == HIGH)
            {
                // Attack Pos 3
                playerattack = 3;
                break;
            } 
        } // while



        // clear the "ATTACKING POSITION?" portion of LCD
        lcd.setCursor(0, 0); // set cursor to row 0 column 0  
        lcd.print(String("         "));
        lcd.setCursor(0, 1); // set cursor to row 1 column 0
        lcd.print(String("         "));
        delay(500); // prevent player from accidentally hitting button twice 
        // computer chooses where to attack 
        num = random(3); 
        if(num == 0) {
            // Attack Pos 1
            computerattack = 1; 
        } else if(num == 1) {
            // Attack Pos 2
            computerattack = 2; 
        } else {
            // Attack Pos 3
            computerattack = 3; 
        } 
        // variables that store the hiding locations
        int plocation; 
        int clocation; 
        // turn on LEDs corresponding to where the player and computer player chose to hide 
        if(playerhide == 1) {
            plocation = P1L1;
            digitalWrite(P1L1, HIGH); 
        } else if(playerhide == 2) {
            plocation = P1L2;
            digitalWrite(P1L2, HIGH); 
        } else {
            plocation = P1L3;
            digitalWrite(P1L3, HIGH); 
        }
        if(computerhide == 1) {
            clocation = P2L1;
            digitalWrite(P2L1, HIGH); 
        } else if(computerhide == 2) {
            clocation = P2L2;
            digitalWrite(P2L2, HIGH); 
        } else {
            clocation = P2L3;
            digitalWrite(P2L3, HIGH); 
        } 
        // adjust player's servo motor 
        if(playerattack == 1) {
            // point servo towards attack location 1
            P1Servo.write(129); 
        } else if(playerattack == 2) {
            // point servo towards attack location 2
            P1Servo.write(102); 
        } else {
            // point servo towards attack location 3
            P1Servo.write(67); 
        } 
        delay(1000); 
        // check if player hit the computer 
        if(playerattack == computerhide) {
            computerlives--; // computer loses a life
            // print “COM’S BEEN HIT!” on LCD
            lcd.setCursor(0, 0);                                      // set cursor to row 0 column 0
            lcd.print(String("COM'S CHP: ") + String(computerlives)); // print to LCD the new # of lives
            lcd.setCursor(0, 1);                                      // set cursor to row 1 column 0
            lcd.print(String("BEEN HIT!"));
            // flash the LED that was hit eight times in two seconds
            int i;
            for (i = 0; i < 8; i++)
            {
                digitalWrite(clocation, LOW);
                delay(125);
                digitalWrite(clocation, HIGH);
                delay(125);
            } 
        }  
        // adjust computer's servo motor 
        if(computerattack == 1) {
            // point servo towards attack location 1
            ComServo.write(39); 
        } else if(computerattack == 2) {
            // point servo towards attack location 2
            ComServo.write(77); 
        } else {
            // point servo towards attack location 3
            ComServo.write(109); 
        } 
        delay(1000); 
        // check if computer hit player 
        if(computerattack == playerhide) {
            playerlives--; // player loses a life
            // print “YOU’VE BEEN HIT!” on LCD
            lcd.setCursor(0, 0); // set cursor to row 0 column 0
            lcd.print(String("YOU'VE "));
            lcd.setCursor(0, 1);                                       // set cursor to row 1 column 0
            lcd.print(String("BEEN HIT! HP: ") + String(playerlives)); // print to LCD the new # of lives
            // flash the LED that was hit eight times in two second
            int i;
            for (i = 0; i < 8; i++)
            {
                digitalWrite(plocation, LOW);
                delay(125);
                digitalWrite(plocation, HIGH);
                delay(125);
            } 
        }

        // turn off hiding position LEDs 
        digitalWrite(plocation, LOW); 
        digitalWrite(clocation, LOW); 
        // check if game is over 
        if(playerlives == 0 && computerlives == 0) {
            // display "TIE GAME!" on LCD
            lcd.setCursor(0, 0); // set cursor to row 0 column 0
            lcd.print(String("TIE "));
            lcd.setCursor(0, 1); // set cursor to row 1 column 0
            lcd.print(String("GAME! "));
            delay(5000);
            break; 
        } else if(playerlives == 0) {
            // display "YOU LOSE!" on LCD
            lcd.setCursor(0, 0); // set cursor to row 0 column 0
            lcd.print(String("YOU "));
            lcd.setCursor(0, 1); // set cursor to row 1 column 0
            lcd.print(String("LOSE! "));
            delay(5000);
            break; 
        } else if(computerlives == 0) {
            // display "YOU WIN!" on LCD
            lcd.setCursor(0, 0); // set cursor to row 0 column 0
            lcd.print(String("YOU "));
            lcd.setCursor(0, 1); // set cursor to row 1 column 0
            lcd.print(String("WIN! "));
            delay(5000);
            break; 
        }
    } // while end
    // automatically log player out and get ready to scan an ID card to play again
    lcd.clear();
    lcd.print("Scan Your Card");
} // game()
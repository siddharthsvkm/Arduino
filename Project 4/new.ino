// import libraries for external components and modules
#include <LiquidCrystal.h>
#include <Keypad.h>
#include <Servo.h>

// set up servo and lcd display
Servo myServo;
int servoPin = 6;

LiquidCrystal lcd(13, 12, 11, 10, 9, 8);

// set up each row and column of keypad
const uint8_t ROWS = 4;
const uint8_t COLS = 4;
char keys[ROWS][COLS] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};
uint8_t colPins[COLS] = {41, 43, 45, 47};
uint8_t rowPins[ROWS] = {40, 42, 44, 46};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int buzzerPin = 7;
int ledButtons[] = {27, 29, 31, 33};
int roomStatus[] = {6, 5, 4};
char roomNames[][15] = {"Memory Test", "Einstein Logic", "Binary Decoder"};

bool r1Status = false;
bool r2Status = false;
bool r3Status = false;
bool r4Status = false;
bool r5Status = false;

void setup() {
  randomSeed(analogRead(A1));
  lcd.begin(16,2);
  myServo.attach(servoPin);
  myServo.write(90);
  printLCD("Escape Room", "Simulator", 4000);
}

void loop() {
  for (int lightNum = 0; lightNum < 3; lightNum++) {
    pinMode(roomStatus[lightNum], OUTPUT);
  }

  lightsOff(ledButtons);
  if (!r1Status) {
    room1(&r1Status, ledButtons);
  } //else if (!r1Status) {
  //   room2(&r2Status, ledButtons);
  // }
  // room3(r3Status);
  // room4(r4Status);
  // room5(r5Status);
}

void room1(bool* r1Status, int* ledButtons) {//char* roomNames[][15]) {
  myServo.write(180);
  printLCD("Room 1 -", roomNames[1][15], 2000);
  printLCD("Task - Follow", "the light path", 2000);

  const int sequenceLen = 6;
  int recordedPattern[sequenceLen];

  for (int buttomNum = 0; buttomNum < 4; buttomNum++) {
    pinMode(ledButtons[buttomNum], OUTPUT);
  }

  // generate the button numbers to use
  for (int count = 0; count < sequenceLen; count++) {
    if (count < 4) {
      recordedPattern[count] = count;
    }
    else {
      recordedPattern[count] = random() % 4;
    }
  }
  
  // shuffles the button numbers to create random order
  for (int count = sequenceLen - 1; count > 0; count--) {
    int randomIndex = random() % (count + 1);

    int temp = recordedPattern[count];
    recordedPattern[count] = recordedPattern[randomIndex];
    recordedPattern[randomIndex] = temp;
  }

  // show pattern to user through lights
  for (int count = 0; count < sequenceLen; count++) {
    int lightNum = recordedPattern[count];
    digitalWrite(ledButtons[lightNum], HIGH);
    delay(800);
    digitalWrite(ledButtons[lightNum], LOW);
    delay(800);
  }

  printLCD("Repeat the", "light sequence", 100);

  for (int buttomNum = 0; buttomNum < 4; buttomNum++) {
    pinMode(ledButtons[buttomNum], INPUT);
  }

  for (int count = 0; count < sequenceLen; count++) {
    if (recordedPattern[count] != buttonPressed(ledButtons, 1)) {
      tryAgain(1);
      return;
    }
  }
  *r1Status = true;
  myServo.write(0);
  printLCD("Room 1 Complete", "- Memory Test", 2000);

}

// void room2(bool* r1Status, int* ledButtons) {
//   myServo.write(180);
//   printLCD("Room 2 -", "Einstein Logic");
  
//   printLCD("Order the", "colored buttons");
//   printLCD("according to", "this saying");

//   printLCD("Red is certainly", "not first.");
//   printLCD("Blue is close", "behind green.");
//   printLCD("Yellow is far", "from red.");

//   printLCD("Press the", "buttons in order");

//   int pattern[] = {3, 1, 2, 0};

//   for (int count = 0; count < 4; count++) {
//     if (pattern[count] != buttonPressed(ledButtons, 2)) {
//       tryAgain(2);
//       return;
//     }
//   }

//   *r1Status = true;
//   myServo.write(0);
//   printLCD("Room 2 Complete", "- Einstein Logic");
// }


// void room3(bool* r3Status, int* ledButtons) {
//   myServo.write(180);
//   String hiddenMessage = "d3c0d34";
//   //String printBin1 = "1101 " + "0011 " + "1011" + "11";
//   //String printBin2 = "01 " + "0011 " + "0011 " + "0100";
//   printLCD("Room 3 -", "Binary Decoder");
  
//   printLCD("Convert the", "binary numbers");
//   printLCD("Decode to find", "the hidden message");
//   //printLCD(printBin1, printBin2);
//   // message is d3c0d345
//   *r3Status = true;
//   myServo.write(0);
//   printLCD("Room 2 Complete-", "- Einstein Logic");
// }
// void room4(int p4Status) {
  
// }
// void room5(int p5Status) {
  
// }

void tryAgain(int roomNum) {
  String statement = "Room " + String(roomNum) + ": Failed";
  printLCD(statement, "Please try again", 2500);
}

void printLCD(String statement1, String statement2, int delayTime) {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(statement1);
  lcd.setCursor(0,1);
  lcd.print(statement2);
  delay(delayTime);
}

// roomMod
// 1 is setup
// 2 is completion
// 3 is failure
void roomAdmin(int roomNum, int roomMod) {
  int buttonPressed[] = {36, 34};
  if (buttonPressedStatus) {
    analogWrite(buttonPressed[roomStatus], 255);
  } else {
    analogWrite(buttonPressed[roomStatus], 0);
  }
}

void lightsOff(int* ledPins) {
  digitalWrite(ledPins[0], LOW);
  digitalWrite(ledPins[1], LOW);
  digitalWrite(ledPins[2], LOW);
  digitalWrite(ledPins[3], LOW);
}

int buttonPressed(int* ledButtons, int mode) {
  int buttonNum = -1;
  while (true) {
    for (int count = 0; count < 4; count++) {
      if (digitalRead(ledButtons[count]) == HIGH && mode == 1) {
        buttonNum = count;
        delay(20);
        while (digitalRead(ledButtons[count]) == HIGH) {
          delay(10);
        }
        return buttonNum;
    } else if (digitalRead(ledButtons[count]) == HIGH && mode == 2) {
        buttonNum = count;
        digitalWrite(ledButtons[buttonNum], HIGH);
        while (digitalRead(ledButtons[count]) == HIGH) {
          delay(10);
        }
        delay(20);
        return buttonNum;
    }

    delay(20);
    }
  }
}

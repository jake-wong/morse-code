int TIME_UNIT = 40;
int OFF_DELAY = TIME_UNIT;
int LETTER_DELAY = 3 * TIME_UNIT;
int WORD_DELAY = 7 * TIME_UNIT;
int DOT_DELAY = TIME_UNIT;
int DASH_DELAY = 3 * TIME_UNIT;

int OUTPUT_PIN = 13;

String morseCodes[] = {
  ".-",     // A
  "-...",   // B
  "-.-.",   // C
  "-..",    // D
  ".",      // E
  "..-.",   // F
  "--.",    // G
  "....",   // H
  "..",     // I
  ".---",   // J
  "-.-",    // K
  ".-..",   // L
  "--",     // M
  "-.",     // N
  "---",    // O
  ".--.",   // P
  "--.-",   // Q
  ".-.",    // R
  "...",    // S
  "-",      // T
  "..-",    // U
  "...-",   // V
  ".--",    // W
  "-..-",   // X
  "-.--",   // Y
  "--.."    // Z
};

void dot() {
  digitalWrite(OUTPUT_PIN, HIGH);
  delay(DOT_DELAY);
  digitalWrite(OUTPUT_PIN, LOW);
  delay(OFF_DELAY);
}

void dash() {
  digitalWrite(OUTPUT_PIN, HIGH);
  delay(DASH_DELAY);
  digitalWrite(OUTPUT_PIN, LOW);
  delay(OFF_DELAY);
}

void letterToMorse(char letter) {
  // A-Z 65-90
  letter = toupper(letter);
  int index = letter - 'A';
  String morseCode = morseCodes[index];

  for (int i = 0; i < morseCode.length(); i++) {
    if (morseCode[i] == '.') {
      dot();
    }
    else if (morseCode[i] == '-') {
      dash();
    }
  }
}

void stringToMorse(String message) {
  for (int i = 0; i < message.length(); i++) {
    bool isSpaceNext = true;
    if (i < message.length() - 1) {
      char nextChar = message[i + 1];
      if (nextChar != ' ') {
        isSpaceNext = false;
      }
    }

    char character = message[i];
    if (character != ' ') {
      letterToMorse(character);
    }

    digitalWrite(OUTPUT_PIN, LOW);
    if (isSpaceNext) {
      delay(WORD_DELAY);
    }
    else {
      delay(LETTER_DELAY);
    }
  }
}

void setup() {
  // put your setup code here, to run once:
  pinMode(OUTPUT_PIN, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  stringToMorse("News today");  

  // reset demo
  // delay(1500);
}
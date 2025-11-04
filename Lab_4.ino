int ledPins[4] = { 29, 30, 31, 32 };

int tempoPot = A17;

int tempo;

int notePots[4] = { A10, A11, A12, A13 };

int switchPins[4] = { 33, 34, 35, 36 };

int onSwitch = 33;

int octaveSwitch = 34;
int octaveVal = 0;

int arpeggioSwitch = 35;

int chordSwitch = 36;

void setup() {
  // put your setup code here, to run once:
  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(notePots[i], INPUT);
  }
  pinMode(tempoPot, INPUT);
  pinMode(onSwitch, INPUT);
  pinMode(octaveSwitch, INPUT);
  pinMode(arpeggioSwitch, INPUT);
  pinMode(chordSwitch, INPUT);
}

void checkOctave() {
  if (digitalRead(octaveSwitch) == HIGH) {
    octaveVal = 12;
  }

  else {
    octaveVal = 0;
  }
}

void sequence() {
  checkOctave();
  if (digitalRead(arpeggioSwitch) == HIGH) {
    for (int i = 0; i < 4; i++) {
      tempo = analogRead(tempoPot);
      digitalWrite(ledPins[i], HIGH);
      int note = map(analogRead(notePots[i]), 0, 1023, 60, 73);
      usbMIDI.sendNoteOn(note + octaveVal, 127, 1);
      delay(tempo);
      usbMIDI.sendNoteOff(note + octaveVal, 0, 1);
      usbMIDI.sendNoteOn(note + 4 + octaveVal, 127, 1);
      delay(tempo);
      usbMIDI.sendNoteOff(note + 4 + octaveVal, 0, 1);
      usbMIDI.sendNoteOn(note + 7 + octaveVal, 127, 1);
      delay(tempo);
      usbMIDI.sendNoteOff(note + 7 + octaveVal, 0, 1);
      usbMIDI.sendNoteOn(note + 11 + octaveVal, 127, 1);
      delay(tempo);
      usbMIDI.sendNoteOff(note + 11 + octaveVal, 0, 1);
      digitalWrite(ledPins[i], LOW);
    }
  }

  else if (digitalRead(chordSwitch) == HIGH and digitalRead(arpeggioSwitch) == LOW) {
    for (int i = 0; i < 4; i++) {
      tempo = analogRead(tempoPot);
      digitalWrite(ledPins[i], HIGH);
      int note = map(analogRead(notePots[i]), 0, 1023, 60, 73);
      usbMIDI.sendNoteOn(note + octaveVal, 127, 1);
      usbMIDI.sendNoteOn(note + 4 + octaveVal, 127, 1);
      usbMIDI.sendNoteOn(note + 7 + octaveVal, 127, 1);
      delay(tempo);
      usbMIDI.sendNoteOff(note + octaveVal, 0, 1);
      usbMIDI.sendNoteOff(note + 4 + octaveVal, 0, 1);
      usbMIDI.sendNoteOff(note + 7 + octaveVal, 0, 1);
      delay(tempo);
      digitalWrite(ledPins[i], LOW);
    }
  }

  else {
    for (int i = 0; i < 4; i++) {
      digitalWrite(ledPins[i], HIGH);
      int note = map(analogRead(notePots[i]), 0, 1023, 60, 73);
      usbMIDI.sendNoteOn(note + octaveVal, 127, 1);
      tempo = analogRead(tempoPot);
      delay(tempo);
      digitalWrite(ledPins[i], LOW);
      usbMIDI.sendNoteOff(note + octaveVal, 0, 1);
    }
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  if (digitalRead(onSwitch) == HIGH) {
    sequence();
  }
}
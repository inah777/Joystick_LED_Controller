const byte JOY_Y = A1;
const byte JOY_BUTTON = 2;

// LED order: red, yellow, green
const byte LED_PINS[] = {6, 9, 10};

const bool REVERSE_Y = false;

int selected = 0;
bool enabled = true;
bool readyForMovement = true;

volatile bool clickPending = false;

unsigned long lastClickTime = 0;
bool firstClick = true;


// Interrupt routine for joystick click
void joystickClicked() {
  clickPending = true;
}


void updateLEDs() {
  for (byte i = 0; i < 3; i++) {
    digitalWrite(
      LED_PINS[i],
      enabled && selected == i ? HIGH : LOW
    );
  }

  Serial.print("LED: ");

  if (!enabled) {
    Serial.println("OFF");
  }
  else if (selected == 0) {
    Serial.println("RED");
  }
  else if (selected == 1) {
    Serial.println("YELLOW");
  }
  else {
    Serial.println("GREEN");
  }
}


void setup() {
  Serial.begin(9600);

  for (byte i = 0; i < 3; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }

  pinMode(JOY_BUTTON, INPUT_PULLUP);

  // Configure the button interrupt on D2.
  attachInterrupt(
    digitalPinToInterrupt(JOY_BUTTON),
    joystickClicked,
    FALLING
  );

  updateLEDs();
}


void loop() {
  int y = analogRead(JOY_Y);

  if (REVERSE_Y) {
    y = 1023 - y;
  }

  // Return to centre to allow another change.
  if (y > 400 && y < 620) {
    readyForMovement = true;
  }

  if (readyForMovement) {
    if (y < 300) {
      selected = (selected + 1) % 3;
      readyForMovement = false;
      updateLEDs();
    }
    else if (y > 700) {
      selected = (selected + 2) % 3;
      readyForMovement = false;
      updateLEDs();
    }
  }

  // Read and clear the interrupt flag safely.
  noInterrupts();
  bool clicked = clickPending;
  clickPending = false;
  interrupts();

  unsigned long now = millis();

  if (clicked && (firstClick || now - lastClickTime >= 200)) {
    firstClick = false;
    lastClickTime = now;

    enabled = !enabled;
    updateLEDs();
  }
}
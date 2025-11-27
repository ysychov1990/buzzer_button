const int LED_PIN = 8, BUZZ_PIN = 7, BTN_PIN = 9;
bool pressed;
bool running;
bool buzzing;
unsigned long start_time;
int prev_sec;

void setup() {
  // setting up pins to do the right function for us
  pinMode(LED_PIN, OUTPUT); // pin number for LED
  pinMode(BTN_PIN, INPUT_PULLUP); // pin number for button
  pinMode(BUZZ_PIN, OUTPUT); // pin number for buzzer
  Serial.begin(9600); // set up serial console for output
  running = false; // not running at start
  buzzing = false;
  pressed = false;
prev_sec = -1;

  //digitalWrite(LED_PIN, HIGH);
}

void loop() {
  // read state of button pin
  int btn_state = digitalRead(BTN_PIN);
  if (btn_state == LOW) {
    // we've got a signal! But we should check if it is a continuous one
    // check if it is already running
    if (!pressed) {
      unsigned long btn_time = micros();
      // if button is pressed continuously for more than 2000 microseconds,
      // start buzzing.
      while (true) {
        int new_btn_state = digitalRead(BTN_PIN);
        unsigned long new_btn_time = micros();
        if (new_btn_state != btn_state)
          break;
        if (new_btn_time - btn_time > 2000) {
          // success! Button is pressed an is not oscillating!
          Serial.println("Przycisk wciśnięto!");
          pressed = true;
          running = true;
          digitalWrite(LED_PIN, LOW);
          start_time = millis();
          Serial.println(start_time);
          break;
        }
      }
    }
  }
  else {
    // the button is unpressed
    pressed = false;
  }

  if (running) {
    unsigned long curr_time = millis();
    // count current second from button pressing
    int curr_sec = (curr_time - start_time) / 1000;
    // display second number only when changing!
    if (prev_sec != curr_sec) {
      Serial.print(10 - curr_sec);
      Serial.println(" sekund zostało.");
      prev_sec = curr_sec;
    }
    // on the beginning 20% of a second, turn on a buzzer
    if ((curr_time - start_time) / 100 % 10 < 2) {
      if (!buzzing) {
        // generate tone depending on second number
        // if it is the last second, generate higher tone
        if (curr_sec < 10)
          tone(BUZZ_PIN, 1000 - (curr_sec * 50));
        else {
          tone(BUZZ_PIN, 3000);
          // set LED to on
          digitalWrite(LED_PIN, HIGH);
        }
        buzzing = true;
      }
    }
    else {
      if (buzzing) {
        noTone(BUZZ_PIN);
        buzzing = false;
        if (curr_sec >= 10)
          running = false;
      }
    }
  }
}

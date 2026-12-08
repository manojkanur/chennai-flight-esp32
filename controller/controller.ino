// Joystick flight controller: sends "roll,pitch,button" over USB 50 times a second
const int PIN_X = 34, PIN_Y = 35, PIN_SW = 32;
const int PIN_PWR = 33;     // powers the joystick with 3.3V (the 3V3 row has no free breadboard hole)
const int DEADZONE = 120;   // raise this if the plane drifts when you're not touching the stick
int cx, cy;                 // centre positions, measured at startup

float axis(int raw, int c) {
  int d = raw - c;
  if (abs(d) < DEADZONE) return 0;
  float v = (float)d / (d > 0 ? 4095 - c : c);
  if (v > 1) v = 1;
  if (v < -1) v = -1;
  return v * 45.0f;         // output range is -45 to 45, the same as a gyro would give
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PWR, OUTPUT);
  digitalWrite(PIN_PWR, HIGH);
  pinMode(PIN_SW, INPUT_PULLUP);
  analogReadResolution(12);
  delay(300);               // don't touch the stick while it starts up
  long sx = 0, sy = 0;
  for (int i = 0; i < 50; i++) { sx += analogRead(PIN_X); sy += analogRead(PIN_Y); delay(5); }
  cx = sx / 50; cy = sy / 50;
}

void loop() {
  float roll  =  axis(analogRead(PIN_X), cx);
  float pitch = -axis(analogRead(PIN_Y), cy);
  int fire = digitalRead(PIN_SW) == LOW;
  Serial.printf("%.1f,%.1f,%d\n", roll, pitch, fire);
  delay(20);
}

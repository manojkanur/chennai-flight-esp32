// Diagnostic: prints raw joystick readings (0-4095). At rest with power, X and Y sit near the middle (~1500-2200).
void setup(){ Serial.begin(115200); pinMode(33,OUTPUT); digitalWrite(33,HIGH); pinMode(32,INPUT_PULLUP); analogReadResolution(12); }
void loop(){ Serial.printf("X=%d Y=%d SW=%d\n", analogRead(34), analogRead(35), digitalRead(32)); delay(100); }

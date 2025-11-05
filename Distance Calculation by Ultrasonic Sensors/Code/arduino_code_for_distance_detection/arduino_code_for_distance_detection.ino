#define TRIG_PIN 13
#define ECHO_PIN 12

// Segment pin mappings
int segPinsTens[] = {9, 10, 11, A0, A1, A2, A3};
int segPinsOnes[] = {2, 3, 4, 5, 6, 7, 8};

// 7-segment patterns for 0–9 
byte digits[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Setup segment pins
  for (int i = 0; i < 7; i++) {
    pinMode(segPinsTens[i], OUTPUT);
    pinMode(segPinsOnes[i], OUTPUT);
  }

  Serial.begin(9600);
}

void loop() {
  long duration;
  int distance;

  // Trigger ultrasonic
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  duration = pulseIn(ECHO_PIN, HIGH);

  // Convert to distance (cm)
  distance = duration * 0.034 / 2;

  // Limit to 0–99 cm
  if (distance > 99) distance = 99;

  int tens = distance / 10;
  int ones = distance % 10;

  // Display distance
  showDigit(segPinsTens, tens);
  showDigit(segPinsOnes, ones);

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(200);
}

void showDigit(int segPins[], int num) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segPins[i], digits[num][i]);
  }
}

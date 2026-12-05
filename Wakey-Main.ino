long duration;
int distance;

const int buzzPin = 7;
const int trigPin = 11;
const int echoPin = 9;

// Set current time right before uploading 
int currentHour = 22;
int currentMinute = 30;

// In-bed distance threshold 
const int inBedThreshold = 80;

unsigned long previousMinuteMillis = 0;
const unsigned long oneMinute = 60000UL;

void setup() {
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT);  
  pinMode(buzzPin, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  // Measure ultrasonic distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);
  distance = duration * 0.034 / 2;

  // Advance clock every 60 seconds
  unsigned long currentMillis = millis();
  if (currentMillis - previousMinuteMillis >= oneMinute) {
    previousMinuteMillis += oneMinute;
    currentMinute++;

    if (currentMinute >= 60) {
      currentMinute = 0;
      currentHour++;
      if (currentHour >= 24) {
        currentHour = 0;
      }
    }
  }

  // Serial Monitor output
  Serial.print("Time: ");
  Serial.print(currentHour);
  Serial.print(":");
  if (currentMinute < 10) Serial.print("0");
  Serial.print(currentMinute);
  Serial.print(" | Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Check alarm window (5:45 - 5:55) and presence in bed
  if (currentHour == 5 && currentMinute >= 45 && currentMinute < 55) {
    if (distance > 0 && distance < inBedThreshold) {
      tone(buzzPin, 2000, 500);
      delay(600);
    } else {
      noTone(buzzPin);
    }
  } else {
    noTone(buzzPin);
  }

  delay(60); 
}

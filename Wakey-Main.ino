long duration;
int distance;

const int buzzPin = 7;
const int trigPin = 11;
const int echoPin = 9;

int timeLeft = 1440; 
unsigned long previousMinuteMillis = 0;
const unsigned long oneMinute = 60000UL;

void setup() {
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT);  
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

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Minutes left: ");
  Serial.println(timeLeft);

  // Subtract 1 minute every 60,000 milliseconds
  unsigned long currentMillis = millis();
  if (currentMillis - previousMinuteMillis >= oneMinute) {
    previousMinuteMillis += oneMinute;

    if (timeLeft > 0) {
      timeLeft -= 1;
    }
  }

  // When countdown reaches 0, sound alarm 
  if (timeLeft == 0) {
    if (distance > 0 && distance < 30) {
      noTone(buzzPin);
      timeLeft = 1440; // Reset 24-hour timer for tomorrow
      Serial.println("Alarm dismissed! Resetting to 1440 minutes.");
    } else {
      tone(buzzPin, 2000, 500); 
      delay(600);
    }
  }

  delay(60); 
}

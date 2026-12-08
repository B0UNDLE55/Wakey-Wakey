long duration;
int distance;

const int buzzPin = 7;
const int trigPin = 11;
const int echoPin = 9;

// Set the current time in miltary time when plugging the alarm in:
int currentHour = 23;   
int currentMinute = 0;  

// Set the bedtime alarm window:
const int alarmStartHour = 5;   // Example: 23 = 11:00 PM
const int alarmEndHour = 6;      // Example: 7 = 7:00 AM

// Sensor detection distance threshold in centimeters:
const int inBedThreshold = 100; 

unsigned long previousMinuteMillis = 0;
const unsigned long oneMinute = 60000UL;

void setup() {
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT);  
  pinMode(buzzPin, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);
  distance = duration * 0.034 / 2;

  // Keep track of time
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

  // Print status to Serial Monitor
  Serial.print("Time: ");
  Serial.print(currentHour);
  Serial.print(":");
  if (currentMinute < 10) Serial.print("0");
  Serial.print(currentMinute);
  Serial.print(" | Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Check if current time is within the overnight alarm window
  bool isAlarmTime = false;
  if (alarmStartHour > alarmEndHour) {
    // Overnight window 
    if (currentHour >= alarmStartHour || currentHour < alarmEndHour) {
      isAlarmTime = true;
    }
  } else {
    // Same-day window 
    if (currentHour >= alarmStartHour && currentHour < alarmEndHour) {
      isAlarmTime = true;
    }
  }

  // Sound buzzer if within alarm hours and detected in bed
  if (isAlarmTime) {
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

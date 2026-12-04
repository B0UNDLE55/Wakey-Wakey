long duration;
int distance;

const int buzzPin = 7;
const int trigPin = 11;
const int echoPin = 9;
int time = 1440;

void setup() {

  //This is output becuz the r3 sends the signal to the US sensor
  pinMode(trigPin, OUTPUT);
  //This is input because the r3 recieves data from the US sensor
  pinMode(echoPin, INPUT);
  Serial.begin(115200);
}

void loop() {
   digitalWrite(trigPin, LOW);
   delayMicroseconds(2);

   digitalWrite(trigPin, HIGH);
   delayMicroseconds(10);
   digitalWrite(trigPin, LOW);

   duration = pulseIn(echoPin, HIGH);

   distance = duration * 0.034 / 2;

   Serial.print("Distance: ");
   Serial.println(distance);
   delayMicroseconds(100);

   while (time != 0){

    time -= 1;

   }

   if (distance > 1000 && time > ) {

      tone(buzzPin, 2000, 1000);
      delay(1000);

   }
   // put your main code here, to run repeatedly:

}

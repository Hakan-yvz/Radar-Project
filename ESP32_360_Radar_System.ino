#include <ESP32Servo.h>

Servo myServo;

const int trigPin = 5;
const int echoPin = 18;
const int servoPin = 13;

void setup() {
  Serial.begin(115200);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Servo motoru başlatıyoruz
  myServo.attach(servoPin);
  
  // Motoru tam orta noktaya (90 derece) getiriyoruz
  myServo.write(90);
  delay(1000);
}

void loop() {
  // 15 derece ile 165 derece arasında tara
  for (int pos = 15; pos <= 165; pos += 2) {
    myServo.write(pos);
    delay(30);
    
    int dist = getDistance();
    Serial.print(pos);
    Serial.print(",");
    Serial.print(dist);
    Serial.println(".");
  }
  
  for (int pos = 165; pos >= 15; pos -= 2) {
    myServo.write(pos);
    delay(30);
    
    int dist = getDistance();
    Serial.print(pos);
    Serial.print(",");
    Serial.print(dist);
    Serial.println(".");
  }
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  int distance = (duration * 0.034) / 2;
  
  return distance;
}
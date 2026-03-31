// buck convetor? 
//servomotor;
#include <Servo.h>
//DHT Sensor 
#include <DHT.h>
// including math
#include<math.h>

#define DHTPIN 2
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define servoPin 9
Servo myservo;
int pos = 0;
// Rain Sensor Code;
const int rainPin = A0;
const int threshold = 1000;
// defining functions
void rotateServo(){
  for (pos = 0; pos <= 180; pos += 1) { // Goes from 0 to 180 degrees
    myservo.write(pos);              // Tell servo to go to position in 'pos'
    delay(10);                       // Wait 15ms for the servo to reach position
    }
    for (pos = 180; pos >= 0; pos -= 1) { // Goes from 180 to 0 degrees
    myservo.write(pos);              // Tell servo to go to position in 'pos'
    delay(10);                       // Wait 15ms
    }
    Serial.println("servo is running");
}

void setup() 
{
  myservo.attach(servoPin);
  Serial.begin(9600); // Optional: for monitoring distance(
  pinMode(rainPin, INPUT);
  dht.begin();
}

void loop() 
{
  delay(2000);
  int rainValue = analogRead(rainPin);

  
 /* float lambda = 243.12;
  float alpha = 6.112;
  float beta = 17.62;*/

  // Reading temperature or humidity takes about 250 milliseconds!
  float h = dht.readHumidity()/100;
  float t = dht.readTemperature();
// Celsius
  Serial.println(h);
  // intermediate dew point variables calculations.
  /* float a = log(h);
  float b = beta*t/(lambda + t);
  // final dew point calculation.
  float numerator = lambda*(a + b);
  float denominator = beta - (a + b);
  float dp = numerator/denominator ;*/

//Condition of DHT for servo motor rotation.
  if(h >= 1 || rainValue < threshold){
    rotateServo();
  }
}

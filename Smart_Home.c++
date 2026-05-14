#define SOIL A1 
#define TRIG 5
#define ECHO 4

#define LED1 8
#define LED2 9
#define LED3 10

#define BUZZER 11
#define GAZ A0

#include <Servo.h>

Servo myServo;
int servoPin = 3;

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

long duration;
int distance;

int gazValue = 0 ; 
int seuilGaz = 200 ;

int soilValue = 0;
int seuilSoil = 600; 

int sensorPin = 2;

#define TEMP A2
float temperature = 0;


void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  
  myServo.attach(servoPin);
  myServo.write(0); 

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  pinMode(BUZZER, OUTPUT);
  pinMode(GAZ,INPUT);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("System Ready");
  delay(1500);
  lcd.clear();
  
  pinMode(SOIL, INPUT);
  pinMode(TEMP, INPUT);
  
  
  Serial.begin(9600);

}

void loop() {

  

  gazValue = analogRead(GAZ);
  Serial.println(gazValue);

  if (gazValue > seuilGaz) {
    
    lcd.clear();
    lcd.setCursor(0,1);
    lcd.print("!!! GAZ ALERT !!!");
    delay(1000);
    //lcd.clear();

  
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED3, HIGH);

    tone(BUZZER, 3000); 
    delay(200);

    return; 
  }
  
  else {
    noTone(BUZZER);
    delay(300);
  }

  soilValue = analogRead(SOIL);
  Serial.println(soilValue);

  if (soilValue < seuilSoil) {
    digitalWrite(LED2, HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.println("Soil is DRY!");
    delay(1100);
    lcd.clear();
    

    tone(BUZZER, 1800); 
    delay(400);
    noTone(BUZZER);
    delay(400);

    return; 
  }

  

  // envoyer signal
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // recevoir
  duration = pulseIn(ECHO, HIGH);

  // calcul distance (cm)
  distance = duration * 0.034 / 2;

  Serial.println(distance);

  // reset LEDs
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);
  
  // logique
  if (distance < 50) {
    digitalWrite(LED1, HIGH);
    
    myServo.write(100);

    // beep rapide
    tone(BUZZER, 2500);
    delay(500);
    noTone(BUZZER);
    delay(500);
    
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("DOOR IS OPEN !!!");
    delay(300);
    //lcd.clear();
    digitalWrite(LED1, LOW);
    
  }

  else if (distance >= 50 && distance <= 150) {
    digitalWrite(LED2, HIGH);
    myServo.write(0);
    
    tone(BUZZER, 1800);
    delay(500);
    noTone(BUZZER);
    delay(500);
  }

  else {
    digitalWrite(LED3, HIGH);
    myServo.write(0);
    lcd.print("DOOR IS CLOSED !!!");
    delay(300);
    lcd.clear();
    // aucun son
    digitalWrite(BUZZER, LOW);
    delay(300);
  }
  
    
  int sensorValue = analogRead(TEMP);

  float voltage = sensorValue * (5.0 / 1023.0);

  // TMP36 formule
  temperature = (voltage - 0.5) * 100;

  Serial.println(temperature);

  if (temperature > 37) {

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("HIGH TEMP!");

    lcd.setCursor(0,1);
    lcd.print(temperature);

    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);

    tone(BUZZER, 2200);
    delay(200);
    noTone(BUZZER);
    delay(200);

    return;
  }
 
}

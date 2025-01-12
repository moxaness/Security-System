#include <Servo.h>
#include <LiquidCrystal.h>

Servo monServo;
const int rs=12, e=11, d4=5, d5=4, d6=3, d7=2; 
LiquidCrystal lcd(rs,e,d4,d5,d6,d7);

#define LED_VERTE 13
#define LED_ROUGE 10
#define SERVO_MOTOR 6
#define CAPTEUR_OBSTACLE_TRIGGER 7
#define CAPTEUR_OBSTACLE_ECHO 8
#define C 58.2 //vitesse du son (mm/us)
#define proche 29.412 //distance de securiter (mm)



void setup() {
  pinMode(LED_VERTE, OUTPUT);
  pinMode(LED_ROUGE, OUTPUT);
  pinMode(CAPTEUR_OBSTACLE_TRIGGER, OUTPUT);
  pinMode(CAPTEUR_OBSTACLE_ECHO, INPUT);
  monServo.attach(SERVO_MOTOR);
  lcd.begin(16,2);
  //initialisation
  lcd.setCursor(0,0);
  lcd.print("PORTIERE FERME");
  lcd.setCursor(0,1);
  lcd.print("DISTANCE CALC");
  monServo.write(90);
  digitalWrite(LED_ROUGE,HIGH);
}

void loop() {
      //CALCULE DISTANCE ENTRE LA VOITURE ET L'OBSTACLE
      Serial.print("Calcule de la distace 1 :");
      digitalWrite(CAPTEUR_OBSTACLE_TRIGGER, HIGH);
      delayMicroseconds(10);
      digitalWrite(CAPTEUR_OBSTACLE_TRIGGER, LOW);
      long tempDePing = pulseIn(CAPTEUR_OBSTACLE_ECHO, HIGH);
      //distance=temp/2(le temp d'un traget)*la vitesse du son(capteur ulrasons)
      long distanceObstacle1 = tempDePing / 2 * C;
      Serial.println(distanceObstacle1+" mm");

      //attendre 1s avant de recalculer la distance
      delay(1000);
      Serial.print("Calcule de la distace 2 :");
      digitalWrite(CAPTEUR_OBSTACLE_TRIGGER, HIGH);
      delayMicroseconds(10);
      digitalWrite(CAPTEUR_OBSTACLE_TRIGGER, LOW);
      tempDePing = pulseIn(CAPTEUR_OBSTACLE_ECHO, HIGH);
      //distance=temp/2(le temp d'un traget)*la vitesse du son(capteur ulrasons)
      long distanceObstacle2 = tempDePing / 2 * C;
      Serial.println(distanceObstacle2+" mm");
      
      //VOIR SI L'OBSTACLE EST IMOBILE OU S'ELLOIGNE OU APPROCHE VITE/LENTEMENT
      long isObstacle = distanceObstacle1 - distanceObstacle2;

      if (isObstacle < 20 && distanceObstacle2 > proche ) {//obstacle imobile/lent ET est loin de la portiere
        lcd.setCursor(9,0);
        lcd.print("OUVERTE");
        lcd.setCursor(0,1);
        lcd.print("PAS DE DANGER");
        monServo.write(0);
        digitalWrite(LED_ROUGE,LOW);
        digitalWrite(LED_VERTE,HIGH);
        delay(500);
        digitalWrite(LED_VERTE,LOW);
        delay(500);
      }
      else {// il y a un obstacle
        lcd.setCursor(9,0);
        lcd.print("FERME  ");
        lcd.setCursor(0,1);
        lcd.print("ATTENTION DANGER");
        monServo.write(90);
        digitalWrite(LED_ROUGE,HIGH);
        delay(500);
        digitalWrite(LED_ROUGE,LOW);
        delay(500);
      }
}


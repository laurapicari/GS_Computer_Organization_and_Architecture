#include <Adafruit_LiquidCrystal.h>
 
Adafruit_LiquidCrystal lcd_1(0);

int celsius = 0;
int sensor = 0;
int ledVermelho1 = 12;
int ledAmarelo1 = 13;
int ledVerde1 = 8;
int buzzer = 6;

int ldr = A1;
int valorLDR;
int ledVermelho2 = 4;
int ledAmarelo2 = 3;
int ledVerde2 = 5;
int buzzer2 = 9;


int potenciometro = A2;
int valorPot;
int buzzer3 = 2;
int ledVermelho3 = 10; 
int ledAmarelo3 = 11;
int ledVerde3 = 7;

 
void setup()
{
  lcd_1.begin(16, 2);
  lcd_1.setBacklight(1);
  
  pinMode(ledVermelho1, OUTPUT);
  pinMode(ledVerde1, OUTPUT);
  pinMode(ledAmarelo1, OUTPUT);
  
  pinMode(ledVermelho2, OUTPUT);
  pinMode(ledVerde2, OUTPUT);
  pinMode(ledAmarelo2, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(buzzer2, OUTPUT);
  
 
  pinMode(ledVermelho3, OUTPUT);
  pinMode(ledVerde3, OUTPUT);
  pinMode(ledAmarelo3, OUTPUT);
  pinMode(buzzer3, OUTPUT);
  
  pinMode(A0, INPUT);
  pinMode(potenciometro, INPUT); 
  Serial.begin(9600);
}
 
void loop()
{
 
  sensor = analogRead(A0);
  celsius = map(((analogRead(A0) - 20) * 3.04), 0, 1023, -40, 125);
  valorLDR = analogRead(ldr);
  valorPot = analogRead(potenciometro);

 
  lcd_1.clear();
  
 
  lcd_1.setCursor(0, 0);
  lcd_1.print("C:");
  lcd_1.print(celsius);
  lcd_1.print("  LDR:");
  lcd_1.print(valorLDR);
  
 
  lcd_1.setCursor(0, 1);
  lcd_1.print("POT:");
  lcd_1.print(valorPot);

 
  Serial.print("medida do sensor = ");
  Serial.println(sensor);
  Serial.print("temperatura =");
  Serial.println(celsius);
  Serial.print("quantidade de luz:");
  Serial.println(valorLDR);
  Serial.print("Valor do Potenciometro: ");
  Serial.println(valorPot);
  
 

  
  if (celsius >= 20 && celsius <= 26) {
    digitalWrite(ledVermelho1, LOW);
    digitalWrite(ledAmarelo1, LOW);
    digitalWrite(ledVerde1, HIGH);
    noTone(buzzer);
  }
  else if (celsius < 20 && celsius >= 15) {
    digitalWrite(ledVerde1, LOW);
    digitalWrite(ledVermelho1, LOW);
    digitalWrite(ledAmarelo1, HIGH);
    delay(1000);
    digitalWrite(ledAmarelo1, LOW);
    delay(1000);
    tone(buzzer, 1000);
    delay(100);
  }
  else if (celsius < 15) {
    digitalWrite(ledAmarelo1, LOW);
    digitalWrite(ledVerde1, LOW);
    digitalWrite(ledVermelho1, HIGH);
    tone(buzzer, 2000);
    delay(100);
  }
  else if (celsius > 26 && celsius <= 29 ) {
    digitalWrite(ledVerde1, LOW);
    digitalWrite(ledVermelho1, LOW);
    digitalWrite(ledAmarelo1, HIGH);
    delay(500);
    digitalWrite(ledAmarelo1, LOW);
    delay(500);
    tone(buzzer, 1000);
    delay(100);
  }
  else if (celsius >= 30) {
    digitalWrite(ledAmarelo1, LOW);
    digitalWrite(ledVerde1, LOW);
    digitalWrite(ledVermelho1, HIGH);
    tone(buzzer, 2000);
    delay(100);
  }

 
  if (valorLDR >= 0 && valorLDR <= 350){
    digitalWrite(ledVermelho2, LOW);
    digitalWrite(ledAmarelo2, LOW);
    digitalWrite(ledVerde2, HIGH);
    noTone(buzzer2);
  }
  else if (valorLDR > 350 && valorLDR <= 500){
    digitalWrite(ledVerde2, LOW);
    digitalWrite(ledVermelho2, LOW);
    digitalWrite(ledAmarelo2, HIGH);
    delay(500);
    digitalWrite(ledAmarelo2, LOW);
    delay(500);
    tone(buzzer2, 1000);
    delay(100);
  }
  else if (valorLDR > 500){
    digitalWrite(ledAmarelo2, LOW);
    digitalWrite(ledVerde2, LOW);
    digitalWrite(ledVermelho2, HIGH);
    tone(buzzer2, 2000);
    delay(100);    
  }


  if (valorPot >= 0 && valorPot <= 500) {
    digitalWrite(ledVermelho3, LOW);
    digitalWrite(ledAmarelo3, LOW);
    digitalWrite(ledVerde3, HIGH);
    noTone(buzzer3);
  }  
  else if (valorPot > 500 && valorPot <= 700) {
    digitalWrite(ledVerde3, LOW);
    digitalWrite(ledAmarelo3, HIGH);
    delay(500);
    digitalWrite(ledAmarelo3, LOW);
    delay(500);
    digitalWrite(ledVermelho3, LOW);
    tone(buzzer3,1000);
    delay(100);
  }
  else if (valorPot > 700){
    digitalWrite(ledVerde3, LOW);
    digitalWrite(ledAmarelo3, LOW);
    digitalWrite(ledVermelho3, HIGH);
    tone(buzzer3,2000);
  }

  delay(50); 
}
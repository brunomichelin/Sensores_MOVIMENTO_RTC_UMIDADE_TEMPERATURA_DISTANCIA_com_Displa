#include <Wire.h> 
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Ultrasonic.h>

//Define os pinos para o trigger e echo
#define pino_trigger 11
#define pino_echo 12

RTC_DS1307 rtc;
LiquidCrystal_I2C lcd(0x27, 20, 4);
DHT dht(A0, DHT11);
Ultrasonic ultrasonic(pino_trigger, pino_echo);

int sensorPin = 13;
int buzzerPin = 10;
int leitura = 0;
bool estadoSensor = false;

void setup()
{
  Serial.begin(9600);
  
  pinMode(sensorPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  
  Wire.begin();
  dht.begin();
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  
  if (!rtc.begin()) {
    lcd.print("RTC Off!");
    while (1);
  }
 
  if (!rtc.isrunning()) {
    lcd.print("RTC Set Time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}

void loop()
{
  lcd.setCursor(0, 0);
  leitura = digitalRead(sensorPin);
  if (leitura == HIGH) {
    if (estadoSensor == false) {
      lcd.print("MOVIMENTO!");
      estadoSensor = true;
    }
  } else {
    if (estadoSensor == true) {
      lcd.print("SEM MOVIMENTO!");
      estadoSensor = false;
    }
  }

  lcd.setCursor(0,1);
  DateTime now = rtc.now();
 
  // Imprime a data no formato DD/MM/AAAA

  char tempo[18];
  int dia, mes, ano, hora, minuto, segundo;
  
  dia = now.day();
  mes = now.month();
  ano = now.year();
  
  hora = now.hour();
  minuto = now.minute();
  segundo = now.second();

  sprintf(tempo, "%02d/%02d/%04d %02d:%02d:%02d", dia, mes, ano, hora, minuto, segundo);
  lcd.print(tempo);

  lcd.setCursor(0,2);

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(t) || isnan(h)) {
    lcd.print("DHT Erro!");
  } else {
    lcd.print("U:");
    lcd.print(h, 1);
    lcd.print("% T:");
    lcd.print(t, 1);
    lcd.print("*C");
  }

  lcd.setCursor(0,3);
  
  float cmMsec;
  long microsec = ultrasonic.timing();
  cmMsec = ultrasonic.convert(microsec, Ultrasonic::CM);
  lcd.print("Dist: ");
  lcd.print(cmMsec);
  lcd.print(" cm");

  if (cmMsec < 10) {
    digitalWrite(buzzerPin, HIGH);
    delay(500);
    digitalWrite(buzzerPin, LOW);
  }
  
  delay(1000);
  lcd.clear();
}

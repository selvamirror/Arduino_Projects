#include <SoftwareSerial.h>

SoftwareSerial gsm(2, 3); // RX, TX

#define SENSOR_PIN 7
#define BUZZER 8

bool alertSent = false;

String number1 = "+918838184180";
String number2 = "+918778492453";



void setup() {
  pinMode(SENSOR_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(BUZZER, LOW);

  Serial.begin(9600);
  gsm.begin(9600);

  delay(3000);
  gsm.println("AT");
  delay(1000);
  gsm.println("AT+CMGF=1");   // SMS text mode
  delay(1000);
}

void loop() {

  int beamStatus = digitalRead(SENSOR_PIN);

  // Beam Interrupted
  if (beamStatus == HIGH  && !alertSent) {

    delay(2000); // 2 sec confirmation

    if (digitalRead(SENSOR_PIN) == HIGH ) {

      digitalWrite(BUZZER, HIGH);

      sendSMS(number1);
      delay(5000);
      sendSMS(number2);
      
      alertSent = true;
    }
  }

  // Beam Restored
  if (beamStatus == LOW) {
    digitalWrite(BUZZER, LOW);
    alertSent = false;
  }

  delay(200);
}

void sendSMS(String number) {
  gsm.print("AT+CMGS=\"");
  gsm.print(number);
  gsm.println("\"");
  delay(1000);

  gsm.println("WARNING!");
  gsm.println("Unauthorized movement detected");
  gsm.println("by laser security system.");

  delay(500);
  gsm.write(26);  // CTRL+Z
  delay(5000);
}

# 1 "C:\\Users\\yassf\\AppData\\Local\\Temp\\tmp6arpfgf_"
#include <Arduino.h>
# 1 "C:/Users/yassf/Downloads/projet_OI_finale/projet_OI_finale.ino"
#include <Arduino.h>
#include <Wire.h>
#include <Chrono.h>

Chrono monChrono;
void setup();
void loop();
#line 7 "C:/Users/yassf/Downloads/projet_OI_finale/projet_OI_finale.ino"
void setup() {
    Serial.begin(115200);
    Wire.begin();
}

void loop() {


    if (monChrono.hasPassed(22)) {
        monChrono.restart();

        Wire.requestFrom(0x52, 3);

        if (Wire.available() >= 3) {
            int x = Wire.read();
            int y = Wire.read();
            int bouton = Wire.read();

            Serial.print("X : ");
            Serial.print(x);
            Serial.print(" Y : ");
            Serial.print(y);
            Serial.print(" Bouton : ");
            Serial.println(bouton);
        } else {
            Serial.println("Joystick non detecte");
        }
    }
}
#include <Arduino.h>
#include <Wire.h>

// Interrupteur du bouton d'arcade
#include <Bounce2.h>
Bounce2::Button bouton;

// Encodeur M5 (I2C 0x40)
#include <M5_Encoder.h>
M5_Encoder monEncodeur;

// Bibliothèque pour envoyer des messages OSC via le port série
#include <MicroOscSlip.h>
MicroOscSlip<128> monOsc(&Serial);

// Joystick M5 V1.1 (I2C 0x52) : lu à intervalles réguliers
#include <Chrono.h>
Chrono chronoJoystick;
const uint8_t ADRESSE_JOYSTICK = 0x52;
int dernierBoutonJoy = -1;

// FONCTION APPELÉE LORSQU’UN MESSAGE OSC EST REÇU
void traiterMessageOsc(MicroOscMessage &message)
{
    // SI L’ADRESSE DU MESSAGE EST "/lumiere" ET QUE LE MESSAGE CONTIENT UN ARGUMENT ENTIER ("i") :
    if (message.checkOscAddressAndTypeTags("/lumiere", "i"))
    {
        int valeur = message.nextAsInt(); // RÉCUPÉRER L’ENTIER ("i")

        digitalWrite(3, valeur); // ASSIGNER LA VALEUR A LA DEL
    }
}

void setup()
{
    Serial.begin(115200);

    bouton.attach(2, INPUT_PULLUP);
    bouton.setPressedState(LOW);

    pinMode(3, OUTPUT);

    Wire.begin(); // Active mon I2C qui est le connecteur blanc grove
    Wire.setClock(100000);
    monEncodeur.begin(); // Démarre l'encodeur
    Wire.setClock(100000);
}

void loop()
{
    monOsc.onOscMessageReceived(traiterMessageOsc); // ACQUISITION DES MESSAGES

    // ---- Bouton d'arcade : événement discret ----
    bouton.update();

    if (bouton.pressed())
    { // Bouton vient d’être appuyé
        monOsc.sendInt("/but0", 1);
    }

    if (bouton.released())
    { // Bouton vient d’être relâché
        monOsc.sendInt("/but0", 0);
    }

    // ---- Encodeur ----
    monEncodeur.update();                                    // Mise à jour des valeurs de l’encodeur.
    int changementEncodeur = monEncodeur.getEncoderChange(); // Lecture du changement depuis la dernière lecture

    if (changementEncodeur != 0) // Si la valeur de l'encodeur n'est pas égale à 0
    {
        monOsc.sendInt("/enc/rot", changementEncodeur);
    }

    // ---- Joystick : flux continu ----
    if (chronoJoystick.hasPassed(20))
    {                               // SI LE CHRONO DÉPASSE 20 MILLISECONDES
        chronoJoystick.restart();   // REPARTIR LE CHRONO

        uint8_t recus = Wire.requestFrom(ADRESSE_JOYSTICK, (uint8_t)3);

        if (recus >= 3)
        {
            int x = Wire.read();
            int y = Wire.read();
            int b = Wire.read();

            monOsc.sendInt("/joy/x", x); // ENVOYER LA VALEUR
            monOsc.sendInt("/joy/y", y); // ENVOYER LA VALEUR

            // Le bouton du joystick est un événement discret : envoyé seulement s'il change
            if (b != dernierBoutonJoy)
            {
                dernierBoutonJoy = b;
                monOsc.sendInt("/joy/but", b);
            }
        }
    }
}
#include <IRremote.h>

// Définition de la broche de réception IR
const int pinIR = 4;
#define RELAIS 2

unsigned long MS;
unsigned long start;
unsigned long delaisMax = 0;
bool interuptOnOff = false;

const unsigned long codeOnOff = 3125149440;
const unsigned long code2 = 3877175040;
const unsigned long code3 = 2707357440;
const unsigned long code4 = 4144561920;
const unsigned long code5 = 3810328320;
const unsigned long code6 = 2774204160;
const unsigned long code7 = 3175284480;
const unsigned long code8 = 2907897600;
const unsigned long code9 = 3041591040;
const unsigned long code0 = 0;

void setup() {
  // Initialisation de la communication série
  Serial.begin(9600);

  Serial.println("===================================================================");
  Serial.println("\tLancement du programme \"PRISE CONNECTEE V1.0.0\" By Harold CONAN");
  Serial.println("===================================================================");

  start=millis();

  // Activation du récepteur IR
  IrReceiver.begin(pinIR, ENABLE_LED_FEEDBACK);

  // partie interupteur
  pinMode(RELAIS,OUTPUT);
}

void loop() {

  MS = millis()-start;

  long minutes = (MS / 1000) / 60;

  if( delaisMax != 0 )
  {
    if( minutes > delaisMax )
    {
      digitalWrite(RELAIS, LOW);
      delaisMax=0;
      interuptOnOff = false;
      Serial.println("Prise OFF par timer au bout de " + String(minutes) + " minutes");
    }
  }

  if (IrReceiver.decode()) {
    // Si un signal infrarouge est reçu
    switch (IrReceiver.decodedIRData.decodedRawData) {
      case codeOnOff : 
        interuptOnOff = !interuptOnOff;
        if( interuptOnOff )
        {
          Serial.println("Prise ON");
          digitalWrite(RELAIS, HIGH);
        }
        else
        {
          Serial.println("Prise OFF");
          digitalWrite(RELAIS, LOW);
        }
      break;
      case code0 :
        Serial.println("Rien");
        break;
      case code2 :
        activerTimer(5);
        Serial.println("code2");
        break;
      case code3 :
        activerTimer(10);
        Serial.println("code3");
        break;
      case code4 :
        activerTimer(15);
        Serial.println("code4");
        break;
      case code5 :
        activerTimer(30);
        Serial.println("code5");
        break;
      case code6 :
        activerTimer(60);
        Serial.println("code6");
        break;
      case code7 :
        activerTimer(90);
        Serial.println("code7");
        break;
      case code8 :
        activerTimer(120);
        Serial.println("code8");
        break;
      case code9 :
        activerTimer(180);
        Serial.println("code9");
        break;
      default:
        Serial.println("Connais pas le bouton : \"" + String(IrReceiver.decodedIRData.decodedRawData) + "\"");
      break;
    }
    // Remise à zéro du récepteur IR pour la prochaine réception
    IrReceiver.resume();
  }
}

void activerTimer(long delais)
  {
    if( !interuptOnOff )
    {
      digitalWrite(RELAIS, HIGH);
      delay(1000);
    }
    digitalWrite(RELAIS, LOW);
    delaisMax = delais;
    Serial.println("Delai set à " + String(delaisMax) + " minutes");
    start=millis();
    delay(1000);
    digitalWrite(RELAIS, HIGH);
    interuptOnOff = true;
  }
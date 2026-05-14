#include <ArduinoBLE.h>
#include <Servo.h>
#include <RPC.h>


String currentID = "";
String currentValue = "";
bool readingID = false;
bool readingValue = false;
/*legenda per i servo:
  WRIST -> POLSI
  servoWLF --> servo Wrist Left Forward
  servoWRF --> servo Wrist Right Forward
  servoWLB --> servo Wrist Left Back
  servoWRB --> servo Wrist Right Back
  ARM -> GAMBE
  servoALF --> servo Arm Left Forward
  servoARF --> servo Arm Right Forward
  servoALB --> servo Arm Left Back
  servoARB --> servo Arm Right Back
  JOINT -> ANCHE
  servoJLF --> servo Joint Left Forward
  servoJRF --> servo Joint Right Forward
  servoJLB --> servo Joint Left Back
  servoJRB --> servo Joint Right Back
  
*/
Servo servoWLF;
Servo servoWRF;
Servo servoWLB;
Servo servoWRB;
Servo servoALF;
Servo servoARF;
Servo servoALB;
Servo servoARB;
Servo servoJLF;
Servo servoJRF;
Servo servoJLB;
Servo servoJRB;
int W = 70;
int A = 80;
int J = 50;



bool modalitaAutomatica = true; // di default attiva

BLEService controlService("6E400001-B5A3-F393-E0A9-E50E24DCCA9E");

BLECharacteristic rxChar("6E400003-B5A3-F393-E0A9-E50E24DCCA9E",
                         BLERead | BLEWrite | BLEWriteWithoutResponse,
                         20); // max lunghezza
unsigned long lastCommandTime = 0;
const unsigned long commandInterval = 600; // intervallo minimo in ms

void processaComando(String comando) {
  int spazioIndex = comando.indexOf(' ');
  if (spazioIndex == -1) {
    Serial.println("Formato errato. Usa: NOME_SERVO ANGOLO");
    return;
  }

  String nomeServo = comando.substring(0, spazioIndex);
  int angolo = comando.substring(spazioIndex + 1).toInt();

  if (angolo < 0 || angolo > 180) {
    Serial.println("Angolo non valido (0-180)");
    return;
  }

  Servo* servo = getServoByName(nomeServo);
  if (servo == nullptr) {
    Serial.print("Servo non trovato: ");
    Serial.println(nomeServo);
    return;
  }

  servo->write(angolo);
  Serial.print("Servo ");
  Serial.print(nomeServo);
  Serial.print(" impostato a ");
  Serial.println(angolo);
}

Servo* getServoByName(String nome) {
  nome.toUpperCase();

  if (nome == "WLF") return &servoWLF;
  if (nome == "WRF") return &servoWRF;
  if (nome == "WLB") return &servoWLB;
  if (nome == "WRB") return &servoWRB;
  if (nome == "ALF") return &servoALF;
  if (nome == "ARF") return &servoARF;
  if (nome == "ALB") return &servoALB;
  if (nome == "ARB") return &servoARB;
  if (nome == "JLF") return &servoJLF;
  if (nome == "JRF") return &servoJRF;
  if (nome == "JLB") return &servoJLB;
  if (nome == "JRB") return &servoJRB;

  return nullptr;
}


void setup() {
   // Collega i servomotori ai pin 
  servoWRF.attach(0);  servoARF.attach(1);
  servoJRF.attach(2);  servoJLF.attach(3);
  servoALF.attach(4);  servoWLF.attach(5);
  servoWRB.attach(15);  servoARB.attach(6);
  servoJRB.attach(7);  servoJLB.attach(8);
  servoALB.attach(9); servoWLB.attach(10);
  
  delay(5000);
  RPC.begin();
  RPC.bind("distanzaLetta", riceviDistanza);


  
  Serial.begin(9600);
  while (!Serial && millis() < 3000);  // aspetta max 3 secondi


  //pinMode(LED_BUILTIN, OUTPUT); // Imposta LED come output
  posizioneIniziale();

  if (!BLE.begin()) {
    Serial.println("BLE init failed!");
    while (1);
  }

  BLE.setLocalName("PortentaControl");
  BLE.setAdvertisedService(controlService);

  controlService.addCharacteristic(rxChar);
  BLE.addService(controlService);

  rxChar.writeValue("");

  BLE.advertise();
  Serial.println("BLE active. Waiting for connection...");
}

void loop() {
  BLEDevice central = BLE.central(); // Aspetta connessione

  if (central) {
    Serial.print("Connected to: ");
    Serial.println(central.address());

    while (central.connected()) {
      if (rxChar.written()) {
        int len = rxChar.valueLength();
        String data = "";

        for (int i = 0; i < len; i++) {
          data += (char)rxChar.value()[i];
        }


        for (size_t i = 0; i < data.length(); i++) {
          char incomingByte = data[i];

          if (incomingByte == 1) { // SOH
            currentID = "";
            readingID = true;
            readingValue = false;
          }
          else if (incomingByte == 2) { // STX
            readingID = false;
            currentValue = "";
            readingValue = true;
          }
          else if (incomingByte == 3) { // ETX
            readingValue = false;
            
            unsigned long now = millis();
            if (now - lastCommandTime >= commandInterval) {
              processCommand(currentID, currentValue);
              lastCommandTime = now;
            }
          }

          else {
            if (readingID) {
              currentID += incomingByte;
            } else if (readingValue) {
              currentValue += incomingByte;
            }
          }
        }
      }
    }

    Serial.println("Disconnected");
  }
}

void processCommand(String id, String value) {
  Serial.print("Received -> ID: ");
  Serial.print(id);
  Serial.print(" Value: ");
  Serial.println(value);

    if (id == "d0") {
    // Parsing del valore tipo "512,1023"
    int commaIndex = value.indexOf(',');
    if (commaIndex > 0) {
      int x = value.substring(0, commaIndex).toInt();
      int y = value.substring(commaIndex + 1).toInt();

      Serial.print("Joystick X: "); Serial.print(x);
      Serial.print("  Y: "); Serial.println(y);

      // Ora è possibile usare x e y direttamente
      if (x == 512 && y == 1023) {
        alzati();
      }  else if (x == 512 && y == 0) {
        siediti();
      }
  }
}
//per il momento la funzione relativa al movimento controllato dal joystick stampa solo sul monitor seriale la direzione
  else if (id == "d1") {
    // Parsing del valore tipo "512,1023"
    int commaIndex = value.indexOf(',');
    if (commaIndex > 0) {
      int x = value.substring(0, commaIndex).toInt();
      int y = value.substring(commaIndex + 1).toInt();

      Serial.print("Joystick X: "); Serial.print(x);
      Serial.print("  Y: "); Serial.println(y);

      // Ora puoi usare x e y direttamente
      if (x >= 350 && x <= 700 && y >= 530 && y <= 1023) {
        avanti();
      } else if (x >= 0 && x <= 500 && y >= 300 && y <= 800) {
        sinistra();
      } else if (x >= 530 && x <= 1023 && y >= 300 && y <= 800) {
        destra();
      } else if (x >= 350 && x <= 700 && y >= 0 && y <= 500) {
        indietro();
      } else if (x >= 490 && x <=600 && y >= 490 && y <= 600) {
        Serial.println("Joystick neutro");
      } else {
        Serial.println("Comando joystick non riconosciuto");
      }

    }
  }
    



  else if (id == "sw0") {
    if (value == "1") {
      modalitaAutomatica = true;
      Serial.println("Modalità automatica ATTIVATA");
    } else if (value == "0") {
      modalitaAutomatica = false;
      Serial.println("Modalità automatica DISATTIVATA");
    }
  }
  else if(id == "t0"){
    processaComando(value);
  }
}

void avanti(){
  Serial.println("Avanti");
}

void destra(){
  Serial.println("Destra");
}

void sinistra(){
  Serial.println("Sinistra");
}

void indietro(){
  Serial.println("indietro");
}

void muovi4ServiLento(Servo& s1, int a1, int t1,
                      Servo& s2, int a2, int t2,
                      Servo& s3, int a3, int t3,
                      Servo& s4, int a4, int t4,
                      int velocita) {
  bool finito = false;

  while (!finito) {
    finito = true;

    if (a1 != t1) {
      a1 += (t1 > a1) ? 1 : -1;
      s1.write(a1);
      finito = false;
    }

    if (a2 != t2) {
      a2 += (t2 > a2) ? 1 : -1;
      s2.write(a2);
      finito = false;
    }

    if (a3 != t3) {
      a3 += (t3 > a3) ? 1 : -1;
      s3.write(a3);
      finito = false;
    }

    if (a4 != t4) {
      a4 += (t4 > a4) ? 1 : -1;
      s4.write(a4);
      finito = false;
    }

    delay(velocita);
  }
}
void posizioneIniziale() {
  servoJLF.write(90+5); //-15 allarga
  servoJRF.write(75+10);//+5 allarga
  servoJLB.write(130); //+allarga
  servoJRB.write(75-15); //-10 allarga
  servoWLF.write(90);  //+10 allarga //145
  servoWRF.write(150);  
  servoWLB.write(25); 
  servoWRB.write(155); //+15 stringe 
  servoALF.write(80+45);//+20 va indietro
  servoARF.write(80-30); 
  servoALB.write(80+40); 
  servoARB.write(80-40); //- va dietro
}

void alzati(){
   muovi4ServiLento(
      servoWLF, servoWLF.read(), 70,
      servoWRF, servoWRF.read(), 175, 
      servoALF, servoALF.read(), 145,
      servoARF, servoARF.read(), 20,
      25
    );
     muovi4ServiLento(
      servoWLB, servoWLB.read(), 25,
      servoWRB, servoWRB.read(), 155, 
      servoALB, servoALB.read(), 120,
      servoARB, servoARB.read(), 40,
      25
    );
    delay(200);
     muovi4ServiLento(
      servoWLF, servoWLF.read(), 90,
      servoWRF, servoWRF.read(), 155, 
      servoALF, servoALF.read(), 125,
      servoARF, servoARF.read(), 50,
      25
    );
}
void siediti() {
   muovi4ServiLento(
      servoWLB, servoWLB.read(), 0,
      servoWRB, servoWRB.read(), 180, 
      servoALB, servoALB.read(), 160,
      servoARB, servoARB.read(), 0,
      25
    );
     /*muovi4ServiLento(
      servoWLF, servoWLF.read(), 80,
      servoWRF, servoWRF.read(), 160, 
      servoALF, servoALF.read(), 135,
      servoARF, servoARF.read(), 40,
      25
    );*/
    muovi4ServiLento(
      servoWLF, servoWLF.read(), 120,
      servoWRF, servoWRF.read(), 120, 
      servoALF, servoALF.read(), 100,
      servoARF, servoARF.read(), 80,
      25
    );
}


void riceviDistanza(float distanza) {
  if (!modalitaAutomatica) return;  // ignora se non in automatico

  Serial.print("Distanza da M4: ");
  Serial.print(distanza);
  Serial.println(" cm");

 if(distanza < 25){
     muovi4ServiLento(
      servoWLB, servoWLB.read(), 0,
      servoWRB, servoWRB.read(), 180, 
      servoALB, servoALB.read(), 140,
      servoARB, servoARB.read(), 20,
      25
    );
  }
   else {
     muovi4ServiLento(
      servoWLB, servoWLB.read(), 25,
      servoWRB, servoWRB.read(), 155, 
      servoALB, servoALB.read(), 120,
      servoARB, servoARB.read(), 40,
      25
    );
    delay(200);
    posizioneIniziale();
  }
}



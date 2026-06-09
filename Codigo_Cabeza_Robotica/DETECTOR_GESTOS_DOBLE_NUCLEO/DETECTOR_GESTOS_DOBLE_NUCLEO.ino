#include <Seeed_Arduino_SSCMA.h> //lib groove
#include <HardwareSerial.h> //serial entre xiao y groove
#include <s3servo.h>

SSCMA IA; //crea el objeto ia
s3servo motor;

TaskHandle_t tareaIA;
TaskHandle_t tareaServo;

int ultgesto=-1; //guarda el ultimo gesto
unsigned long ultiempo=0; //tiempo de la ultima detección buena
const int tiempoespera=50; //espera entre detecciones repetidas
int resultado;
int gesto=-1;
int pimot=4;
unsigned long tiempoactual;

int angulo=90;
bool direccion=true; //true derecha y false izquierda
unsigned long ultimomovimiento=0;
unsigned long ultimainferencia=0;

int x, y, w, h;
int angulotr=90;

void LaL(){ //mover servo de lado a lado

  if(millis()-ultimomovimiento>=1){ //controlar velocidad del movimiento
    ultimomovimiento=millis();

    if(direccion==true){
      angulo+=1;
    }
    else{
      angulo-=1;
    }

    angulo=constrain(angulo,0,180);
    motor.write(angulo);

    if(angulo>=180){
      direccion=false;
    }
    if(angulo<=0){
      direccion=true;
    }
  }
}

void tareaInferencia(void *parameter){

  while(true){

    if(millis()-ultimainferencia>=5){

      ultimainferencia=millis();
      resultado=IA.invoke(1, false, false);

      if(resultado==0 && IA.boxes().size()>0){
        gesto=IA.boxes()[0].target;
        x=IA.boxes()[0].x+(IA.boxes()[0].w/2);
        y=IA.boxes()[0].y;
        w=IA.boxes()[0].w;
        h=IA.boxes()[0].h;

        angulotr=map(x,0,240,0,180);
        angulotr=constrain(angulotr,0,180);
      }
    }
  }
}

void tareaMovimiento(void *parameter){
  while(true){
    tiempoactual=millis();

    if(gesto!=ultgesto || tiempoactual-ultiempo>tiempoespera){
      ultgesto=gesto;
      ultiempo=tiempoactual;

      Serial.print("Gesto detectado: ");
      Serial.println("");
      Serial.print("X: ");
      Serial.println(x);
      Serial.print("Y: ");
      Serial.println(y);
      Serial.print("W: ");
      Serial.println(w);
      Serial.print("H: ");
      Serial.println(h);

      if(gesto==0){
        Serial.println("PAPEL");
      }
      else if(gesto==1){
        Serial.println("PIEDRA");
      }
      else if(gesto==2){
        Serial.println("TIJERA");
      }
    }

    if(gesto==0){
      angulo=90;
      angulotr=90;
      motor.write(90);
    }
    else if(gesto==1){
      if(angulo<angulotr){
        angulo+=2;
      }
      else if(angulo>angulotr){
        angulo-=2;
      }
      angulo=constrain(angulo,0,180);
      motor.write(angulo);
    }
    else if(gesto==2){
      LaL();
    }
  }
}

void setup() {

  Serial.begin(115200);
  motor.attach(pimot);
  motor.write(90);
  IA.begin();

  xTaskCreatePinnedToCore(
    tareaInferencia,
    "IA",
    10000,
    NULL,
    1,
    &tareaIA,
    0
  );

  xTaskCreatePinnedToCore(
    tareaMovimiento,
    "LOGICA",
    3000,
    NULL,
    1,
    &tareaServo,
    1
  );
}

void loop() {
}
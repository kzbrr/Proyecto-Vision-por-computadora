#include <Seeed_Arduino_SSCMA.h>
#include <s3servo.h>

SSCMA IA;
s3servo motor;

TaskHandle_t tareaIA;
TaskHandle_t tareaServo;

void tareaInferencia(void *parameter){

  int resultado;
  int gesto=-1;
  int ultgesto=-1;

  while(true){

    resultado=IA.invoke(1,false,false);
    if(resultado==0 && IA.boxes().size()>0){

      gesto=IA.boxes()[0].target;
      if(gesto!=ultgesto){
        ultgesto=gesto;
        Serial.print("X: ");
        Serial.println(IA.boxes()[0].x);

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
    }
  }
}

void tareaMotor(void *parameter){

  int angulo=90;
  bool direccion=true;

  while(true){

    motor.write(angulo);

    if(direccion){
      angulo++;
    }
    else{
      angulo--;
    }

    if(angulo>=180){
      direccion=false;
    }

    if(angulo<=0){
      direccion=true;
    }
    vTaskDelay(5/portTICK_PERIOD_MS);
  }
}

void setup(){

  Serial.begin(115200);
  IA.begin();
  motor.attach(4);
  motor.write(90);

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
    tareaMotor,
    "Servo",
    3000,
    NULL,
    1,
    &tareaServo,
    1
  );
}

void loop(){
}
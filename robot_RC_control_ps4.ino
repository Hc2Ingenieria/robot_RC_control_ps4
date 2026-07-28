/*
 * =====================================================================================
 * PROYECTO: Control de Robot RC (Tracción Tanque / Proporcional) con Mando de PS4
 * ENTIDAD: Fundación HC2B
 * SOPORTE TÉCNICO: +57 3188958645
 * COMPATIBILIDAD: Core ESP32 v2.x (v2.0.11 recomendado en Arduino IDE)
 * 
 * DESCRIPCIÓN GENERAL:
 * Firmware diseñado para la tarjeta ESP32 que permite el control inalámbrico en tiempo 
 * real de un chasis robótico diferencial utilizando un mando de PlayStation 4 vía Bluetooth.
 * 
 * NOTA DE COMPATIBILIDAD DE CORE:
 * Este código requiere la versión 2.x del Core de ESP32 (por ejemplo, v2.0.11), ya que 
 * hace uso de las funciones de la API LEDC tradicional (`ledcSetup` y `ledcAttachPin`).
 * 
 * MODOS DE CONTROL IMPLEMENTADOS:
 * 1. Control Proporcional (Modo Tanque): 
 *    - LStickY: Controla sentido y velocidad del motor izquierdo.
 *    - RStickY: Controla sentido y velocidad del motor derecho.
 *    - Incluye zona muerta (-5 a 5) para evitar deriva en reposo y mapeo dinámico de PWM.
 * 
 * 2. Control Digital (Cruceta / D-Pad):
 *    - Flechas (Up, Down, Left, Right) para maniobras directas de avance, retroceso y giro.
 * 
 * 3. Modificador de Velocidad (Turbo / Botón R1):
 *    - Estado R1 = 0 (Suelto): Limita la velocidad máxima a 130/255 (Modo Precisión/Normal).
 *    - Estado R1 = 1 (Presionado): Habilita la potencia máxima a 255/255 (Modo Turbo).
 * 
 * HARDWARE Y PERIFÉRICOS:
 * - Pines Dirección Izquierda: MIA (26), MIR (27) | PWM Izq: GPIO 25 (Canal LEDC 0)
 * - Pines Dirección Derecha:   MDA (12), MDR (14) | PWM Der: GPIO 13 (Canal LEDC 1)
 * =====================================================================================
 */
#include <PS4Controller.h>

void onConnect()
{
  Serial.println("Connected!.");
}

void onDisConnect()
{
  Serial.println("Disconnected!.");    
}

const int frecuencia = 5000;
const int resolucion = 8;
const int ch0=0;
const int ch1=1;

const int mir=27;//27       27
const int mia=26;//26       26
const int mdr=14;//25       12   
const int mda=12;//33       14


int vel=0,vel_izq=0,vel_der=0;
int velt=130;

void setup() {
  Serial.begin(115200);
  PS4.attachOnConnect(onConnect);
  PS4.attachOnDisconnect(onDisConnect);
  PS4.begin("74:30:9d:b8:47:ee"); // c4:d8:d5:96:25:96   "c0:6b:55:f3:0b:5e"   c4:d8:d5:96:25:96  a0:4e:cf:85:bd:b1  0c:60:46:47:b0:94 60:5b:b4:cd:09:ac
  //"68:85:a4:53:e7:88" "b0:05:94:aa:6a:c6"  ac:89:95:9f:f4:a4    3c:56:6e:1f:8d:db   40:99:22:f5:f3:a8
  Serial.println("Ready.");

  pinMode(mia,OUTPUT);
  pinMode(mir,OUTPUT);
  pinMode(mda,OUTPUT);
  pinMode(mdr,OUTPUT);
  ledcSetup(ch0,frecuencia,resolucion);
  ledcSetup(ch1,frecuencia,resolucion);
  ledcAttachPin(25,ch0);  //izq25
  ledcAttachPin(13,ch1);  //der 13
}

void loop() {
 //Serial.println(PS4.LStickY());
  if(PS4.LStickY() > 5 && PS4.Right()==0 && PS4.Left()==0 && PS4.Down() ==0 && PS4.Up() ==0)
  {
    if(PS4.R1()==0){velt=130;}
    if(PS4.R1()==1){velt=255;}
    vel_izq=map(PS4.LStickY(),6,127,0,velt);
    if(vel_izq>velt)
    {
      vel_izq=velt;
    }
    digitalWrite(mia,HIGH);
    digitalWrite(mir,LOW);
    ledcWrite(ch0,vel_izq);
  }
  if(PS4.LStickY() >= -5 && PS4.LStickY() <= 5 && PS4.Right()==0 && PS4.Left()==0 && PS4.Down() ==0 && PS4.Up() ==0 )
  {
    digitalWrite(mia,LOW);
    digitalWrite(mir,LOW);
    ledcWrite(ch0,0);
  }
  if(PS4.LStickY() < -5 && PS4.Right()==0 && PS4.Left()==0 && PS4.Down() ==0 && PS4.Up() ==0)
  {
    if(PS4.R1()==0){velt=130;}
    if(PS4.R1()==1){velt=255;}
    vel_izq=map(PS4.LStickY(),-6,-128,0,velt);
    if(vel_izq>velt)
    {
      vel_izq=velt;
    }
    digitalWrite(mia,LOW);
    digitalWrite(mir,HIGH);
    ledcWrite(ch0,vel_izq);
  }
  if(PS4.RStickY() > 5 && PS4.Right()==0 && PS4.Left()==0 && PS4.Down() ==0 && PS4.Up() ==0)
  {
    if(PS4.R1()==0){velt=130;}
    if(PS4.R1()==1){velt=255;}
    vel_der=map(PS4.RStickY(),6,127,0,velt);
    if(vel_der>velt)
    {
      vel_der=velt;
    }
    digitalWrite(mda,HIGH);
    digitalWrite(mdr,LOW);
    ledcWrite(ch1,vel_der);
  }
  if(PS4.RStickY() >= -5 && PS4.RStickY() <= 5 && PS4.Right()==0 && PS4.Left()==0 && PS4.Down() ==0 && PS4.Up() ==0 )
  {
    digitalWrite(mda,LOW);
    digitalWrite(mdr,LOW);
    ledcWrite(ch1,0);
  }
  if(PS4.RStickY() < -5 && PS4.Right()==0 && PS4.Left()==0 && PS4.Down() ==0 && PS4.Up() ==0)
  {
    if(PS4.R1()==0){velt=130;}
    if(PS4.R1()==1){velt=255;}
    vel_der=map(PS4.RStickY(),-6,-128,0,velt);
    if(vel_der>velt)
    {
      vel_der=velt;
    }
    digitalWrite(mda,LOW);
    digitalWrite(mdr,HIGH);
    ledcWrite(ch1,vel_der);
  }
  if(PS4.R1()==0){velt=130;}
  if(PS4.R1()==1){velt=255;}
  if(PS4.Up()==1)
  {
    digitalWrite(mia,HIGH);
    digitalWrite(mir,LOW);
    ledcWrite(ch0,velt);
    digitalWrite(mda,HIGH);
    digitalWrite(mdr,LOW);
    ledcWrite(ch1,velt);
  }
  if(PS4.R1()==0){velt=130;}
  if(PS4.R1()==1){velt=255;}
  if(PS4.Down()==1)
  {
    digitalWrite(mia,LOW);
    digitalWrite(mir,HIGH);
    ledcWrite(ch0,velt);
    digitalWrite(mda,LOW);
    digitalWrite(mdr,HIGH);
    ledcWrite(ch1,velt);
  }
  if(PS4.R1()==0){velt=130;}
  if(PS4.R1()==1){velt=255;}
  if(PS4.Left()==1)
  {
    digitalWrite(mia,LOW);
    digitalWrite(mir,HIGH);
    ledcWrite(ch0,velt);
    digitalWrite(mda,HIGH);
    digitalWrite(mdr,LOW);
    ledcWrite(ch1,velt);
  }
  if(PS4.R1()==0){velt=130;}
  if(PS4.R1()==1){velt=255;}
  if(PS4.Right()==1)
  {
    digitalWrite(mia,HIGH);
    digitalWrite(mir,LOW);
    ledcWrite(ch0,velt);
    digitalWrite(mda,LOW);
    digitalWrite(mdr,HIGH);
    ledcWrite(ch1,velt);
  }
}

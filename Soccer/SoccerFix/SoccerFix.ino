#include <Arduino.h>
#include <PS4Controller.h>

// --- CONFIGURACIÓN DE PINES ---
#define PWMA 25
#define PWMB 13
#define AI1 27
#define AI2 26
#define BI1 14
#define BI2 12
#define STBY 5

// --- VARIABLES DE CALIBRACIÓN ---
int balance = 0;        
int arranqueMin = 35;   
int limiteMaximo = 230; 
float aceleracion = 0.4; 

// --- VARIABLES INTERNAS ---
float velocidadActual = 0; 
#define DEADZONE 15
#define GIRO_VELOCIDAD_RAPIDA 150
#define GIRO_SUAVE_MAX 40 // Límite de velocidad para cuando el robot gira en su lugar

void configurarMotores() {
  pinMode(PWMA, OUTPUT); pinMode(PWMB, OUTPUT);
  pinMode(AI1, OUTPUT); pinMode(AI2, OUTPUT);
  pinMode(BI1, OUTPUT); pinMode(BI2, OUTPUT);
  pinMode(STBY, OUTPUT); digitalWrite(STBY, HIGH); 
}

void moverMotor(int pwmPin, int pin1, int pin2, int velocidad, bool adelante) {
  digitalWrite(pin1, adelante ? HIGH : LOW);
  digitalWrite(pin2, adelante ? LOW : HIGH);
  analogWrite(pwmPin, constrain(velocidad, 0, 255));
}

void controlarMovimiento() {
  int r2 = PS4.R2Value(); 
  int l2 = PS4.L2Value(); 
  int giroNatural = -PS4.LStickX();
  int giroRapido  = -PS4.RStickX();

  int velocidadA = 0, velocidadB = 0;
  bool adelanteA = true, adelanteB = true;

  bool enMovimiento = (r2 > 0 || l2 > 0);
  bool moverPorR = abs(giroRapido) > DEADZONE;
  bool moverPorL = abs(giroNatural) > DEADZONE;

  if (moverPorR) {
    // Giro de ataque (Rápido sobre el eje)
    velocidadA = velocidadB = GIRO_VELOCIDAD_RAPIDA;
    adelanteA = (giroRapido > 0);
    adelanteB = !adelanteA;
    velocidadActual = 0; 
  } 
  else if (enMovimiento) {
    int valGatillo = (r2 > 0) ? r2 : l2;
    bool esAdelante = (r2 > 0);

    if (velocidadActual < valGatillo) velocidadActual += aceleracion; 
    else velocidadActual = valGatillo; 

    float potencia = pow(velocidadActual / 255.0, 1.2) * 255; 
    int vBase = map((int)potencia, 0, 255, arranqueMin, limiteMaximo);

    float factorBalance = (vBase / 255.0) * balance;
    velocidadA = vBase - (int)factorBalance;
    velocidadB = vBase + (int)factorBalance;
    adelanteA = adelanteB = esAdelante;

    if (moverPorL) {
      float cargaVelocidad = (float)vBase / limiteMaximo; 
      float atenuacionGiro = 1.0 - (cargaVelocidad * 0.6); 
      float factorGiro = (abs(giroNatural) / 127.0) * atenuacionGiro;

      if (giroNatural > 0) velocidadB *= (1.0 - factorGiro);
      else                 velocidadA *= (1.0 - factorGiro);
    }
  } 
  else if (moverPorL) {
    // --- GIRO ESTÁTICO CONTROLADO ---
    // Ahora usa GIRO_SUAVE_MAX para que no se "aloke" al estar parado
    int vGiro = map(abs(giroNatural), 0, 127, arranqueMin, GIRO_SUAVE_MAX);
    velocidadA = velocidadB = vGiro;
    adelanteA = (giroNatural > 0);
    adelanteB = !adelanteA;
    velocidadActual = 0;
  } else {
    velocidadActual = 0;
  }

  moverMotor(PWMA, AI1, AI2, velocidadA, adelanteA);
  moverMotor(PWMB, BI1, BI2, velocidadB, adelanteB);
}

void ajustarValoresConBotones() {
  static unsigned long ultimaMod = 0;
  if (millis() - ultimaMod < 150) return;

  if (PS4.Right()) { balance++; }
  if (PS4.Left())  { balance--; }
  if (PS4.Up())    { arranqueMin = min(100, arranqueMin + 1); }
  if (PS4.Down())  { arranqueMin = max(0, arranqueMin - 1); }
  if (PS4.Triangle()) { aceleracion += 0.05; }
  if (PS4.Cross())    { aceleracion = max(0.05f, aceleracion - 0.05f); }

  ultimaMod = millis();
}

void setup() {
  // Serial eliminado para mayor limpieza y velocidad de ejecución
  configurarMotores();
  PS4.begin();
}

void loop() {
  if (PS4.isConnected()) {
    ajustarValoresConBotones();
    controlarMovimiento();
  }
}
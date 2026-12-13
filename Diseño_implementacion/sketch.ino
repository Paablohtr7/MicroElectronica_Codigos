/*
  GRUPO 3 - MICROELECTRONICA
  Raspberry Pi Pico 2 - RP2350
  Monitor de temperatura LM35DZ (potenciometro como fuente equivalente)
  LM35: 10 mV/C | Amplificador: ganancia 2 | Total: 20 mV/C
  GP26: ADC | GP14: LED VERDE | GP15: LED ROJO
*/

const int PIN_SENSOR = 26;
const int PIN_VERDE = 14;
const int PIN_ROJO = 15;

const float VREF = 3.3f;
const float ADC_MAX = 4095.0f;
const float SENSIBILIDAD = 0.020f;

const float TEMP_ON = 30.0f;
const float TEMP_OFF = 28.0f;

const unsigned long TIEMPO_LECTURA = 100;
const unsigned long TIEMPO_PARPADEO = 333;
const unsigned long TIEMPO_REPORTE = 1000;

bool alarma = false;
bool rojoEncendido = false;

unsigned long tLectura = 0;
unsigned long tParpadeo = 0;
unsigned long tReporte = 0;

int adc = 0;
float voltaje = 0;
float temperatura = 0;

void setup() {
  Serial.begin(115200);

  // Espera hasta 3 s a que el monitor serie se conecte
  unsigned long t0 = millis();
  while (!Serial && millis() - t0 < 3000) {
    delay(10);
  }

  analogReadResolution(12);

  pinMode(PIN_SENSOR, INPUT);
  pinMode(PIN_VERDE, OUTPUT);
  pinMode(PIN_ROJO, OUTPUT);

  digitalWrite(PIN_VERDE, HIGH);
  digitalWrite(PIN_ROJO, LOW);

  Serial.println("SISTEMA GRUPO 3 - VERSION 2");
  Serial.println("Alarma ON: 30 C");
  Serial.println("Alarma OFF: 28 C");
}

void loop() {
  unsigned long ahora = millis();

  // Lectura cada 100 ms
  if (ahora - tLectura >= TIEMPO_LECTURA) {
    tLectura = ahora;

    adc = analogRead(PIN_SENSOR);
    voltaje = adc * VREF / ADC_MAX;
    temperatura = voltaje / SENSIBILIDAD;

    if (!alarma && temperatura >= TEMP_ON) {
      alarma = true;
      rojoEncendido = true;
      tParpadeo = ahora;
      Serial.println("CAMBIO: ALERTA");
    }
    else if (alarma && temperatura <= TEMP_OFF) {
      alarma = false;
      rojoEncendido = false;
      Serial.println("CAMBIO: NORMAL");
    }
  }

  if (!alarma) {
    rojoEncendido = false;
    digitalWrite(PIN_VERDE, HIGH);
    digitalWrite(PIN_ROJO, LOW);
  }
  else {
    digitalWrite(PIN_VERDE, LOW);

    if (ahora - tParpadeo >= TIEMPO_PARPADEO) {
      tParpadeo = ahora;
      rojoEncendido = !rojoEncendido;
    }

    digitalWrite(PIN_ROJO, rojoEncendido ? HIGH : LOW);
  }

  // Diagnostico por monitor serial cada 1 s
  if (ahora - tReporte >= TIEMPO_REPORTE) {
    tReporte = ahora;

      Serial.print("ADC=");
    Serial.print(adc);
    Serial.print(" | V=");
    Serial.print(voltaje, 3);
    Serial.print(" | T=");
    Serial.print(temperatura, 1);
    Serial.print(" C | Estado=");
    Serial.println(alarma ? "ALERTA" : "NORMAL");
  }
  delay(5);
}
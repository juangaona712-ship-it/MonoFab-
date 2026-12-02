// Volante Gamer con ESP32 — v3: pines reales de Conexiones_volante.xlsm
// Borrador listo para probar. No lo compilé aquí: si te marca un error,
// pásame el mensaje y lo corregimos.
//
// Placa: ESP32 DEV KIT V1 (clásico, WROOM-32, según tu pinout).
// Bluetooth sí funciona en esta placa. No es S2.
//
// Conexiones (de tu Excel Conexiones_volante.xlsm):
//  Potenciómetro 10 kΩ, wiper -> GPIO 34 (ADC1_CH6, solo entrada)
//  OLED SSD1306 0.96" -> SDA GPIO 21, SCL GPIO 22 (I2C, no se tocan)
//  LED rojo  -> GPIO 25 (ánodo vía 220/330 Ω, cátodo a GND)
//  LED verde -> GPIO 26 (ánodo vía 220/330 Ω, cátodo a GND)
//  Botones (un lado al GPIO, el otro a GND, INPUT_PULLUP):
//    SW1 = lateral izquierdo -> GPIO 13  (BTN_LAT_IZQ)
//    SW2 = lateral derecho   -> GPIO 14  (BTN_LAT_DER)
//    SW3 = botón A (Xbox)    -> GPIO 16  (BTN_A, RX2)
//    SW4 = botón B (Xbox)    -> GPIO 17  (BTN_B, TX2)
//    SW5 = botón X (Xbox)    -> GPIO 27  (BTN_X)
//    SW6 = botón Y (Xbox)    -> GPIO 32  (BTN_Y)
//  OJO: el Excel no dice qué SW es cada botón, así que tomé el orden
//  en que vienen listados. Si en tu PCB el orden es otro, solo cambia
//  los números en BUTTON_PINS, en orden SW1..SW6.
//  Ninguno usa 21/22 (OLED) ni 34 (potenciómetro). Correcto.
//
// LEDs de estado (lo que hace el código):
//  verde encendido = Bluetooth conectado ("Volante Juan" emparejado)
//  rojo encendido  = esperando conexión
//  Si quieres otro comportamiento (por ejemplo, rojo al presionar un
//  botón), dime y lo cambio.
//
// FALTA SOLO LA CALIBRACIÓN: POT_MIN y POT_MAX siguen en 0 y 4095.
// Gira el volante a tope a cada lado, anota el mínimo y máximo del
// Serial (raw=) y ponlos ahí.
//
// Para instalarlo, en el Arduino IDE ve al Library Manager e instala
// "ESP32-BLE-Gamepad", "NimBLE-Arduino", "Adafruit SSD1306" y
// "Adafruit GFX Library". Empareja "Volante Juan" en
// el Bluetooth de Windows y pruébalo primero en joy.cpl o en un
// probador de gamepad, antes de abrir un juego.

#include <Arduino.h>
#include <BleGamepad.h>

BleGamepad bleGamepad("Volante Juan", "Poly", 100);

const int POT_PIN = 34;      // ADC1, wiper del potenciometro
// Calibracion: gira el volante a tope a cada lado, anota el
// minimo y maximo que imprime el Serial y ponlos aqui.
const int POT_MIN = 0;       // valor con el volante totalmente a la izquierda
const int POT_MAX = 4095;    // valor con el volante totalmente a la derecha
const int DEADZONE = 400;    // zona muerta alrededor del centro (de 32767)
const int SEND_STEP = 150;   // solo envia si el cambio supera esto

// SW1..SW6 -> botones 1..6 del gamepad, en orden de tu Excel.
//   SW1 lat. izq. 13 | SW2 lat. der. 14 | SW3 A 16 | SW4 B 17 | SW5 X 27 | SW6 Y 32
const int BUTTON_PINS[6] = {13, 14, 16, 17, 27, 32};
const unsigned long DEBOUNCE_MS = 20;

// LEDs de estado (ánodo vía 220/330 Ω, cátodo a GND).
const int LED_RED_PIN = 25;    // rojo: esperando conexión Bluetooth
const int LED_GREEN_PIN = 26;  // verde: conectado ("Volante Juan" emparejado)

// Pantalla OLED SSD1306 0.96" por I2C: SDA GPIO 21, SCL GPIO 22.
// Si en tu código anterior se veía al revés, es por la rotación:
// display.setRotation(2) gira la imagen 180°. Si con el 2 se ve
// al revés al contrario, cambia el 2 por 0 y listo.
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C  // si no enciende, prueba 0x3D
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
bool oledOk = false;

int filtered = 0;
int lastSent = 0;
unsigned long lastPrint = 0;

bool buttonState[6] = {false, false, false, false, false, false};
bool lastReading[6] = {true, true, true, true, true, true};
unsigned long lastDebounce[6] = {0, 0, 0, 0, 0, 0};
int lastButtonPressed = -1;  // último botón presionado, para mostrarlo en la OLED
const char* BUTTON_NAMES[6] = {"LAT IZQ", "LAT DER", "A", "B", "X", "Y"};

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);          // 0 a 4095
  analogSetAttenuation(ADC_11db);
  filtered = analogRead(POT_PIN);

  for (int i = 0; i < 6; i++) {
    if (BUTTON_PINS[i] >= 0) {
      pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    } else {
      Serial.print("SW");
      Serial.print(i + 1);
      Serial.println(": sin pin configurado, desactivado.");
    }
  }

  // LEDs de estado.
  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);
  digitalWrite(LED_RED_PIN, HIGH);   // al arrancar: esperando conexión
  digitalWrite(LED_GREEN_PIN, LOW);

  // Pantalla OLED (SDA 21, SCL 22). Si no se detecta, el volante
  // sigue funcionando igual: solo avisa por Serial y sigue.
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("OLED no detectada (revisa SDA 21 / SCL 22 y la direccion 0x3C o 0x3D).");
  } else {
    oledOk = true;
    display.setRotation(2);  // <-- el giro de 180° que corrige la pantalla al revés
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("VOLANTE JUAN");
    display.println("Esperando BT...");
    display.display();
  }

  BleGamepadConfiguration config;
  // (rudder, throttle, accelerator, brake, steering)
  config.setWhichSimulationControls(false, false, false, false, true);
  config.setSimulationMin(-32767);
  config.setSimulationMax(32767);
  bleGamepad.begin(&config);
  Serial.println("Volante BLE listo. Busca 'Volante Juan' en Bluetooth.");
}

void loop() {
  int raw = analogRead(POT_PIN);
  filtered = (filtered * 85 + raw * 15) / 100;  // suavizado

  int steering = map(filtered, POT_MIN, POT_MAX, -32767, 32767);
  steering = constrain(steering, -32767, 32767);
  if (abs(steering) < DEADZONE) steering = 0;

  if (bleGamepad.isConnected() && abs(steering - lastSent) > SEND_STEP) {
    bleGamepad.setSteering(steering);
    lastSent = steering;
  }

  // Botones SW1-SW6 con debounce sencillo.
  for (int i = 0; i < 6; i++) {
    if (BUTTON_PINS[i] < 0) continue;
    bool reading = digitalRead(BUTTON_PINS[i]);  // LOW = presionado
    if (reading != lastReading[i]) {
      lastDebounce[i] = millis();
      lastReading[i] = reading;
    }
    if (millis() - lastDebounce[i] > DEBOUNCE_MS) {
      bool pressed = (reading == LOW);
      if (pressed != buttonState[i]) {
        buttonState[i] = pressed;
        if (pressed) lastButtonPressed = i;  // para mostrarlo en la OLED
        if (bleGamepad.isConnected()) {
          if (pressed) bleGamepad.press(BUTTON_1 + i);
          else bleGamepad.release(BUTTON_1 + i);
        }
        Serial.print("SW");
        Serial.print(i + 1);
        Serial.println(pressed ? " presionado" : " soltado");
      }
    }
  }

  if (millis() - lastPrint > 200) {
    lastPrint = millis();
    Serial.print("raw="); Serial.print(raw);
    Serial.print(" filtrado="); Serial.print(filtered);
    Serial.print(" steering="); Serial.println(steering);

    // LEDs de estado: verde = conectado, rojo = esperando conexión.
    bool connected = bleGamepad.isConnected();
    digitalWrite(LED_GREEN_PIN, connected ? HIGH : LOW);
    digitalWrite(LED_RED_PIN, connected ? LOW : HIGH);

    // Pantalla: giro del volante, estado BT y último botón presionado.
    // setRotation(2) ya se puso en setup: es lo que endereza el texto.
    if (oledOk) {
      display.clearDisplay();
      display.setTextSize(1);
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(0, 0);
      display.println("VOLANTE JUAN");
      display.print("Giro: ");
      display.println(steering);
      int bar = map(steering, -32767, 32767, 0, 120);
      display.fillRect(4, 26, bar, 8, SSD1306_WHITE);
      display.setCursor(0, 40);
      display.println(connected ? "BT: conectado" : "BT: esperando...");
      display.setCursor(0, 52);
      display.print("Boton: ");
      display.print(lastButtonPressed >= 0 ? BUTTON_NAMES[lastButtonPressed] : "-");
      display.display();
    }
  }
  delay(10);
}

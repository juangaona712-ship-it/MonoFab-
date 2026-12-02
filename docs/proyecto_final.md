# 8. Proyecto Final - Volante Gamer con ESP32

!!! abstract "Objetivo de esta fase"
    Este apartado reúne todo el proyecto del **Volante Gamer con ESP32**: el diseño de la PCB en Altium Designer, su manufactura en JLCPCB, el ensamblaje y la soldadura de los componentes, el firmware en Arduino y las pruebas de funcionamiento por Bluetooth. Cada fase se documenta a detalle en su propio apartado de este sitio; aquí se presenta el proyecto completo, de principio a fin.

---

## 8.1 Descripción general

El proyecto es un volante gamer inalámbrico que funciona como control Bluetooth (BLE gamepad) con el nombre **"Volante Juan"**. El giro se lee con un potenciómetro, los 6 botones funcionan como botones de un control de Xbox (A, B, X, Y y dos laterales), una pantalla OLED muestra el giro, el estado del Bluetooth y el último botón presionado, y dos LEDs indican si el volante está conectado o esperando conexión.

Proyecto de Juan Manuel Gaona Serrano, documentado en el sitio del equipo **KiCad Squad** para la materia de **Producción Electrónica** (IBERO Puebla).

### Contexto y motivación

Nos gusta jugar videojuegos y queríamos un volante para jugar con más inmersión, pero los volantes convencionales son muy caros: un volante comercial como el Logitech G29 Driving Force ronda los $4,500–$6,500 MXN en tiendas mexicanas (precio de lista de hasta $7,999 MXN; precios consultados en diciembre de 2026, varían según la tienda y las ofertas). En lugar de comprar uno, decidimos construir el nuestro con lo que estábamos aprendiendo en Producción Electrónica: diseñar nuestra propia PCB en Altium Designer, mandarla a manufacturar a JLCPCB, soldar los componentes nosotros mismos y programar el firmware en el ESP32. Así el volante no solo sirve para jugar: es el proyecto que junta todo lo visto en la materia —diseño del esquemático, ruteo de la placa, manufactura, soldadura y programación— en un solo dispositivo que funciona de verdad, conectado por Bluetooth y sin cables a la PC o al celular.

### Flujo completo del proyecto

| Fase | Apartado de este sitio |
| :--- | :--- |
| 1. Diseño del esquemático (KiCad) | [1. Diseño del Esquemático](esquematico.md) |
| 2. Editor de placas / layout (KiCad) | [2. Editor de Placas](editor-placas.md) |
| 3. Mods CE y ajustes CAM | [3. Mods CE y Ajustes](mods-ce.md) |
| 4. Fresado en MonoFab SRM-20 | [4. MonoFab](monoFab.md) |
| 5. Simulación en Multisim | [5. Multisim](multisim.md) |
| 6. Diseño de PCB en Altium Designer | [6. Altium](altium.md) |
| 7. Soldadura, técnicas y resultados | [7. Soldaduras](soldadura.md) |
| **8. Proyecto final: volante completo** | **Este apartado** |

---

## 8.2 Arquitectura y componentes

### Arquitectura del sistema

* **Microcontrolador:** ESP32 como unidad central de procesamiento.
* **Control de dirección:** 1 potenciómetro de 10 kΩ para lectura analógica del ángulo.
* **Controles de acción (6 pulsadores / push buttons):**
    * 4 botones frontales configurados como botones de Xbox (A, B, X, Y).
    * 2 pulsadores laterales (izquierdo y derecho).
* **Telemetría e indicadores:**
    * 1 pantalla OLED SSD1306 de 0.96" vía bus I2C.
    * 2 LEDs indicadores de 5 mm (uno rojo y uno verde) con sus resistencias limitadoras en serie (220 Ω / 330 Ω).
* **Alimentación y protección:**
    * Entrada mediante bornera de tornillo de 2 pines (5 V – 9 V).
    * Diodo de protección 1N4007 en la línea de entrada positiva (VIN).

### Lista de materiales

| Componente | Descripción | Cant. | Notas |
| :--- | :--- | :---: | :--- |
| ESP32 DEV KIT V1 | Módulo ESP32 clásico de 30 pines (WROOM-32), con Bluetooth | 1 | Placa principal del proyecto |
| Potenciómetro 10 kΩ (B10K) | Lectura analógica del ángulo de giro | 1 | Ver nota al final de 8.4 |
| Pulsadores táctiles 12×12 mm | 4 pines, con capuchón de color | 6 | Footprint compatible con Omron B3F; los instalados son Rantec, comprados en Mercado Libre (paquete de 10 pzas, $54 MXN IVA incluido) |
| Pantalla OLED SSD1306 0.96" | I2C, 128×64 | 1 | SDA GPIO 21, SCL GPIO 22 |
| LED rojo 5 mm | Indicador de espera de conexión | 1 | Con resistencia en serie de 220 Ω / 330 Ω |
| LED verde 5 mm | Indicador de Bluetooth conectado | 1 | Con resistencia en serie de 220 Ω / 330 Ω |
| Diodo 1N4007 | Protección contra polaridad inversa | 1 | En la línea VIN |
| Bornera de tornillo 2 pines | Entrada de alimentación 5 V – 9 V | 1 | |
| PCB 2 capas | Diseñada en Altium Designer, manufacturada en JLCPCB | 1 | Ver 8.3 |

!!! note "Dónde se compró cada cosa"
    Los componentes se compraron en **Mercado Libre** y la placa se mandó a manufacturar a **JLCPCB** con los archivos Gerber generados en Altium Designer (ver 8.3).

---

## 8.3 Diseño de la PCB en Altium Designer

El diseño completo se documenta en el apartado [6. Altium](altium.md). Resumen del flujo aplicado al volante:

1. **Esquemático:** componentes con sus footprints y modelos 3D, cableado con etiquetas de red (Net Labels) `D21`, `D22` y `D34`, y validación con `Project > Validate PCB Project`.
2. **Transición a PCB:** sincronización con `Design > Update PCB Document` y ejecución del ECO (`Validate Changes` → `Execute Changes`).
3. **Enrutado:** PCB de **dos capas** (Top / Bottom), pistas de señal de **0.4 mm**, cambios de dirección a **45°** y auto-ruteo en los tramos complejos.
4. **Contorno y plano de masa:** agujeros de montaje de **3.2 mm** para tornillería M3 (no metalizados), plano de tierra con **Polygon Pour** en la red `GND` (con `Remove Dead Copper`) y serigrafía con la leyenda **"JuanMa"** en Top Overlay.
5. **Verificación:** DRC con **0 errores** y revisión del modelo 3D antes de mandar a fabricar.
6. **Manufactura (JLCPCB):** exportación de archivos **Gerber** (`.GTL`, `.GBL`, `.GTS`, `.GBS`, `.GTO`, `.GBO`, `.GM`) y **NC Drill** (milímetros, formato 4:4), empaquetados en un solo `.ZIP` desde la carpeta `Project Outputs for...` y cargados en la plataforma de JLCPCB.

---

## 8.4 Mapeo de pines y redes (esquemático en Altium Designer)

| Pin ESP32 | GPIO interno | Componente / Periférico | Pin en componente | Net Label (Altium) | Observaciones de conexión |
| :--- | :--- | :--- | :--- | :--- | :--- |
| VIN | VIN | Bornera de tornillo (2 pines) | Cátodo del diodo 1N4007 | PWR_VIN | El ánodo del 1N4007 va al V+ de la bornera (5 V – 9 V). |
| GND | GND | Bornera, OLED, botones, potenciómetro, LEDs | Tierra común | GND | Plano de masa (Ground Plane) para todo el circuito. |
| 3V3 | 3.3 V | Pantalla OLED y potenciómetro | VCC de OLED / pin fijo superior del pot. | +3V3 | Alimentación lógica regulada a 3.3 V. |
| D21 | GPIO 21 | Pantalla OLED SSD1306 (0.96") | Pin SDA | OLED_SDA | Bus de datos I2C. |
| D22 | GPIO 22 | Pantalla OLED SSD1306 (0.96") | Pin SCL | OLED_SCL | Bus de reloj I2C. |
| D34 | GPIO 34 | Potenciómetro de 10 kΩ | Pin central (wiper) | POT_ANGLE | Entrada analógica (ADC1_CH6, solo entrada). |
| D25 | GPIO 25 | LED rojo 5 mm | Ánodo (vía resistencia 220 Ω / 330 Ω) | LED_RED | Salida digital; cátodo del LED a GND. |
| D26 | GPIO 26 | LED verde 5 mm | Ánodo (vía resistencia 220 Ω / 330 Ω) | LED_GREEN | Salida digital; cátodo del LED a GND. |
| D13 | GPIO 13 | Pulsador lateral izquierdo | Terminal diagonal del push button | BTN_LAT_IZQ | Entrada digital con pull-up; terminal opuesta a GND. |
| D14 | GPIO 14 | Pulsador lateral derecho | Terminal diagonal del push button | BTN_LAT_DER | Entrada digital con pull-up; terminal opuesta a GND. |
| RX2 | GPIO 16 | Botón A (Xbox) | Terminal diagonal del push button | BTN_A | Entrada digital con pull-up; terminal opuesta a GND. |
| TX2 | GPIO 17 | Botón B (Xbox) | Terminal diagonal del push button | BTN_B | Entrada digital con pull-up; terminal opuesta a GND. |
| D27 | GPIO 27 | Botón X (Xbox) | Terminal diagonal del push button | BTN_X | Entrada digital con pull-up; terminal opuesta a GND. |
| D32 | GPIO 32 | Botón Y (Xbox) | Terminal diagonal del push button | BTN_Y | Entrada digital con pull-up; terminal opuesta a GND. |

!!! note "Potenciómetro"
    La documentación detallada del potenciómetro (calibración y pruebas de giro) se agregará en una actualización posterior de este apartado.

---

## 8.5 Ensamblaje y soldadura

El ensamblaje completo —soldadura de los 6 botones, headers del ESP32, headers de la OLED, diodo 1N4007, LEDs y resistencias, limpieza con alcohol isopropílico y verificación de continuidad con multímetro— se documenta en el apartado [7. Soldaduras - Técnicas y Resultados](soldadura.md).

---

## 8.6 Firmware

El código se escribió y se cargó con **Arduino IDE**, placa **ESP32 DEV KIT V1** (DOIT ESP32 DEVKIT V1), y usa estas librerías (instalar desde el Library Manager):

* **ESP32-BLE-Gamepad** y **NimBLE-Arduino** — volante como control Bluetooth.
* **Adafruit SSD1306** y **Adafruit GFX Library** — pantalla OLED.

### Cómo funciona

* **Giro:** lectura analógica de 12 bits (0–4095) del potenciómetro en GPIO 34, con suavizado; el valor se mapea a −32767…32767 y se envía como *steering* del gamepad, con una zona muerta de 400 alrededor del centro.
* **Botones:** SW1–SW6 se leen como entradas con `INPUT_PULLUP` (LOW = presionado), con debounce de 20 ms, y se envían como botones 1–6 del gamepad.
* **LEDs de estado:** verde encendido = Bluetooth conectado ("Volante Juan" emparejado); rojo encendido = esperando conexión.
* **OLED:** conectada por I2C (SDA 21, SCL 22, dirección 0x3C). Muestra el giro con una barra, el estado del Bluetooth y el último botón presionado. La pantalla se veía al revés con el código anterior y se corrigió con `display.setRotation(2)` (giro de 180°).

!!! tip "Calibración del giro"
    `POT_MIN` y `POT_MAX` se quedaron en 0 y 4095 porque el giro ya cubre casi todo el rango: a tope a la izquierda el volante marca −32767 y a tope a la derecha 32670, así que no hizo falta ajustar la calibración.

### Código completo

El archivo es [`Volante_BLE_con_botones.ino`](recursos/archivos/Volante_BLE_con_botones.ino) (también incluido en este paquete, en `docs/recursos/archivos/`):

```cpp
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
```

---

## 8.7 Pruebas y resultados

| Prueba | Resultado | Evidencia |
| :--- | :--- | :--- |
| Compilación en Arduino IDE | Sin errores: 656,228 bytes (50%) de programa y 38,524 bytes (11%) de memoria dinámica | — |
| Emparejamiento Bluetooth | "Volante Juan" aparece en el celular y se vincula | Figura 8.6 |
| LED de estado | Verde = conectado; rojo = esperando conexión | Figuras 8.1 y 8.2 |
| OLED | Muestra el giro, el estado del BT y el último botón; texto derecho (corregido con `setRotation(2)`) | Figuras 8.1–8.5 |
| Botones | La OLED muestra el nombre del último botón presionado (LAT IZQ, LAT DER, A, B, X, Y) | Figuras 8.3, 8.4 y 8.5 |
| Giro | La OLED muestra el valor de giro (en las fotos, −32767 a tope a la izquierda) | Figuras 8.1 y 8.2 |

![Placa encendida y conectada por Bluetooth](img/imagenes_proyecto_final/Imagen1.jpg)
*Figura 8.1: Placa encendida y conectada por Bluetooth: LED verde encendido y OLED con "BT: conectado".*

![LED rojo, sin conexión Bluetooth](img/imagenes_proyecto_final/Imagen2.jpg)
*Figura 8.2: Sin conexión, el LED rojo está encendido y la OLED muestra "BT: esperando...".*

![La OLED muestra el último botón presionado: A](img/imagenes_proyecto_final/Imagen3.jpg)
*Figura 8.3: La OLED muestra el nombre del último botón presionado (en la foto: A).*

![La OLED muestra el último botón presionado: B](img/imagenes_proyecto_final/Imagen4.jpg)
*Figura 8.4: La OLED muestra el nombre del último botón presionado (en la foto: B).*

![La OLED muestra el último botón presionado: Y](img/imagenes_proyecto_final/Imagen5.jpg)
*Figura 8.5: La OLED muestra el nombre del último botón presionado (en la foto: Y).*

![Volante Juan vinculado en el Bluetooth del celular](img/imagenes_proyecto_final/Imagen6.jpg)
*Figura 8.6: "Volante Juan" vinculado en el Bluetooth del celular.*

!!! warning "Pruebas pendientes"
    * **Prueba en `joy.cpl` (Windows):** confirmar que cada botón SW1–SW6 enciende su número de botón (1–6) en el gamepad. El orden SW → botón se tomó del orden en que aparecen los botones en el archivo de conexiones (`Conexiones_volante.xlsm`); la prueba en `joy.cpl` es la que confirma el número de cada botón.
    * **Documentación del potenciómetro:** calibración y pruebas de giro (se agregará después, ver nota en 8.4).

---

## 8.8 Conclusiones y trabajo futuro

El volante funciona de extremo a extremo: el diseño en Altium Designer pasó el DRC con 0 errores, la placa se manufacturó en JLCPCB, los componentes se soldaron y verificaron con multímetro, el firmware compiló sin errores y las pruebas muestran el volante conectado por Bluetooth, con la OLED, los botones y los LEDs funcionando como se diseñaron.

**Trabajo futuro:**

* Prueba en `joy.cpl` y en un juego, para validar el volante como control.
* Documentar el potenciómetro: calibración y pruebas de giro.
* Fijar el potenciómetro al aro del volante (por ahora está suelto, conectado con cables).

---

## 8.9 Referencias dentro del sitio

* [1. Diseño del Esquemático](esquematico.md)
* [2. Editor de Placas](editor-placas.md)
* [3. Mods CE y Ajustes](mods-ce.md)
* [4. MonoFab](monoFab.md)
* [5. Multisim](multisim.md)
* [6. Altium](altium.md)
* [7. Soldaduras - Técnicas y Resultados](soldadura.md)

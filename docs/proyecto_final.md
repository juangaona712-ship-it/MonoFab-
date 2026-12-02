# 8. Proyecto Final - Volante Gamer con ESP32

!!! abstract "Tutorial paso a paso"
    Este apartado es un tutorial completo para construir el **Volante Gamer con ESP32** desde cero: desde el esquemático en Altium Designer hasta la última prueba por Bluetooth. Cada paso explica qué hacer, con qué herramienta y qué resultado debes ver, con las fotos de cada fase. Al final tendrás un volante inalámbrico que funciona como control Bluetooth (BLE gamepad) con el nombre **"Volante Juan"**.

---

## 8.1 Qué vas a construir

Un volante gamer inalámbrico para jugar en PC o celular, sin cables:

* **Giro:** un potenciómetro de 10 kΩ lee el ángulo del volante y lo manda como el eje de dirección del control.
* **Botones:** 6 pulsadores que funcionan como botones de un control de Xbox: A, B, X, Y y dos laterales (izquierdo y derecho).
* **Pantalla OLED:** muestra el giro con una barra, el estado del Bluetooth y el nombre del último botón presionado.
* **LEDs:** verde encendido = Bluetooth conectado; rojo encendido = esperando conexión.

Proyecto de Juan Manuel Gaona Serrano, documentado en el sitio del equipo **KiCad Squad** para la materia de **Producción Electrónica** (IBERO Puebla).

![Croquis del volante, frente y reverso](img/imagenes_gemini/Croquis_volante.jpg)
*Figura 8.1: Croquis del volante, frente y reverso: el plano de cómo se quería el volante antes de diseñarlo en Altium.*

![Prototipo en protoboard](img/imagenes_gemini/Protoboard_prototipo.jpg)
*Figura 8.2: Prototipo en protoboard con los 6 botones y el módulo de energía, antes de pasar a la PCB.*

### Por qué construirlo en vez de comprarlo

Nos gusta jugar videojuegos y queríamos un volante para jugar con más inmersión, pero los volantes convencionales son muy caros: un volante comercial como el Logitech G29 Driving Force o el G920 ronda los $4,500–$6,500 MXN en tiendas mexicanas (precio de lista de hasta $7,999 MXN; en Amazon, el G920 estaba en $4,483 con 44% de descuento en diciembre de 2026). En lugar de comprar uno, lo construimos con lo que aprendimos en Producción Electrónica: diseñar la PCB en Altium, mandarla a fabricar, soldar los componentes y programar el firmware en el ESP32.

![El Logitech G920 en Amazon](img/imagenes_proyecto_final/Logitech_G920_Amazon.png)
*Figura 8.3: El Logitech G920 Driving Force en Amazon: $4,483 MXN (44% de descuento sobre su precio de lista de $7,999), con pedales y Force Feedback. Por eso lo construimos en vez de comprarlo.*

!!! note "Antes de empezar: lo que fue práctica y lo que fue el volante"
    En la materia primero practicamos con **KiCad** y fresamos una plaquita chiquita en la **MonoFab SRM-20** para aprender el proceso. El volante en sí **no se fresó en la MonoFab** y tampoco se usaron **Mods CE** ni **Multisim** para hacerlo: su esquemático y su PCB se hicieron **todo en Altium Designer** y la placa se mandó a fabricar a **JLCPCB**. Este tutorial sigue el camino real del volante.

### El recorrido en 7 pasos

| Paso | Qué vas a hacer | Herramienta |
| :--- | :--- | :--- |
| 1 | Dibujar el esquemático del volante | Altium Designer |
| 2 | Diseñar la PCB del volante | Altium Designer |
| 3 | Mandar a fabricar la PCB | JLCPCB |
| 4 | Conocer el mapeo de pines | Esquemático + tabla |
| 5 | Soldar todos los componentes | Cautín, soldadura, multímetro |
| 6 | Programar el firmware | Arduino IDE + ESP32 |
| 7 | Probar el volante por Bluetooth | Celular / PC (joy.cpl) |

---

## 8.2 Materiales

| Componente | Descripción | Cant. | Notas |
| :--- | :--- | :---: | :--- |
| ESP32 DEV KIT V1 | Módulo ESP32 clásico de 30 pines (WROOM-32), con Bluetooth | 1 | Placa principal del proyecto |
| Potenciómetro 10 kΩ (B10K) | Lectura analógica del ángulo de giro | 1 | El wiper va al GPIO 34 |
| Pulsadores táctiles 12×12 mm | 4 pines, con capuchón de color | 6 | Footprint compatible con Omron B3F; los instalados son Rantec, comprados en Mercado Libre (paquete de 10 pzas, $54 MXN IVA incluido) |
| Pantalla OLED SSD1306 0.96" | I2C, 128×64 | 1 | SDA GPIO 21, SCL GPIO 22 |
| LED rojo 5 mm | Indicador de espera de conexión | 1 | Con resistencia en serie de 330 Ω (R2, según el esquemático) |
| LED verde 5 mm | Indicador de Bluetooth conectado | 1 | Con resistencia en serie de 330 Ω (R1, según el esquemático) |
| Diodo 1N4007 | Protección contra polaridad inversa | 1 | En la línea VIN |
| Bornera de tornillo 2 pines | Entrada de alimentación 5 V – 9 V | 1 | |
| PCB 2 capas | Diseñada en Altium Designer, manufacturada en JLCPCB | 1 | Ver el Paso 2 |

![Componentes físicos del volante](img/imagenes_gemini/Componentes_fisicos.jpg)
*Figura 8.4: Componentes del volante: pantalla OLED, LED, resistencia y botón.*

![La OLED y el potenciómetro](img/imagenes_gemini/OLED_y_potenciometro.jpg)
*Figura 8.5: La pantalla OLED y el potenciómetro, los dos componentes que faltaban.*

!!! note "Dónde se compró cada cosa"
    Los componentes se compraron en **Mercado Libre** y la placa final se mandó a manufacturar a **JLCPCB** con los archivos Gerber generados en Altium Designer (ver el Paso 3).

---

## Paso 1 — Dibuja el esquemático en Altium Designer

El esquemático es el mapa lógico del circuito: aquí defines qué se conecta con qué, sin preocuparte todavía por dónde va cada cosa físicamente. Todo el esquemático del volante se hizo en **Altium Designer** (nada de KiCad: eso fue la práctica de la materia, no el volante).

**1. Instala Altium y crea el proyecto.** Descarga el instalador desde el portal de Altium, instala los paquetes básicos y verifica que tu licencia institucional esté activa en *License Management*. Crea el proyecto con `File > New > Project`.

**2. Busca los componentes reales.** En el panel **Components** / **Manufacturer Part Search** importa: el módulo **ESP32**, los pulsadores tipo Omron para los mandos, el diodo **1N4007**, los headers para la OLED y las resistencias limitadoras. Al elegir cada componente, verifica que tenga su **footprint** y su modelo 3D: así la transición al 3D sale limpia.

![Búsqueda de componentes en Altium](img/imagenes_gemini/Altium_busqueda_componentes.png)
*Figura 8.6: Búsqueda de componentes en Altium (Manufacturer Part Search): así se eligieron los conectores y la pantalla OLED.*

![OLED Adafruit 938 en Altium](img/imagenes_gemini/Altium_OLED_Adafruit_938.png)
*Figura 8.7: La pantalla OLED Adafruit 938 seleccionada en Altium.*

**3. Coloca los bloques del circuito.** Arrastra los símbolos al lienzo (`.SchDoc`):

* **J1 y J2:** los dos headers de 15 pines del módulo ESP32 (pines izq. y der.).
* **J4:** header de 4 pines de la pantalla OLED: GND, 3.3V, D22 (SCL) y D21 (SDA).
* **J5:** potenciómetro de 10 kΩ: 3.3V, D34 (wiper) y GND.
* **SW1–SW6:** los 6 pulsadores, cada uno con un lado a su pin del ESP32 y el otro a GND.
* **DS1 (verde) y DS2 (rojo):** los LEDs de estado, cada uno con su resistencia en serie de 330 Ω (R1 y R2) a GND.
* **D1 y J3:** el diodo 1N4007 con la bornera de tornillo de alimentación (5 V – 9 V).

![Botón B3F-4000 en Altium](img/imagenes_gemini/Altium_B3F-4000.png)
*Figura 8.8: El pulsador Omron B3F-4000 (12×12 mm) en Altium, el footprint que se usó para los 6 botones.*

![Esquemático del volante en Altium Designer](img/imagenes_proyecto_final/Esquematico_Altium.png)
*Figura 8.9: Esquemático completo del volante en Altium: headers J1/J2 del ESP32, OLED (J4), potenciómetro (J5), los 6 botones SW1–SW6, LEDs DS1/DS2 con R1/R2 de 330 Ω y el diodo 1N4007 con la bornera J3.*

**4. Cablea con net labels.** Pon los puertos **GND** y **VCC (3.3V)** y usa **Net Label** (`Ctrl + W`) para las señales, con estos nombres:

| Net label | Qué es |
| :--- | :--- |
| D13 | SW1, lateral izquierdo |
| D14 | SW2, lateral derecho |
| D27 | SW3, botón X |
| RX2 | SW4, botón A (GPIO 16) |
| TX2 | SW5, botón B (GPIO 17) |
| D32 | SW6, botón Y |
| D21 | OLED SDA |
| D22 | OLED SCL |
| D34 | Potenciómetro (wiper) |

Así evitas saturar el plano de líneas. En los pines que no se usan, pon la marca **Generic No ERC** (la "X" roja) para que no salgan falsas alarmas.

![Esquemático con Net Labels y No ERC](img/imagenes_gemini/Esquematico_Net_Labels.png)
*Figura 8.10: El esquemático con las tiras del ESP32, los Net Labels y las marcas No ERC en los pines sin usar.*

![Conector J4 de la OLED](img/imagenes_gemini/Altium_J4_OLED.png)
*Figura 8.11: Conector J4 de la OLED en Altium: GND, 3.3V, D22 (SCL) y D21 (SDA).*

![Conector J5 del potenciómetro](img/imagenes_gemini/Altium_J5_potenciometro.png)
*Figura 8.12: Conector J5 del potenciómetro en Altium: 3.3V, D34 (wiper) y GND.*

**5. Valida el esquemático.** Ve a `Project > Validate PCB Project...`: si el panel *Messages* no arroja errores, el circuito está listo para pasar a la placa.

!!! tip "Descarga aquí el proyecto"
    El proyecto completo de Altium de este volante está para descargar: [Proyecto_Altium_Volante_Gamer.zip](recursos/archivos/Proyecto_Altium_Volante_Gamer.zip). Trae el esquemático, la PCB, los archivos Gerber, el BOM y el reporte del DRC. Ábrelo en Altium Designer y sigue los pasos con los archivos reales.

**Resultado de este paso:** el esquemático validado del volante, con todas sus redes nombradas, listo para convertirse en placa física.

---

## Paso 2 — Diseña la PCB del volante en Altium Designer

Ahora traduces el circuito lógico a su forma física: dónde va cada componente y por dónde pasan las pistas de cobre. También todo en **Altium Designer**.

**1. Transfiere el diseño a la PCB.** Ve a `Design > Update PCB Document...` y en la ventana de *Engineering Change Order* pulsa **Validate Changes** y luego **Execute Changes**. Los footprints aparecen fuera del área de trabajo unidos por el ratsnest (líneas amarillas).

**2. Enruta a 0.4 mm, en dos capas.** Con la herramienta de enrutado interactivo (`Ctrl + W`) ajusta el ancho de pista a **0.4 mm** para las señales. La placa tiene dos capas: **Top Layer** (rojo) y **Bottom Layer** (azul); cambia de capa con vías para evitar cruces. Cambios de dirección siempre a **45°**, nunca a 90°. Para tramos complejos puedes usar `Route > Auto Route > All...`.

![Layout de la PCB del volante en Altium](img/imagenes_proyecto_final/Layout_Altium.png)
*Figura 8.13: Layout de la placa en Altium (vista Top Layer): los 6 botones SW1–SW6, los LEDs DS1/DS2 con sus resistencias, el header J4 de la OLED y la serigrafía "JuanMa".*

**3. Define el contorno, los agujeros y el plano de tierra.** En la capa **Mechanical 1** traza el contorno octagonal de la placa. En cada esquina coloca un pad con agujero de **3.2 mm** para tornillería M3, con la casilla **Plated** desactivada (agujero no metalizado). Con **Polygon Pour** rellena las áreas libres con el plano de **GND** (activa *Remove Dead Copper* y ejecuta *Repour*). En **Top Overlay** agrega la leyenda **"JuanMa"** en la serigrafía.

![Contorno y capas de la PCB](img/imagenes_gemini/PCB_contorno_capas.png)
*Figura 8.14: El contorno de la placa en Altium y en qué capa va cada cosa.*

![Agujeros para tornillos](img/imagenes_gemini/PCB_agujeros_tornillos.png)
*Figura 8.15: Los agujeros para tornillos en la PCB y en qué capa se ponen.*

![Vista 3D de la PCB del volante](img/imagenes_proyecto_final/Vista3D_Altium.png)
*Figura 8.16: Modelo 3D de la placa: los botones SW1–SW6 ya colocados, los LEDs DS1 (verde) y DS2 (rojo) y el header J4 de la OLED. El verde es el color de la máscara de soldadura; el layout se ve rojo porque es la vista de la capa Top.*

**4. Verifica con el DRC y el visor 3D.** En `Tools > Design Rule Check...` pulsa **Run Design Rule Check**: el resultado debe ser **0 errores**. Pulsa la tecla **3** para ver el modelo 3D y comprobar la alineación de componentes y la serigrafía (tecla **2** para volver a 2D).

![DRC con 0 errores](img/imagenes_altium/Imagen26.png)
*Figura 8.17: Panel Messages confirmando la verificación DRC sin errores.*

![La PCB en Altium sin errores](img/imagenes_gemini/PCB_sin_errores.png)
*Figura 8.18: La PCB en Altium sin errores, lista para exportar los Gerber.*

**5. Exporta los Gerber y el NC Drill.** Ve a `File > Fabrication Outputs > Gerber Files` e incluye: cobre Top (`.GTL`) y Bottom (`.GBL`), solder mask Top (`.GTS`) y Bottom (`.GBS`), silkscreen Top (`.GTO`) y Bottom (`.GBO`) y el perfil de la placa (`.GM`). Luego en `File > Fabrication Outputs > NC Drill Files` pon las unidades en **milímetros** y el formato **4:4**. Comprime todo lo de la carpeta `Project Outputs for...` en un solo `.ZIP`.

![Carpeta de salidas de fabricación](img/imagenes_altium/Imagen32.png)
*Figura 8.19: Archivos Gerber y NC Drill generados, listos para empaquetar.*

**Resultado de este paso:** un `.ZIP` con los Gerber y el NC Drill, listo para el fabricante.

---

## Paso 3 — Manda a fabricar la PCB a JLCPCB

**1. Sube el paquete a JLCPCB.** Entra a la plataforma de JLCPCB, crea una orden de PCB y carga el `.ZIP` con los Gerber y el NC Drill del Paso 2.

![Pedido en JLCPCB](img/imagenes_gemini/JLCPCB_pedido.png)
*Figura 8.20: La página de pedido de JLCPCB con el ZIP de Gerber cargado.*

**2. Revisa los parámetros antes de pedir.** La placa es de **2 capas**, con pistas de señal de 0.4 mm y agujeros de montaje de 3.2 mm para tornillería M3. Confirma que el visor de Gerber de la plataforma muestre el contorno octagonal, los footprints de los botones SW1–SW6, los headers del ESP32 y de la OLED, y la serigrafía "JuanMa".

![Archivos Gerber en JLCPCB](img/imagenes_gemini/JLCPCB_Gerber.png)
*Figura 8.21: Los archivos Gerber que se suben a JLCPCB.*

![Opciones de material de la PCB](img/imagenes_gemini/JLCPCB_material.png)
*Figura 8.22: Opciones de material de la PCB en JLCPCB.*

!!! tip "No olvides usar las reglas de diseño que te da JLCPCB"
    Antes de mandar a fabricar, carga en Altium las reglas de diseño de JLCPCB, aquí las tienes para descargar: [JLCPCB.rul](recursos/archivos/JLCPCB.rul). Impórtalas en el editor de reglas (`Design > Rules`) y corre el DRC con ellas: así te avisa si alguna pista, separación o vía no cumple lo que el fabricante puede hacer.

**3. Espera la placa y revísala al llegar.** Cuando llegue, revisa que no haya pistas cortadas, que los agujeros estén en su lugar y que la serigrafía se lea bien. Si algo no coincide con el diseño, no sueldes todavía: compara con el modelo 3D de Altium.

![Marcas NC de las perforaciones](img/imagenes_gemini/JLCPCB_marcas_NC.png)
*Figura 8.23: Las marcas NC de las perforaciones en el visor de Gerber de JLCPCB.*

**Resultado de este paso:** la PCB verde del volante, lista para soldar.

---

## Paso 4 — Conoce el mapeo de pines

Antes de soldar o programar, esta es la tabla que manda: cada componente, a qué pin del ESP32 va y con qué nombre de red quedó en Altium. Guárdala a la mano, porque el código del Paso 6 usa exactamente estos números.

![ESP32 DevKit de 30 pines](img/imagenes_gemini/ESP32_DevKit_30p.jpg)
*Figura 8.24: El ESP32 DevKit de 30 pines que lleva el volante.*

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
| D13 | GPIO 13 | SW1, pulsador lateral izquierdo | Terminal diagonal del push button | BTN_LAT_IZQ | Entrada digital con pull-up; terminal opuesta a GND. |
| D14 | GPIO 14 | SW2, pulsador lateral derecho | Terminal diagonal del push button | BTN_LAT_DER | Entrada digital con pull-up; terminal opuesta a GND. |
| RX2 | GPIO 16 | SW4, botón A (Xbox) | Terminal diagonal del push button | BTN_A | Entrada digital con pull-up; terminal opuesta a GND. |
| TX2 | GPIO 17 | SW5, botón B (Xbox) | Terminal diagonal del push button | BTN_B | Entrada digital con pull-up; terminal opuesta a GND. |
| D27 | GPIO 27 | SW3, botón X (Xbox) | Terminal diagonal del push button | BTN_X | Entrada digital con pull-up; terminal opuesta a GND. |
| D32 | GPIO 32 | SW6, botón Y (Xbox) | Terminal diagonal del push button | BTN_Y | Entrada digital con pull-up; terminal opuesta a GND. |

![Pinout del ESP32 de 30 pines](img/imagenes_gemini/Pinout_ESP32_30p.jpg)
*Figura 8.25: Diagrama pinout del ESP32 DOIT de 30 pines.*

!!! warning "Ojo con el orden de los botones"
    El orden SW1–SW6 es el del esquemático de Altium (Paso 1): SW3 es el botón X (GPIO 27), SW4 es el botón A (GPIO 16) y SW5 es el botón B (GPIO 17). En el código, `BUTTON_PINS` está ordenado por función (lat. izq., lat. der., A, B, X, Y), no por número de SW, así que cada botón dispara su función correcta en el gamepad. Si al probar un botón enciende otro número en el gamepad, solo hay que cambiar los números en `BUTTON_PINS` en el código. Ningún botón usa el 21, el 22 (OLED) ni el 34 (potenciómetro).

---

## Paso 5 — Suelda todos los componentes

Limpia, suelda en orden, limpia otra vez y verifica. La técnica es soldadura THT (through-hole): calienta a la vez el pad y el pin, acerca la soldadura hasta que fluya y retira el cautín dejando una unión brillante en forma de cono.

**1. Limpia la placa.** Pasa alcohol isopropílico por los pads para quitar polvo y grasa.

**2. Suelda los headers del ESP32 (J1/J2).** Pin por pin, verificando que queden rectos: el módulo debe entrar y salir sin forzarlo.

**3. Suelda los 6 botones Omron (SW1–SW6).** Cada botón va en su footprint: SW1 rojo (lateral izquierdo), SW2 blanco (lateral derecho) y SW3–SW6 amarillos (A, B, X, Y). Antes de soldar, prueba uno en seco: debe entrar sin forzarlo (5 mm entre agujeros del mismo lado, 12.5 mm de un lado al otro).

![Botones Omron soldados en la placa](img/imagenes_soldadura/Imagen4.png)
*Figura 8.26: Los 6 botones ya soldados en sus footprints SW1–SW6.*

**4. Suelda el diodo 1N4007 respetando la banda.** El diodo protege contra polaridad inversa: la banda debe quedar en el sentido que marca la serigrafía y el esquemático. Un diodo al revés deja el circuito sin protección.

![Diodo 1N4007 soldado, con la banda visible](img/imagenes_soldadura/Imagen5.png)
*Figura 8.27: Diodo 1N4007 con la banda de orientación visible.*

**5. Suelda los headers de la OLED, los LEDs y las resistencias.** Los headers macho/hembra de la pantalla (GND, VCC, SCL, SDA), los dos LEDs con su resistencia en serie de 220 Ω / 330 Ω y los pines restantes siguiendo las redes D21, D22 y D34.

![Soldando la PCB del volante](img/imagenes_soldadura/Imagen2.png)
*Figura 8.28: Soldadura through-hole paso a paso sobre la placa del volante.*

**6. Si sale un puente, retrabaja con malla desoldadora.** Si dos pines vecinos quedan unidos por soldadura, apoya la malla sobre el puente, calienta con el cautín y la malla absorbe el exceso. No raspes la placa.

**7. Limpia los residuos de pasta con alcohol isopropílico al 99%.** Con un cepillo suave, quita el flux sobrante y deja secar la placa antes de conectarla. No empapes el potenciómetro ni los botones por dentro. No uses agua, alcohol del 70%, acetona ni thinner.

**8. Verifica que cada unión se vea bien.** Una unión bien hecha se ve brillante, tiene forma de cono, cubre el pad y el pin, y no tiene puentes con el pin vecino.

![Unión brillante y cónica en primer plano](img/imagenes_soldadura/Imagen9.png)
*Figura 8.29: Detalle de una unión bien hecha: brillante y cónica.*

**9. Mide continuidad con el multímetro antes de conectar el ESP32.** Con la placa sin energizar, verifica cada red: GND, VCC 3.3V (sin corto a GND), D21, D22, D34, el diodo (conduce en un solo sentido), los botones (suenan solo al presionar) y los headers de la OLED (sin puentes entre pines vecinos).

![Prueba de continuidad con el multímetro](img/imagenes_soldadura/Imagen11.png)
*Figura 8.30: Multímetro en modo continuidad midiendo en la placa del volante.*

!!! warning "Antes de conectar la alimentación"
    No conectes el ESP32 ni la fuente hasta que la prueba de continuidad VCC - GND no dé corto. Un corto en alimentación puede dañar el módulo.

**Resultado de este paso:** placa soldada, limpia y verificada con multímetro.

---

## Paso 6 — Programa el firmware en Arduino IDE

**1. Instala las librerías.** En Arduino IDE ve al Library Manager e instala **ESP32-BLE-Gamepad**, **NimBLE-Arduino**, **Adafruit SSD1306** y **Adafruit GFX Library**.

![Gestor de Librerías de Arduino](img/imagenes_gemini/Arduino_Gestor_Librerias_GFX.png)
*Figura 8.31: El Gestor de Librerías de Arduino IDE instalando Adafruit GFX Library.*

!!! tip "Si te sale el error de Adafruit_GFX.h"
    Si al compilar te aparece `fatal error: Adafruit_GFX.h: No such file or directory`, es que falta instalar la librería: vuelve a este paso e instala **Adafruit GFX Library** (y **Adafruit SSD1306**).

![Error Adafruit_GFX.h](img/imagenes_gemini/Arduino_error_Adafruit_GFX.png)
*Figura 8.32: El error que sale al compilar si falta la librería Adafruit GFX.*

**2. Selecciona la placa.** Elige la placa **ESP32 DEV KIT V1** (DOIT ESP32 DEVKIT V1) y el puerto al que conectaste el módulo.

![DOIT ESP32 DEVKIT V1 en Arduino IDE](img/imagenes_gemini/Arduino_DOIT_DevKit.png)
*Figura 8.33: La placa DOIT ESP32 DEVKIT V1 en la lista de Arduino IDE.*

**3. Copia el código.** El archivo es [`Volante_BLE_con_botones.ino`](recursos/archivos/Volante_BLE_con_botones.ino) (también incluido en este paquete, en `docs/recursos/archivos/`).

**4. Compila y sube.** Al compilar debe salir sin errores: en este proyecto el sketch usó 656,228 bytes (50%) de programa y 38,524 bytes (11%) de memoria dinámica.

![Arduino IDE con el código cargado](img/imagenes_proyecto_final/Arduino_IDE_carga.png)
*Figura 8.34: Arduino IDE 2.3.11 con la placa DOIT ESP32 DEVKIT V1 y el código del volante: la salida confirma que el .bin se escribió y se verificó en la flash ("Hash of data verified").*

### Cómo funciona el código

* **Giro:** lectura analógica de 12 bits (0–4095) del potenciómetro en GPIO 34, con suavizado; el valor se mapea a −32767…32767 y se envía como *steering* del gamepad, con una zona muerta de 400 alrededor del centro.
* **Botones:** SW1–SW6 se leen como entradas con `INPUT_PULLUP` (LOW = presionado), con debounce de 20 ms, y se envían como botones 1–6 del gamepad.
* **LEDs de estado:** verde encendido = Bluetooth conectado ("Volante Juan" emparejado); rojo encendido = esperando conexión.
* **OLED:** conectada por I2C (SDA 21, SCL 22, dirección 0x3C). Muestra el giro con una barra, el estado del Bluetooth y el último botón presionado. La pantalla se veía al revés con el código anterior y se corrigió con `display.setRotation(2)` (giro de 180°; si se ve al revés al contrario, cambia el 2 por 0).

!!! tip "Calibración del giro"
    `POT_MIN` y `POT_MAX` se quedaron en 0 y 4095 porque el giro ya cubre casi todo el rango: a tope a la izquierda el volante marca −32767 y a tope a la derecha 32670, así que no hizo falta ajustar la calibración.

### Código completo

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
//    SW3 = botón X (Xbox)    -> GPIO 27  (BTN_X)
//    SW4 = botón A (Xbox)    -> GPIO 16  (BTN_A, RX2)
//    SW5 = botón B (Xbox)    -> GPIO 17  (BTN_B, TX2)
//    SW6 = botón Y (Xbox)    -> GPIO 32  (BTN_Y)
//  (Del esquemático de Altium, Paso 1 del tutorial: SW3 es X en
//  GPIO 27, SW4 es A en GPIO 16 y SW5 es B en GPIO 17.)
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

// Botones -> botones 1..6 del gamepad, en orden de funcion:
//   lat. izq. 13 | lat. der. 14 | A 16 | B 17 | X 27 | Y 32
//   (por numero de SW seria: SW1 13, SW2 14, SW3 27, SW4 16, SW5 17, SW6 32)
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
        Serial.print(BUTTON_NAMES[i]);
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

## Paso 7 — Prueba el volante por Bluetooth

**1. Empareja el volante.** Enciende la placa y busca **"Volante Juan"** en el Bluetooth de tu celular o tu PC. Al vincularse, el LED verde se enciende y el rojo se apaga.

**2. Gira el volante y presiona los botones.** La OLED debe mostrar el giro con la barra, el estado del Bluetooth y el nombre del último botón presionado. Abre el Monitor Serial a 115200 para ver los valores `raw=`, `filtrado=` y `steering=` en vivo.

**3. Pruébalo como control en Windows.** Abre `joy.cpl` (Panel de control de dispositivos de juego) y verifica que el giro mueva el eje y que cada botón SW1–SW6 encienda su número de botón (1–6). Esa es la prueba que confirma que el orden de los botones quedó bien.

**4. Pruébalo en un juego real.** En el celular, abre un juego de carreras y maneja con el volante: el auto debe girar con el potenciómetro y los botones deben responder. La foto y el video al final de este paso muestran el volante en uso.

| Prueba | Resultado | Evidencia |
| :--- | :--- | :--- |
| Compilación en Arduino IDE | Sin errores: 656,228 bytes (50%) de programa y 38,524 bytes (11%) de memoria dinámica | — |
| Emparejamiento Bluetooth | "Volante Juan" aparece en el celular y se vincula | Figura 8.35 |
| LED de estado | Verde = conectado; rojo = esperando conexión | Figuras 8.35 y 8.36 |
| OLED | Muestra el giro, el estado del BT y el último botón; texto derecho (corregido con `setRotation(2)`) | Figuras 8.35–8.39 |
| Botones | La OLED muestra el nombre del último botón presionado (LAT IZQ, LAT DER, A, B, X, Y) | Figuras 8.37, 8.38 y 8.39 |
| Giro | La OLED muestra el valor de giro (en las fotos, −32767 a tope a la izquierda) | Figuras 8.35 y 8.36 |
| Juego en el celular | El auto gira con el volante y los botones responden | Figura 8.41 y video |

![Placa encendida y conectada por Bluetooth](img/imagenes_proyecto_final/Imagen1.jpg)
*Figura 8.35: Placa encendida y conectada por Bluetooth: LED verde encendido y OLED con "BT: conectado".*

![LED rojo, sin conexión Bluetooth](img/imagenes_proyecto_final/Imagen2.jpg)
*Figura 8.36: Sin conexión, el LED rojo está encendido y la OLED muestra "BT: esperando...".*

![La OLED muestra el último botón presionado: A](img/imagenes_proyecto_final/Imagen3.jpg)
*Figura 8.37: La OLED muestra el nombre del último botón presionado (en la foto: A).*

![La OLED muestra el último botón presionado: B](img/imagenes_proyecto_final/Imagen4.jpg)
*Figura 8.38: La OLED muestra el nombre del último botón presionado (en la foto: B).*

![La OLED muestra el último botón presionado: Y](img/imagenes_proyecto_final/Imagen5.jpg)
*Figura 8.39: La OLED muestra el nombre del último botón presionado (en la foto: Y).*

![Volante Juan vinculado en el Bluetooth del celular](img/imagenes_proyecto_final/Imagen6.jpg)
*Figura 8.40: "Volante Juan" vinculado en el Bluetooth del celular.*

![El volante en uso, jugando en el celular](img/imagenes_proyecto_final/Volante_jugando_celular.jpg)
*Figura 8.41: El volante en uso, jugando una carrera en el celular: el auto va a 212 km/h y el LED verde confirma que sigue conectado por Bluetooth.*

<video controls width="100%" src="../img/imagenes_proyecto_final/Volante_jugando.mp4"></video>
*Video: el volante en uso, jugando una carrera en el celular (50 s).*

!!! warning "Pruebas pendientes"
    * **Prueba en `joy.cpl` (Windows):** confirmar que cada botón SW1–SW6 enciende su número de botón (1–6) en el gamepad. El orden SW → botón es el del esquemático de Altium (Paso 1); la prueba en `joy.cpl` es la que confirma el número de cada botón.
    * **Documentación del potenciómetro:** calibración y pruebas de giro detalladas (se agregarán después).

---

## Descargas

Todo lo necesario para replicar el proyecto:

* **[Proyecto_Altium_Volante_Gamer.zip](recursos/archivos/Proyecto_Altium_Volante_Gamer.zip)** — el proyecto completo de Altium: esquemático (`Bolante esquematic final.SchDoc`), PCB (`Volante final pcb.PcbDoc`), archivos Gerber, BOM y reporte del DRC.
* **[JLCPCB.rul](recursos/archivos/JLCPCB.rul)** — las reglas de diseño de JLCPCB para Altium: clearance, ancho de pistas, vías y máscara de soldadura. Impórtalas antes de mandar a fabricar (ver el Paso 3).
* **[Volante_BLE_con_botones.ino](recursos/archivos/Volante_BLE_con_botones.ino)** — el firmware v3 para el ESP32 (ver el Paso 6).

---

## Conclusiones y trabajo futuro

El volante funciona de extremo a extremo: el esquemático se hizo y se validó en Altium Designer, el layout pasó el DRC con 0 errores, la placa se manufacturó en JLCPCB, los componentes se soldaron y verificaron con multímetro, el firmware compiló sin errores y las pruebas muestran el volante conectado por Bluetooth, con la OLED, los botones y los LEDs funcionando como se diseñaron, y el volante ya se probó jugando una carrera en el celular. Las prácticas de KiCad y MonoFab de la materia sirvieron para aprender el proceso; el volante en sí se construyó todo en Altium.

![El volante terminado, en uso](img/imagenes_proyecto_final/Volante_en_uso.jpg)
*Figura 8.42: El volante terminado, en uso: se agarra con las dos manos como un control, con el LED verde encendido, mientras el juego corre en el celular.*

**Trabajo futuro:**

* Prueba en `joy.cpl` (Windows), para confirmar el número de cada botón en el gamepad.
* Documentar el potenciómetro: calibración y pruebas de giro.
* Fijar el potenciómetro al aro del volante (por ahora está suelto, conectado con cables).
* Diseñar e imprimir en 3D la carcasa del volante (por ahora la placa está sin carcasa).

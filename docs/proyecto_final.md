# 8. Proyecto Final - Volante Gamer con ESP32

!!! abstract "Tutorial paso a paso"
    Este apartado es un tutorial completo para construir el **Volante Gamer con ESP32** desde cero: desde el primer trazo del esquemático en KiCad hasta la última prueba por Bluetooth. Cada paso explica qué hacer, con qué herramienta y qué resultado debes ver, con las fotos de cada fase. Al final tendrás un volante inalámbrico que funciona como control Bluetooth (BLE gamepad) con el nombre **"Volante Juan"**.

---

## 8.1 Qué vas a construir

Un volante gamer inalámbrico para jugar en PC o celular, sin cables:

* **Giro:** un potenciómetro de 10 kΩ lee el ángulo del volante y lo manda como el eje de dirección del control.
* **Botones:** 6 pulsadores que funcionan como botones de un control de Xbox: A, B, X, Y y dos laterales (izquierdo y derecho).
* **Pantalla OLED:** muestra el giro con una barra, el estado del Bluetooth y el nombre del último botón presionado.
* **LEDs:** verde encendido = Bluetooth conectado; rojo encendido = esperando conexión.

Proyecto de Juan Manuel Gaona Serrano, documentado en el sitio del equipo **KiCad Squad** para la materia de **Producción Electrónica** (IBERO Puebla).

### Por qué construirlo en vez de comprarlo

Nos gusta jugar videojuegos y queríamos un volante para jugar con más inmersión, pero los volantes convencionales son muy caros: un volante comercial como el Logitech G29 Driving Force ronda los $4,500–$6,500 MXN en tiendas mexicanas (precio de lista de hasta $7,999 MXN; precios consultados en diciembre de 2026, varían según la tienda y las ofertas). En lugar de comprar uno, lo construimos con lo que estábamos aprendiendo en Producción Electrónica: diseñar la PCB, manufacturarla, soldar los componentes y programar el firmware en el ESP32.

### El recorrido en 10 pasos

| Paso | Qué vas a hacer | Herramienta |
| :--- | :--- | :--- |
| 1 | Dibujar el esquemático y la lógica del circuito | KiCad |
| 2 | Pasar el circuito a su forma física (layout) | KiCad, editor de placas |
| 3 | Generar las trayectorias de fresado (CAM) | Mods CE |
| 4 | Fresar la placa de práctica | Roland MonoFab SRM-20 + VPanel |
| 5 | Simular circuitos antes de soldar | NI Multisim |
| 6 | Diseñar la PCB final del volante | Altium Designer |
| 7 | Mandar a fabricar la PCB | JLCPCB |
| 8 | Soldar todos los componentes | Cautín, soldadura, multímetro |
| 9 | Programar el firmware | Arduino IDE + ESP32 |
| 10 | Probar el volante por Bluetooth | Celular / PC (joy.cpl) |

---

## 8.2 Materiales

| Componente | Descripción | Cant. | Notas |
| :--- | :--- | :---: | :--- |
| ESP32 DEV KIT V1 | Módulo ESP32 clásico de 30 pines (WROOM-32), con Bluetooth | 1 | Placa principal del proyecto |
| Potenciómetro 10 kΩ (B10K) | Lectura analógica del ángulo de giro | 1 | El wiper va al GPIO 34 |
| Pulsadores táctiles 12×12 mm | 4 pines, con capuchón de color | 6 | Footprint compatible con Omron B3F; los instalados son Rantec, comprados en Mercado Libre (paquete de 10 pzas, $54 MXN IVA incluido) |
| Pantalla OLED SSD1306 0.96" | I2C, 128×64 | 1 | SDA GPIO 21, SCL GPIO 22 |
| LED rojo 5 mm | Indicador de espera de conexión | 1 | Con resistencia en serie de 220 Ω / 330 Ω |
| LED verde 5 mm | Indicador de Bluetooth conectado | 1 | Con resistencia en serie de 220 Ω / 330 Ω |
| Diodo 1N4007 | Protección contra polaridad inversa | 1 | En la línea VIN |
| Bornera de tornillo 2 pines | Entrada de alimentación 5 V – 9 V | 1 | |
| PCB 2 capas | Diseñada en Altium Designer, manufacturada en JLCPCB | 1 | Ver el Paso 6 |
| Placa fenólica de cobre | Para la placa de práctica fresada | 1 | Ver el Paso 4 |

!!! note "Dónde se compró cada cosa"
    Los componentes se compraron en **Mercado Libre** y la placa final se mandó a manufacturar a **JLCPCB** con los archivos Gerber generados en Altium Designer (ver el Paso 7).

---

## Paso 1 — Dibuja el esquemático en KiCad

El esquemático es el mapa lógico del circuito: aquí defines qué se conecta con qué, sin preocuparte todavía por dónde va cada cosa físicamente. Se trabaja en **KiCad**, una suite gratuita de diseño electrónico.

**1. Instala KiCad y prepara el proyecto.** Descarga KiCad desde su página oficial, instálalo y crea un proyecto nuevo (`Ctrl + N`) con la plantilla `default`. El archivo maestro `.kicad_pro` es el que enlaza el esquemático con la placa física.

**2. Instala la librería de manufactura FabLib.** Ve a `Herramientas > Administrador de complementos y contenido`, busca **"fab"** e instala **KiCad FabLib**. Así los footprints que uses coinciden con los componentes reales y con lo que la fresadora puede fabricar.

**3. Abre el Editor de Esquemas y coloca los componentes.** Con la herramienta de añadir símbolo (atajo `A`) busca cada componente y confirma que tenga su **footprint** asignado antes de aceptar; sin footprint no se puede rutear después. Los símbolos de alimentación (atajo `P`) ponen los nodos de voltaje y tierra (VCC, GND).

**4. Arma el circuito base.** La idea es un módulo de control con un pulsador que acciona un LED: coloca las tierras (`PWR_GND`), las resistencias limitadoras de corriente (gíralas con `R` para ponerlas en horizontal), el LED con el cátodo apuntando a tierra y el pulsador táctil. Alimenta desde arriba con `PWR_3V3`, como manda la convención: los voltajes positivos siempre fluyen de arriba hacia abajo.

![Circuito objetivo: módulo de control con pulsador y LED](img/fotos_esquematico/Imagen%2014.png)
*Figura 8.1: Topología objetivo del circuito de control lógico: pulsador, resistencia y LED.*

**5. Conecta con redes (nets).** Acerca el cursor a un pin, haz clic y arrastra la línea verde hasta el pin de destino. Si necesitas bifurcar una señal, cruza la línea sobre un cable existente: KiCad pone un nodo (punto verde grueso) que confirma la unión eléctrica. Mantén los trazos ortogonales, en líneas rectas.

![Módulo base interconectado](img/fotos_esquematico/Imagen%2028.png)
*Figura 8.2: Módulo base terminado e interconectado, listo para replicarse.*

**6. Replica el módulo y valida con el ERC.** Selecciona todo el circuito, cópialo y pégalo hasta tener los módulos que necesites (en el proyecto de la materia se hicieron 4). Si el ERC (Electrical Rules Checker) te marca errores de red no alimentada, inserta el símbolo **`PWR_FLAG`** en esas redes: le dice al programa que esa red recibirá energía de una fuente externa.

**7. Conecta con el exterior usando etiquetas de red.** En vez de cruzar cables por todo el diagrama, usa **Net Labels**: asigna el mismo nombre a los pines que deben estar unidos y KiCad los conecta virtualmente. Es lo que después se usa en el volante para las redes `D21`, `D22` y `D34`. Agrega también los conectores físicos (pin headers) de entrada y salida.

![Esquemático final completo](img/fotos_esquematico/Imagen%2039.png)
*Figura 8.3: Diagrama esquemático finalizado, con net labels y conectores, listo para pasar al layout.*

**Resultado de este paso:** un esquemático validado por el ERC y una netlist lista para convertirse en placa física.

---

## Paso 2 — Pasa el circuito a la placa física (layout en KiCad)

Ahora traduces el circuito lógico a su forma física: dónde va cada componente y por dónde pasan las pistas de cobre.

**1. Abre el editor de placas desde el esquemático.** Usa el botón de abrir el editor de placas (el icono verde). Hazlo con la ventana principal del proyecto de KiCad abierta en segundo plano, o el editor perderá el enlace con el esquemático.

**2. Importa los componentes con `F8`.** Ejecuta **Actualizar placa desde esquema** (`F8`). Los componentes aparecen en pantalla unidos por líneas azules: es el **ratsnest**, la guía virtual que te dice qué se conecta con qué.

![Componentes importados con ratsnest](img/fotos_editor/Imagen2.png)
*Figura 8.4: Componentes importados al editor de placas, con el ratsnest marcando las conexiones pendientes.*

**3. Configura el ancho de pista.** En el menú de anchos predefinidos agrega **0.4 mm** (señal) y **0.8 mm**. Para la fresadora MonoFab SRM-20, las pistas de señal van a **0.4 mm**: con ese grosor la máquina aísla bien las pistas sin romperlas.

**4. Enruta en la capa F.Cu.** Selecciona la pista de 0.4 mm, ponte en la capa **F.Cu** (cobre frontal) y usa la herramienta de enrutar pistas. Al hacer clic en un pad, KiCad ilumina los pads de destino. Reglas de oro: **sin ángulos de 90°** (todos los cambios de dirección a 45°) y sin encimar pistas.

![Pistas a 45 grados, sin ángulos rectos](img/fotos_editor/Imagen8.png)
*Figura 8.5: Trazos a 45 grados: los ángulos de 90° se evitan porque dan problemas de manufactura.*

**5. Si una pista bloquea a otra, usa el truco de la resistencia 0.** En una placa de una sola cara, un cruce inevitable se resuelve poniendo una resistencia de 0 Ω como puente (jumper): une las dos líneas por encima. El DRC puede marcar una advertencia, pero físicamente es válido.

**6. Dibuja el contorno en Edge.Cuts.** Selecciona la capa **Edge.Cuts** y dibuja la figura que delimita la placa con las herramientas de formas. El ancho de línea debe ser de **2 mm**, igual que la broca de contorno, y el relleno en ninguno. Verifica con la herramienta de medida (`Ctrl + Shift + M`).

**7. Marca las perforaciones y el relleno de cobre.** En la capa **User.1** dibuja los círculos guía de las perforaciones, centrados en los pads. Luego, en **F.Cu**, crea una zona rellena (copper pour) con un polígono cerrado por el interior del contorno y presiona la tecla **B** para que KiCad calcule el relleno esquivando pistas y pads.

![Placa finalizada en alto contraste](img/Imagen%2043.jpeg)
*Figura 8.6: Placa terminada en el editor: pistas, contorno y relleno de cobre.*

**8. Verifica con el DRC y el visor 3D.** Ejecuta el **DRC (Design Rule Checker)**: los avisos en amarillo en una placa compacta son normales; lo importante es no tener errores que afecten el funcionamiento. Revisa la placa en el **visor 3D (`Alt + 3`)** para ver que los componentes no choquen y que las perforaciones no colisionen. Si necesitas girar la placa para la cortadora, selecciónala toda y presiona **R**.

![Vista 3D de la placa terminada](img/Imagen%2046.jpeg)
*Figura 8.7: Inspección isométrica de la placa en el visor 3D.*

**9. Exporta las capas en SVG.** Ve a `Archivo > Salidas de fabricación > Gerbers`, cambia el formato a **SVG** y selecciona las capas **F.Cu, Edge.Cuts y User.1**. Activa "Comprobar relleno de zonas antes de trazar" y pulsa **Trazar**. Salen un archivo `.svg` por capa: pistas, perforaciones y bordes.

**Resultado de este paso:** los archivos SVG de pistas, perforaciones y contorno, listos para convertirlos en trayectorias de fresado.

---

## Paso 3 — Genera las trayectorias de fresado en Mods CE

Los SVG de KiCad todavía no los entiende la fresadora: hay que convertirlos en trayectorias (G-Code / `.rml`) con **Mods CE**, una herramienta web basada en nodos.

**1. Abre Mods CE y carga el programa de la SRM-20.** Entra a [modsproject.org](https://modsproject.org), abre **Programs**, busca "sr" y selecciona **`mill 2D PCB`** (máquinas Roland). Se abre una red de nodos que procesa el archivo desde el SVG hasta el código de corte.

**2. Procesa las pistas.** Carga `Pistas.svg` en el nodo de entrada y haz clic en **`invert`**: esto le dice a la máquina que frese el aislamiento *alrededor* de las pistas, no sobre ellas. Configura la herramienta en **`0.40mm flat`** (fresa plana de 0.4 mm), el **offset number en 2** (dos pasadas alrededor de cada pista) y pulsa **Calculate**.

![Configuración de trazado SVG en Mods CE](img/fotos_mods/Imagen44.jpg)
*Figura 8.8: Exportación vectorial lista: capas seleccionadas y formato SVG.*

![Inversión de vectores para el fresado de aislamiento](img/fotos_mods/Imagen50.jpg)
*Figura 8.9: El botón "invert" hace que la fresadora quite el cobre alrededor de las pistas, no las pistas mismas.*

**3. Revisa el renderizado antes de guardar.** Pulsa **View** para ver el recorrido en 2D y el render 3D. Ojo: en el render 3D, **el área oscura es el cobre que se va a remover** y el área clara son tus pistas. Si se ve al revés, vuelve al nodo de conversión y dale a `invert` otra vez.

![Renderizado 3D de la placa en Mods CE](img/Imagen%2062.png)
*Figura 8.10: Render 3D: lo oscuro se fresa, lo claro queda como pista.*

**4. Configura la máquina y guarda el archivo.** En el nodo final **Roland SRM-20 milling machine** pon la velocidad en **4 mm/s** y el origen en **X: 0, Y: 0, Z: 0**. Pulsa **`save file`** y renombra el archivo de inmediato, por ejemplo `1_Pistas.rml` (Mods CE los guarda a todos como `SVG image.rml`).

**5. Repite para perforaciones y contorno, cambiando los parámetros.**

| Archivo | Herramienta | Offsets | Velocidad | Nombre final |
| :--- | :--- | :---: | :--- | :--- |
| Pistas | Fresa plana 0.40 mm | 2 | 4 mm/s | `1_Pistas.rml` |
| Perforaciones | Broca 0.79 mm (0.8 mm) | 1 | **0.3 mm/s** | `2_Perforaciones.rml` |
| Contorno | Fresa de corte 1.9–2.0 mm | 1 | 4 mm/s | `3_Contorno.rml` |

!!! danger "La velocidad de perforación no se negocia"
    La broca de 0.8 mm es extremadamente frágil: en perforaciones la velocidad **debe bajar a 0.3 mm/s**. Si la máquina taladra rápido, la broca se rompe al instante.

![Archivos RML exportados y renombrados](img/fotos_mods/Imagen56.jpg)
*Figura 8.11: Los tres archivos .rml listos y renombrados: pistas, perforaciones y contorno.*

**6. Instala VPanel para SRM-20.** Es el software de control de la fresadora: descárgalo del centro de descargas de Roland DGSHAPE (modelo SRM-20, pestaña Software), acepta la licencia y ejecuta el instalador.

**Resultado de este paso:** tres archivos `.rml` renombrados y el software de control instalado.

---

## Paso 4 — Fresa la placa de práctica en la MonoFab SRM-20

Con los `.rml` listos, toca materializar la placa en la fresadora **Roland MonoFab SRM-20**.

**1. Instala drivers y VPanel.** Descarga el driver de la SRM-20 desde el centro de descargas de Roland (compatible con Windows 10 y 11), conéctala por USB y enciéndela para que el sistema la reconozca. Luego instala **VPanel for SRM-20** ejecutando el instalador como administrador.

**2. Prepara el material.** Necesitas: placa fenólica de cobre, **cama de sacrificio de MDF**, fresa de 2 mm (contorno), broca de 0.8 mm (perforaciones) y fresa plana de 0.4 mm (pistas). Pega la placa de cobre sobre la cama de sacrificio con **cinta doble cara**, bien derecha y plana, y atornilla la cama a la plataforma de la máquina.

![Materiales: placa de cobre y fresas de diferentes medidas](img/Imagen98.png)
*Figura 8.12: Placa fenólica virgen y las tres herramientas: 0.4 mm, 0.8 mm y 2 mm.*

**3. Monta la primera herramienta.** Con la llave Allen afloja el prisionero del cabezal e inserta la broca de 0.8 mm: **siempre se empieza por las perforaciones**.

**4. Calibra el origen X, Y, Z.** Con las flechas de VPanel mueve el cabezal hasta la esquina inferior izquierda de la placa y guarda con el botón **X/Y** de *Set Origin Point*. Para el Z, baja la herramienta poco a poco con el husillo encendido (**Spindle ON**) y el paso del cursor al mínimo (x1 o x10): detente en cuanto escuches fricción y veas salir un poco de polvo brillante, ese es el Z-0. Guarda con el botón **Z** y sube la punta unos milímetros antes de apagar el husillo.

**5. Fresa en este orden, sin excepciones.** En VPanel pulsa **Cut**, agrega el archivo `.rml` con **Add** y pulsa **Output**:

1. **Perforaciones** (broca 0.8 mm, 0.3 mm/s).
2. **Pistas** (fresa 0.4 mm, 4 mm/s).
3. **Contorno** (fresa 2 mm, 4 mm/s).

Al cambiar de herramienta **solo se recalibra el eje Z**; X e Y quedan como están. Entre cada etapa, abre la cubierta y aspira el polvo de cobre y fibra de vidrio. Y durante el corte, que la computadora **no se suspenda ni se apague**: se corta la comunicación y se arruina el trabajo.

![La fresadora cortando el material](img/Imagen108.png)
*Figura 8.13: La SRM-20 ejecutando las trayectorias sobre la placa.*

**6. Despega la placa.** Al terminar el contorno, desatornilla la cama de sacrificio y despega la placa con cuidado.

![Placa de cobre fresada y terminada](img/Imagen110.png)
*Figura 8.14: Placa de circuito impreso fresada: pistas aisladas, perforaciones y contorno cortado.*

**Resultado de este paso:** una placa fresada en cobre, lista para soldar y probar. En este proyecto la placa fresada sirvió para practicar el flujo completo de manufactura antes de mandar a fabricar la placa final del volante.

---

## Paso 5 — Simula el circuito en Multisim

Antes de soldar nada, en la materia se validó el comportamiento de los circuitos con **NI Multisim**, con instrumentos virtuales. Son dos prácticas que enseñan a comprobar un circuito sin tocar un componente físico.

**1. Barrido en DC de un transistor.** Se arma el circuito con un transistor 2N2222A (Q1), una fuente de corriente IB en la base y una fuente de voltaje VCE en el colector. En el menú **DC Sweep** se configura la Source 1 (VCE, de 0 a 10 V) y la Source 2 (IB, con incrementos de 0.0005 A), se elige la variable a medir (`I(Q1[IC])`) en la pestaña **Output** y se pulsa **Run**. El **Grapher View** muestra las curvas características: a más corriente de base, más corriente de colector.

![Circuito del transistor para el barrido en DC](img/imagenes_multisim/Imagen6.png)
*Figura 8.15: Circuito base del análisis: transistor Q1, fuente IB en la base y fuente VCE en el colector.*

**2. Rectificador de media onda con osciloscopio.** Se arma un circuito con generador de funciones (60 Hz, 120 Vp), un diodo y una resistencia de 1 kΩ en serie. Se cambia el modo a **Interactive Simulation**, se agrega el **osciloscopio** y se conectan dos canales: uno a la entrada y otro a la salida del diodo. La pantalla muestra la onda rectificada: el diodo bloquea la parte negativa y solo deja pasar la mitad positiva.

![Señal rectificada en el osciloscopio](img/imagenes_multisim/Imagen13.png)
*Figura 8.16: La onda de salida muestra solo los semiciclos positivos: el diodo rectificó la señal.*

**Resultado de este paso:** comprobar en simulación cómo se comporta un circuito antes de construirlo. La validación propia del volante se hizo después con el DRC, la prueba de continuidad y las pruebas en vivo del Paso 10.

---

## Paso 6 — Diseña la PCB final del volante en Altium Designer

La placa de práctica se fresó en la MonoFab, pero la placa final del volante se diseñó en **Altium Designer** y se mandó a fabricar: es una PCB de dos capas, con su forma octagonal, sus footprints y su serigrafía.

**1. Instala Altium y crea el proyecto.** Descarga el instalador desde el portal de Altium, instala los paquetes básicos y verifica que tu licencia institucional esté activa en *License Management*. Crea el proyecto con `File > New > Project`.

**2. Busca los componentes reales.** En el panel **Components** / **Manufacturer Part Search** importa: el módulo **ESP32**, los pulsadores tipo Omron para los mandos, el diodo **1N4007**, los headers para la OLED y las resistencias limitadoras. Al elegir cada componente, verifica que tenga su **footprint** y su modelo 3D: así la transición al 3D sale limpia.

**3. Cablea el esquemático con net labels.** Arrastra los símbolos al lienzo (`.SchDoc`), pon los puertos **GND** y **VCC (3.3V)** y usa **Net Label** (`Ctrl + W`) para las señales, con los nombres `D21`, `D22` y `D34`. Así evitas saturar el plano de líneas. En los pines que no se usan, pon la marca **Generic No ERC** (la "X" roja) para que no salgan falsas alarmas.

**4. Valida el esquemático.** Ve a `Project > Validate PCB Project...`: si el panel *Messages* no arroja errores, el circuito está listo para pasar a la placa.

**5. Transfiere el diseño a la PCB.** Ve a `Design > Update PCB Document...` y en la ventana de *Engineering Change Order* pulsa **Validate Changes** y luego **Execute Changes**. Los footprints aparecen fuera del área de trabajo unidos por el ratsnest (líneas amarillas).

![Componentes importados con ratsnest en Altium](img/imagenes_altium/Imagen13.png)
*Figura 8.17: Footprints importados al editor de PCB, con las conexiones lógicas pendientes por rutar.*

**6. Enruta a 0.4 mm, en dos capas.** Con la herramienta de enrutado interactivo (`Ctrl + W`) ajusta el ancho de pista a **0.4 mm** para las señales. La placa tiene dos capas: **Top Layer** (rojo) y **Bottom Layer** (azul); cambia de capa con vías para evitar cruces. Cambios de dirección siempre a **45°**, nunca a 90°. Para tramos complejos puedes usar `Route > Auto Route > All...`.

**7. Define el contorno, los agujeros y el plano de tierra.** En la capa **Mechanical 1** traza el contorno octagonal de la placa. En cada esquina coloca un pad con agujero de **3.2 mm** para tornillería M3, con la casilla **Plated** desactivada (agujero no metalizado). Con **Polygon Pour** rellena las áreas libres con el plano de **GND** (activa *Remove Dead Copper* y ejecuta *Repour*). En **Top Overlay** agrega la leyenda **"JuanMa"** en la serigrafía.

**8. Verifica con el DRC y el visor 3D.** En `Tools > Design Rule Check...` pulsa **Run Design Rule Check**: el resultado debe ser **0 errores**. Pulsa la tecla **3** para ver el modelo 3D y comprobar la alineación de componentes y la serigrafía (tecla **2** para volver a 2D).

![DRC con 0 errores](img/imagenes_altium/Imagen26.png)
*Figura 8.18: Panel Messages confirmando la verificación DRC sin errores.*

![Render 3D de la PCB del volante](img/imagenes_altium/Imagen27.png)
*Figura 8.19: Modelo 3D de la placa final: componentes, conectores y serigrafía "JuanMa".*

**9. Exporta los Gerber y el NC Drill.** Ve a `File > Fabrication Outputs > Gerber Files` e incluye: cobre Top (`.GTL`) y Bottom (`.GBL`), solder mask Top (`.GTS`) y Bottom (`.GBS`), silkscreen Top (`.GTO`) y Bottom (`.GBO`) y el perfil de la placa (`.GM`). Luego en `File > Fabrication Outputs > NC Drill Files` pon las unidades en **milímetros** y el formato **4:4**. Comprime todo lo de la carpeta `Project Outputs for...` en un solo `.ZIP`.

![Carpeta de salidas de fabricación](img/imagenes_altium/Imagen32.png)
*Figura 8.20: Archivos Gerber y NC Drill generados, listos para empaquetar.*

**Resultado de este paso:** un `.ZIP` con los Gerber y el NC Drill, listo para el fabricante.

---

## Paso 7 — Manda a fabricar la PCB a JLCPCB

**1. Sube el paquete a JLCPCB.** Entra a la plataforma de JLCPCB, crea una orden de PCB y carga el `.ZIP` con los Gerber y el NC Drill del Paso 6.

**2. Revisa los parámetros antes de pedir.** La placa es de **2 capas**, con pistas de señal de 0.4 mm y agujeros de montaje de 3.2 mm para tornillería M3. Confirma que el visor de Gerber de la plataforma muestre el contorno octagonal, los footprints de los botones SW1–SW6, los headers del ESP32 y de la OLED, y la serigrafía "JuanMa".

**3. Espera la placa y revísala al llegar.** Cuando llegue, revisa que no haya pistas cortadas, que los agujeros estén en su lugar y que la serigrafía se lea bien. Si algo no coincide con el diseño, no sueldes todavía: compara con el modelo 3D de Altium.

**Resultado de este paso:** la PCB verde del volante, lista para soldar.

---

## Paso 8 — Conoce el mapeo de pines

Antes de soldar o programar, esta es la tabla que manda: cada componente, a qué pin del ESP32 va y con qué nombre de red quedó en Altium. Guárdala a la mano, porque el código del Paso 9 usa exactamente estos números.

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

!!! warning "Ojo con el orden de los botones"
    El orden SW1–SW6 se tomó del orden en que aparecen los botones en el archivo de conexiones (`Conexiones_volante.xlsm`). Si al probar un botón enciende otro número en el gamepad, solo hay que cambiar los números en `BUTTON_PINS` en el código, en orden SW1 a SW6. Ningún botón usa el 21, el 22 (OLED) ni el 34 (potenciómetro).

---

## Paso 9 — Suelda todos los componentes

Limpia, suelda en orden, limpia otra vez y verifica. La técnica es soldadura THT (through-hole): calienta a la vez el pad y el pin, acerca la soldadura hasta que fluya y retira el cautín dejando una unión brillante en forma de cono.

**1. Limpia la placa.** Pasa alcohol isopropílico por los pads para quitar polvo y grasa.

**2. Suelda los headers del ESP32 (J1/J2).** Pin por pin, verificando que queden rectos: el módulo debe entrar y salir sin forzarlo.

**3. Suelda los 6 botones Omron (SW1–SW6).** Cada botón va en su footprint: SW1 rojo (lateral izquierdo), SW2 blanco (lateral derecho) y SW3–SW6 amarillos (A, B, X, Y). Antes de soldar, prueba uno en seco: debe entrar sin forzarlo (5 mm entre agujeros del mismo lado, 12.5 mm de un lado al otro).

![Botones Omron soldados en la placa](img/imagenes_soldadura/Imagen4.png)
*Figura 8.21: Los 6 botones ya soldados en sus footprints SW1–SW6.*

**4. Suelda el diodo 1N4007 respetando la banda.** El diodo protege contra polaridad inversa: la banda debe quedar en el sentido que marca la serigrafía y el esquemático. Un diodo al revés deja el circuito sin protección.

![Diodo 1N4007 soldado, con la banda visible](img/imagenes_soldadura/Imagen5.png)
*Figura 8.22: Diodo 1N4007 con la banda de orientación visible.*

**5. Suelda los headers de la OLED, los LEDs y las resistencias.** Los headers macho/hembra de la pantalla (GND, VCC, SCL, SDA), los dos LEDs con su resistencia en serie de 220 Ω / 330 Ω y los pines restantes siguiendo las redes D21, D22 y D34.

![Soldando la PCB del volante](img/imagenes_soldadura/Imagen2.png)
*Figura 8.23: Soldadura through-hole paso a paso sobre la placa del volante.*

**6. Si sale un puente, retrabaja con malla desoldadora.** Si dos pines vecinos quedan unidos por soldadura, apoya la malla sobre el puente, calienta con el cautín y la malla absorbe el exceso. No raspes la placa.

**7. Limpia los residuos de pasta con alcohol isopropílico al 99%.** Con un cepillo suave, quita el flux sobrante y deja secar la placa antes de conectarla. No empapes el potenciómetro ni los botones por dentro, y en la placa fresada no talles fuerte porque los pads de cobre se levantan fácil. No uses agua, alcohol del 70%, acetona ni thinner.

**8. Verifica que cada unión se vea bien.** Una unión bien hecha se ve brillante, tiene forma de cono, cubre el pad y el pin, y no tiene puentes con el pin vecino.

![Unión brillante y cónica en primer plano](img/imagenes_soldadura/Imagen9.png)
*Figura 8.24: Detalle de una unión bien hecha: brillante y cónica.*

**9. Mide continuidad con el multímetro antes de conectar el ESP32.** Con la placa sin energizar, verifica cada red: GND, VCC 3.3V (sin corto a GND), D21, D22, D34, el diodo (conduce en un solo sentido), los botones (suenan solo al presionar) y los headers de la OLED (sin puentes entre pines vecinos).

![Prueba de continuidad con el multímetro](img/imagenes_soldadura/Imagen11.png)
*Figura 8.25: Multímetro en modo continuidad midiendo en la placa del volante.*

!!! warning "Antes de conectar la alimentación"
    No conectes el ESP32 ni la fuente hasta que la prueba de continuidad VCC - GND no dé corto. Un corto en alimentación puede dañar el módulo.

**Resultado de este paso:** placa soldada, limpia y verificada con multímetro.

---

## Paso 10 — Programa el firmware en Arduino IDE

**1. Instala las librerías.** En Arduino IDE ve al Library Manager e instala **ESP32-BLE-Gamepad**, **NimBLE-Arduino**, **Adafruit SSD1306** y **Adafruit GFX Library**.

**2. Selecciona la placa.** Elige la placa **ESP32 DEV KIT V1** (DOIT ESP32 DEVKIT V1) y el puerto al que conectaste el módulo.

**3. Copia el código.** El archivo es [`Volante_BLE_con_botones.ino`](recursos/archivos/Volante_BLE_con_botones.ino) (también incluido en este paquete, en `docs/recursos/archivos/`).

**4. Compila y sube.** Al compilar debe salir sin errores: en este proyecto el sketch usó 656,228 bytes (50%) de programa y 38,524 bytes (11%) de memoria dinámica.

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

## Pruebas y resultados

**1. Empareja el volante.** Enciende la placa y busca **"Volante Juan"** en el Bluetooth de tu celular o tu PC. Al vincularse, el LED verde se enciende y el rojo se apaga.

**2. Gira el volante y presiona los botones.** La OLED debe mostrar el giro con la barra, el estado del Bluetooth y el nombre del último botón presionado. Abre el Monitor Serial a 115200 para ver los valores `raw=`, `filtrado=` y `steering=` en vivo.

**3. Pruébalo como control en Windows.** Abre `joy.cpl` (Panel de control de dispositivos de juego) y verifica que el giro mueva el eje y que cada botón SW1–SW6 encienda su número de botón (1–6). Esa es la prueba que confirma que el orden de los botones quedó bien.

| Prueba | Resultado | Evidencia |
| :--- | :--- | :--- |
| Compilación en Arduino IDE | Sin errores: 656,228 bytes (50%) de programa y 38,524 bytes (11%) de memoria dinámica | — |
| Emparejamiento Bluetooth | "Volante Juan" aparece en el celular y se vincula | Figura 8.26 |
| LED de estado | Verde = conectado; rojo = esperando conexión | Figuras 8.26 y 8.27 |
| OLED | Muestra el giro, el estado del BT y el último botón; texto derecho (corregido con `setRotation(2)`) | Figuras 8.26–8.30 |
| Botones | La OLED muestra el nombre del último botón presionado (LAT IZQ, LAT DER, A, B, X, Y) | Figuras 8.28, 8.29 y 8.30 |
| Giro | La OLED muestra el valor de giro (en las fotos, −32767 a tope a la izquierda) | Figuras 8.26 y 8.27 |

![Placa encendida y conectada por Bluetooth](img/imagenes_proyecto_final/Imagen1.jpg)
*Figura 8.26: Placa encendida y conectada por Bluetooth: LED verde encendido y OLED con "BT: conectado".*

![LED rojo, sin conexión Bluetooth](img/imagenes_proyecto_final/Imagen2.jpg)
*Figura 8.27: Sin conexión, el LED rojo está encendido y la OLED muestra "BT: esperando...".*

![La OLED muestra el último botón presionado: A](img/imagenes_proyecto_final/Imagen3.jpg)
*Figura 8.28: La OLED muestra el nombre del último botón presionado (en la foto: A).*

![La OLED muestra el último botón presionado: B](img/imagenes_proyecto_final/Imagen4.jpg)
*Figura 8.29: La OLED muestra el nombre del último botón presionado (en la foto: B).*

![La OLED muestra el último botón presionado: Y](img/imagenes_proyecto_final/Imagen5.jpg)
*Figura 8.30: La OLED muestra el nombre del último botón presionado (en la foto: Y).*

![Volante Juan vinculado en el Bluetooth del celular](img/imagenes_proyecto_final/Imagen6.jpg)
*Figura 8.31: "Volante Juan" vinculado en el Bluetooth del celular.*

!!! warning "Pruebas pendientes"
    * **Prueba en `joy.cpl` (Windows):** confirmar que cada botón SW1–SW6 enciende su número de botón (1–6) en el gamepad. El orden SW → botón se tomó del orden en que aparecen los botones en el archivo de conexiones (`Conexiones_volante.xlsm`); la prueba en `joy.cpl` es la que confirma el número de cada botón.
    * **Documentación del potenciómetro:** calibración y pruebas de giro detalladas (se agregarán después).

---

## Conclusiones y trabajo futuro

El volante funciona de extremo a extremo: el esquemático se validó con el ERC, el layout pasó el DRC, la placa de práctica se fresó en la MonoFab, los circuitos se simularon en Multisim, el diseño en Altium Designer pasó el DRC con 0 errores, la placa se manufacturó en JLCPCB, los componentes se soldaron y verificaron con multímetro, el firmware compiló sin errores y las pruebas muestran el volante conectado por Bluetooth, con la OLED, los botones y los LEDs funcionando como se diseñaron.

**Trabajo futuro:**

* Prueba en `joy.cpl` y en un juego, para validar el volante como control.
* Documentar el potenciómetro: calibración y pruebas de giro.
* Fijar el potenciómetro al aro del volante (por ahora está suelto, conectado con cables).

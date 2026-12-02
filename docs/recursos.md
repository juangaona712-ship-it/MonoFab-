# 9. Referencias y Recursos

!!! abstract "Objetivo de esta sección"
    Esta sección reúne todos los enlaces, programas, librerías y archivos que se usan a lo largo de la documentación: las páginas del sitio, las descargas oficiales del software, los archivos del proyecto para descargar y la estructura del repositorio de GitHub. Al final se listan las referencias en formato APA.

---

## 9.1 Sitio Web y Repositorio

| Recurso | Enlace | Descripción |
| :--- | :--- | :--- |
| Sitio de la documentación | [juangaona712-ship-it.github.io/MonoFab-](https://juangaona712-ship-it.github.io/MonoFab-/) | Página publicada con GitHub Pages. |
| Repositorio en GitHub | [github.com/juangaona712-ship-it/MonoFab-](https://github.com/juangaona712-ship-it/MonoFab-) | Código fuente del sitio (archivos Markdown, imágenes y configuración). |

---

## 9.2 Páginas de la Documentación

| # | Página | Enlace | Archivo fuente |
| :-: | :--- | :--- | :--- |
| — | Inicio | [Abrir](index.md) | `docs/index.md` |
| 1 | Diseño del Esquemático (KiCad) | [Abrir](esquematico.md) | `docs/esquematico.md` |
| 2 | Editor de Placas (Layout, KiCad) | [Abrir](editor-placas.md) | `docs/editor-placas.md` |
| 3 | Mods CE y Ajustes | [Abrir](mods-ce.md) | `docs/mods-ce.md` |
| 4 | Operación de la MonoFab SRM-20 | [Abrir](monoFab.md) | `docs/monoFab.md` |
| 5 | Simulación en Multisim | [Abrir](multisim.md) | `docs/multisim.md` |
| 6 | Altium Designer | [Abrir](altium.md) | `docs/altium.md` |
| 7 | Soldaduras: Técnicas y Resultados | [Abrir](soldadura.md) | `docs/soldadura.md` |
| 8 | Proyecto Final - Volante Gamer | [Abrir](proyecto_final.md) | `docs/proyecto_final.md` |
| 9 | Referencias y Recursos | Esta página | `docs/recursos.md` |

---

## 9.3 Enlaces Externos Citados en la Documentación

Estos son los enlaces que aparecen dentro de las páginas del sitio.

| Enlace | Para qué se usa | Dónde se cita |
| :--- | :--- | :--- |
| [kicad.org/download](https://www.kicad.org/download/) | Descarga oficial de KiCad. | [1. Esquemático](esquematico.md) |
| [modsproject.org](https://modsproject.org) | Mods CE, para generar las trayectorias de fresado. | [3. Mods CE](mods-ce.md) |
| [downloadcenter.rolanddg.com/SRM-20](https://downloadcenter.rolanddg.com/SRM-20) | Controladores y VPanel de la Roland SRM-20. | [4. MonoFab](monoFab.md) |
| [altium.com/products/download](https://www.altium.com/products/download/) | Descarga oficial de Altium Designer. | [6. Altium](altium.md) |

---

## 9.4 Software, Servicios y Librerías Utilizadas

Herramientas que se mencionan en la documentación, con su página oficial.

| Herramienta | Enlace oficial | Dónde se usa |
| :--- | :--- | :--- |
| KiCad EDA | [kicad.org](https://www.kicad.org/) | [1. Esquemático](esquematico.md) y [2. Editor de Placas](editor-placas.md) |
| KiCad FabLib | [gitlab.fabcloud.org/pub/libraries/electronics/kicad](https://gitlab.fabcloud.org/pub/libraries/electronics/kicad) | [1. Esquemático](esquematico.md) |
| Mods CE | [modsproject.org](https://modsproject.org) | [3. Mods CE](mods-ce.md) |
| VPanel for SRM-20 | [downloadcenter.rolanddg.com/SRM-20](https://downloadcenter.rolanddg.com/SRM-20) | [3. Mods CE](mods-ce.md) y [4. MonoFab](monoFab.md) |
| NI Multisim | [ni.com/multisim](https://www.ni.com/es/shop/product/multisim.html) | [5. Multisim](multisim.md) |
| Altium Designer | [altium.com](https://www.altium.com/altium-designer) | [6. Altium](altium.md) y [8. Proyecto Final](proyecto_final.md) |
| JLCPCB | [jlcpcb.com](https://jlcpcb.com/) | [8. Proyecto Final](proyecto_final.md) |
| Arduino IDE | [arduino.cc/en/software](https://www.arduino.cc/en/software) | [8. Proyecto Final](proyecto_final.md) |
| ESP32-BLE-Gamepad | [github.com/lemmingDev/ESP32-BLE-Gamepad](https://github.com/lemmingDev/ESP32-BLE-Gamepad) | [8. Proyecto Final](proyecto_final.md) |
| NimBLE-Arduino | [github.com/h2zero/NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino) | [8. Proyecto Final](proyecto_final.md) |
| Adafruit SSD1306 | [github.com/adafruit/Adafruit_SSD1306](https://github.com/adafruit/Adafruit_SSD1306) | [8. Proyecto Final](proyecto_final.md) |
| Adafruit GFX Library | [github.com/adafruit/Adafruit-GFX-Library](https://github.com/adafruit/Adafruit-GFX-Library) | [8. Proyecto Final](proyecto_final.md) |
| MkDocs | [mkdocs.org](https://www.mkdocs.org/) | Generador de este sitio |
| Material for MkDocs | [squidfunk.github.io/mkdocs-material](https://squidfunk.github.io/mkdocs-material/) | Tema de este sitio |
| GitHub Pages | [pages.github.com](https://pages.github.com/) | Alojamiento de este sitio |

---

## 9.5 Archivos para Descargar

| Archivo | Descripción | Dónde se usa |
| :--- | :--- | :--- |
| [Sacrificio SS.dxf](recursos/archivos/Sacrificio%20SS.dxf) | Plano de la cama de sacrificio para la Roland SRM-20. | [4. MonoFab](monoFab.md) |
| [Volante_BLE_con_botones.ino](recursos/archivos/Volante_BLE_con_botones.ino) | Firmware del volante gamer para el ESP32 (Arduino IDE). | [8. Proyecto Final](proyecto_final.md) |

<!-- Cuando se suban al repositorio (docs/recursos/archivos/), descomentar estas dos filas y pegarlas en la tabla de arriba:
| [Proyecto_Altium_Volante_Gamer.zip](recursos/archivos/Proyecto_Altium_Volante_Gamer.zip) | Proyecto completo de Altium: esquemático, PCB, Gerber, BOM y reporte del DRC. | [8. Proyecto Final](proyecto_final.md) |
| [JLCPCB.rul](recursos/archivos/JLCPCB.rul) | Reglas de diseño de JLCPCB para Altium. | [8. Proyecto Final](proyecto_final.md) |
-->

---

## 9.6 Archivos del Repositorio

Estructura del repositorio [juangaona712-ship-it/MonoFab-](https://github.com/juangaona712-ship-it/MonoFab-):

| Ruta | Contenido |
| :--- | :--- |
| `README.md` | Presentación del proyecto en GitHub. |
| `mkdocs.yml` | Configuración del sitio: menú, tema y colores. |
| `requirements.txt` | Dependencias de Python (`mkdocs`, `mkdocs-material`). |
| `.github/workflows/ci.yml` | Publicación automática del sitio en GitHub Pages. |
| `LICENSE` | Licencia del repositorio. |
| `docs/*.md` | Las 10 páginas de la documentación (ver sección 9.2). |
| `docs/stylesheets/custom.css` | Estilos personalizados del sitio. |
| `docs/recursos/archivos/` | Archivos para descargar (ver sección 9.5). |
| `docs/img/` | Logo, fotos del equipo, fondos y capturas generales (128 archivos). |
| `docs/img/fotos_esquematico/` | Capturas del esquemático en KiCad (40 archivos). |
| `docs/img/fotos_editor/` | Capturas del editor de placas de KiCad (26 archivos). |
| `docs/img/fotos_mods/` | Capturas de Mods CE (16 archivos). |
| `docs/img/imagenes_multisim/` | Capturas de Multisim (23 archivos). |
| `docs/img/imagenes_altium/` | Capturas de Altium Designer (33 archivos). |
| `docs/img/imagenes_soldadura/` | Fotos de soldadura (12 archivos). |
| `docs/img/imagenes_proyecto_final/` | Fotos del volante gamer (10 archivos). |
| `docs/img/imagenes_gemini/` | Capturas de Altium, JLCPCB y Arduino IDE del proyecto final (22 archivos). |

---

## 9.7 Referencias (Formato APA)

* Adafruit Industries. (s.f.). *Adafruit GFX Library* [Software]. GitHub. <https://github.com/adafruit/Adafruit-GFX-Library>
* Adafruit Industries. (s.f.). *Adafruit SSD1306* [Software]. GitHub. <https://github.com/adafruit/Adafruit_SSD1306>
* Altium. (s.f.). *Altium Designer* [Software]. <https://www.altium.com/products/download/>
* Arduino. (s.f.). *Arduino IDE* [Software]. <https://www.arduino.cc/en/software>
* Fab Foundation. (s.f.). *KiCad FabLib* [Software]. GitLab. <https://gitlab.fabcloud.org/pub/libraries/electronics/kicad>
* Gaona Serrano, J. M., y Ruvalcaba Pérez, B. S. (2026). *MonoFab-: Documentación de diseño de PCB* [Repositorio]. GitHub. <https://github.com/juangaona712-ship-it/MonoFab->
* h2zero. (s.f.). *NimBLE-Arduino* [Software]. GitHub. <https://github.com/h2zero/NimBLE-Arduino>
* JLCPCB. (s.f.). *PCB prototype & PCB fabrication manufacturer*. <https://jlcpcb.com/>
* KiCad. (s.f.). *Download KiCad* [Software]. <https://www.kicad.org/download/>
* lemmingDev. (s.f.). *ESP32-BLE-Gamepad* [Software]. GitHub. <https://github.com/lemmingDev/ESP32-BLE-Gamepad>
* Mods Project. (s.f.). *Mods CE* [Software]. <https://modsproject.org>
* National Instruments. (s.f.). *Multisim* [Software]. <https://www.ni.com/es/shop/product/multisim.html>
* Roland DG Corporation. (s.f.). *SRM-20 Download Center*. <https://downloadcenter.rolanddg.com/SRM-20>
* Squidfunk. (s.f.). *Material for MkDocs* [Software]. <https://squidfunk.github.io/mkdocs-material/>
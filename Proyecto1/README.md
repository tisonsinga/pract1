# 🏥 MedLexer: Motor de Análisis Léxico para Entornos Médicos

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=c%2B%2B)
![Qt](https://img.shields.io/badge/Qt_Framework-6.8.3-41CD52?style=flat-square&logo=qt)
![Graphviz](https://img.shields.io/badge/Graphviz-Auto--Render-blue?style=flat-square)

##  Visión General
**MedLexer** es una herramienta de software desarrollada como la primera fase de un compilador. Su función principal es leer, tokenizar y validar archivos de configuración hospitalaria con extensión `.med`. 

A través de una interfaz gráfica intuitiva construida en Qt, el programa procesa el código fuente utilizando un Autómata Finito Determinista (AFD) programado estrictamente con lógica matemática y transiciones de estado, sin depender de librerías de expresiones regulares (`std::regex`).

##  Innovaciones Técnicas del Proyecto
Este analizador destaca por implementaciones nativas diseñadas para optimizar el rendimiento y la tolerancia a fallos:

1. **Arquitectura de Recuperación (Panic Mode):** El analizador no se detiene al encontrar un símbolo extraño o una cadena rota. En su lugar, empaqueta el error con su línea/columna exacta, limpia el lexema actual, reinicia el estado a `0` y continúa escaneando el resto del documento.
2. **Auto-Renderizado de Diagramas:** En lugar de requerir que el usuario copie el código `.dot` en páginas web de terceros, MedLexer invoca directamente a la consola del sistema operativo (`system()`) para compilar y generar la imagen `.png` de la estructura hospitalaria en tiempo real.
3. **Clasificación Lambda:** Se implementó una función inyectada (`classifyWord`) basada en ramificaciones lógicas para determinar palabras reservadas y especialidades, evitando el consumo de memoria de estructuras de datos pesadas.
4. **Limpieza Dinámica de Datos:** Los lexemas son pre-procesados en la etapa de reportería para eliminar caracteres residuales (como comillas dobles), lo que garantiza un conteo cruzado de citas y médicos 100% preciso.

## Entorno de Desarrollo y Dependencias
Para que el proyecto compile y ejecute correctamente, el entorno anfitrión debe contar con:
* **Compilador:** MinGW 13.1.0 (Arquitectura de 64 bits).
* **Framework Gráfico:** Qt 6.8.3 LTS (Incluyendo Qt Creator y CMake).
* **Motor de Diagramas:** Graphviz. *Nota crucial:* Durante su instalación en Windows, debe seleccionarse la opción de agregarlo a las variables de entorno (`System PATH`) para que el programa pueda ejecutar los comandos por consola.

##  Guía de Despliegue Local
1. Descarga o clona este repositorio en tu equipo.
2. Ejecuta el entorno de **Qt Creator**.
3. Dirígete al menú superior y selecciona `File` > `Open File or Project`.
4. Navega hasta la carpeta del proyecto y abre el archivo principal de configuración `MedLexer.pro`.
5. Cuando el IDE solicite la configuración del Kit, asegúrate de marcar **Desktop Qt 6.8.3 MinGW 64-bit**.
6. Inicia la compilación presionando el botón verde de "Run" en la esquina inferior izquierda (o usa el atajo `Ctrl + R`).

##  Archivos `.med` para poner a prueba el programa
El repositorio incluye una carpeta dedicada llamada `tests/` que contiene una batería de 10 archivos `.med` diseñados específicamente para someter a estrés al AFD. Estos incluyen:
* Archivos con sintaxis perfecta y datos masivos.
* Evaluaciones de errores léxicos básicos (caracteres no reconocidos).
* Casos límite estructurales (cadenas que provocan salto de línea sin cerrar).
* Fallos semánticos (fechas inexistentes o formatos de hora fuera de rango).

##  Salidas del Sistema
Una vez finalizado el análisis, MedLexer es capaz de exportar la información extraída a los siguientes formatos:
* **Módulo Estadístico (HTML):** 4 reportes dinámicos que detallan el historial de los pacientes, la carga laboral de los médicos, la agenda de citas (marcando conflictos de horario) y un *Dashboard* con KPIs.
* **Módulo de Auditoría (HTML):** Un reporte tabular listando todos los errores léxicos atrapados durante el Modo Pánico.
* **Módulo Visual (PNG):** Diagrama jerárquico generado de forma autónoma.

---
*Desarrollado por Adrián Quiñónez para el curso de Lenguajes Formales y de Programación. Universidad de San Carlos de Guatemala (USAC) - 2026.*
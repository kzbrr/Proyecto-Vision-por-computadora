# Cabeza Robótica con Visión por Computadora

Proyecto de desarrollo de una cabeza robótica animatrónica capaz de percibir su entorno mediante visión artificial y reaccionar con movimiento autónomo en tiempo real.

---

## Visión General del Proyecto

El objetivo es construir una cabeza robótica con **2 grados de libertad** (pan y tilt) que use una cámara con IA integrada para interpretar señales visuales del entorno y traducirlas en movimiento. La cabeza podrá seguir objetos, reaccionar a personas, o responder a comandos visuales, dependiendo del modelo de visión que se le cargue.

El proyecto se desarrolla en etapas progresivas: primero se dominan las herramientas por separado (visión, servos, comunicación entre núcleos), y luego se integran en el sistema completo.

---

## Hardware

| Componente | Función |
|---|---|
| [XIAO ESP32-S3](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/) | Microcontrolador principal — procesa la lógica y controla los servos |
| [Grove AI V2](https://wiki.seeedstudio.com/grove_vision_ai_v2/) | Módulo de cámara con inferencia local — corre modelos de visión sin nube |
| 2× MG995 | Servomotores del mecanismo de movimiento |
| [Wio Terminal](https://wiki.seeedstudio.com/Wio-Terminal-Getting-Started/) | Pantalla TFT para retroalimentación visual y experimentos de display |

### Mecanismo de Movimiento

La cabeza usa dos servos MG995 conectados mediante un sistema de varillaje a una rótula central, lo que permite movimiento en dos ejes independientes:

- **Pan** (izquierda / derecha): los dos servos giran en el mismo sentido
- **Tilt** (arriba / abajo): los dos servos giran en sentido inverso

Este diseño permite orientar la cabeza hacia cualquier punto del espacio frente a ella usando solo dos motores.

---

## Etapas de Desarrollo

El proyecto se construye progresivamente. Cada etapa introduce una habilidad nueva que se integra en la siguiente.

### Etapa 1 — Entender la visión artificial
Aprender a usar el módulo Grove AI V2: cómo invocar un modelo, leer los resultados de inferencia y extraer coordenadas de los objetos detectados. Se usó detección de gestos (piedra, papel, tijera) como ejemplo concreto para practicar la interpretación de datos de visión.

### Etapa 2 — Controlar servomotores
Aprender a mover un servo con precisión, incluyendo control de velocidad, límites de ángulo y movimientos continuos. Se probó un servo individual y posteriormente el control simultáneo de dos servos con proporciones configurables.

### Etapa 3 — Procesamiento paralelo (dual-core)
El ESP32-S3 tiene dos núcleos. Distribuir las tareas en paralelo — una para la inferencia de visión y otra para el movimiento — evita que una bloquee a la otra y hace el sistema más responsivo.

### Etapa 4 — Integración: visión → movimiento *(en progreso)*
Conectar la salida de visión directamente al control de los dos servos para que la cabeza apunte hacia lo que la cámara detecta. La posición X del objeto detectado controla el eje pan; la posición Y controla el eje tilt.

### Etapa 5 — Sistema completo *(próximamente)*
Ensamble del mecanismo físico, calibración de los servos, ajuste del modelo de visión y comportamientos finales de la cabeza.

---

## Estructura del Repositorio

```
Codigo_Cabeza_Robotica/         ← Código de producción de la cabeza
Pruebas_XIAO_ESP32-S3/          ← Experimentos con visión, servos y dual-core
Pruebas_WIO_TERMINAL/           ← Experimentos de animación y display
Documentacion/                  ← Documentos del proyecto
```

---

## Tecnologías Clave

- **FreeRTOS** — sistema operativo de tiempo real integrado en el ESP32, usado para correr tareas en paralelo en los dos núcleos del procesador
- **SSCMA (Seeed SenseCraft Model Assistant)** — framework de Seeed para correr modelos de visión en dispositivos embebidos
- **TFT_eSPI** — librería de display para el Wio Terminal

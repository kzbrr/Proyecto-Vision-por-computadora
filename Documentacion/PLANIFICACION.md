# Planificación del Proyecto — Cabeza Robótica con Visión

**Objetivo final:** Cabeza robótica con 2 GDL que detecta una cara humana y orienta su mirada hacia ella en tiempo real.  
**Plazo:** ~4 semanas

---

## Resumen de Etapas

| Etapa | Descripción | Estado |
|---|---|---|
| 1 | Fundamentos de visión artificial | ✅ Completada |
| 2 | Control de servomotores | ✅ Completada |
| 3 | Procesamiento dual-core | ✅ Completada |
| 4 | Integración visión → 1 servo (pan) | 🔄 En progreso |
| 5 | Extensión a 2 servos (pan + tilt) | ⬜ Pendiente |
| 6 | Cambio a modelo de detección facial | ⬜ Pendiente |
| 7 | Ensamble, calibración y entrega | ⬜ Pendiente |

---

## Etapa 4 — Integración visión → movimiento en 1 eje
> Semana 1

El módulo de visión ya funciona y el servo ya funciona. Esta etapa los conecta: la coordenada X del objeto detectado mueve el servo de pan.

**Tareas:**
- [ ] Verificar que `angulotr` se actualiza correctamente con `map(x, 0, 240, 0, 180)`
- [ ] Confirmar que el servo sigue suavemente la posición X (sin saltos bruscos)
- [ ] Ajustar la velocidad de seguimiento (incremento de ángulo por ciclo)
- [ ] Probar con distintas distancias y posiciones de la mano/objeto

**Criterio de éxito:** El servo gira hacia el objeto detectado y lo sigue al moverlo de izquierda a derecha frente a la cámara.

---

## Etapa 5 — Extensión a 2 servos (pan + tilt)
> Semana 1–2

Agregar el segundo servo para controlar el eje vertical (tilt). La coordenada Y del objeto detectado controla este eje.

**Tareas:**
- [ ] Conectar el segundo MG995 al XIAO ESP32-S3 (definir pin)
- [ ] Adaptar el código para manejar dos instancias de servo
- [ ] Mapear coordenada Y (0–240) al ángulo del servo de tilt
- [ ] Verificar que ambos servos se mueven de forma independiente y simultánea
- [ ] Ajustar rangos de movimiento para que correspondan con el mecanismo físico

**Criterio de éxito:** El objeto detectado es seguido en ambos ejes (izquierda-derecha y arriba-abajo) de forma simultánea.

---

## Etapa 6 — Cambio al modelo de detección facial
> Semana 2–3

Reemplazar el modelo de gestos por un modelo de detección de caras. El comportamiento del código no cambia — solo cambia lo que la cámara detecta.

**Tareas:**
- [ ] Identificar y cargar el modelo de detección facial compatible con Grove AI V2 / SSCMA
- [ ] Verificar que el modelo devuelve bounding boxes con coordenadas x, y, w, h
- [ ] Confirmar que el índice de clase corresponde a "cara" en el nuevo modelo
- [ ] Actualizar el código para usar el nuevo modelo (ajustar clases si cambian)
- [ ] Probar detección con distintas condiciones de luz y distancias
- [ ] Manejar el caso de "ninguna cara detectada" (servo mantiene última posición o vuelve al centro)

**Criterio de éxito:** La cabeza detecta una cara humana y actualiza las coordenadas de seguimiento correctamente.

---

## Etapa 7 — Ensamble, calibración y entrega
> Semana 3–4

Integrar el código con el hardware físico ensamblado, calibrar el rango de movimiento y afinar el comportamiento final.

**Tareas:**
- [ ] Ensamblar el mecanismo pan/tilt con los dos MG995
- [ ] Verificar que los ángulos del software corresponden al movimiento físico real
- [ ] Calibrar los límites mecánicos (evitar que el servo fuerce contra el tope físico)
- [ ] Ajustar suavizado del movimiento para que la cabeza se vea natural
- [ ] Prueba de estrés: seguimiento continuo por varios minutos sin errores
- [ ] Documentar el resultado final y actualizar el README

**Criterio de éxito:** La cabeza detecta una cara y la sigue de forma fluida y continua con ambos ejes.

---

## Riesgos

| Riesgo | Probabilidad | Mitigación |
|---|---|---|
| El modelo facial para Grove AI V2 no está disponible o es incompatible | Media | Investigar con anticipación en la semana 1; como alternativa, usar detección de mano con tracking de posición |
| El mecanismo físico tiene holgura o imprecisión mecánica | Alta | Calibrar rangos en software para compensar; agregar zona muerta alrededor del centro |
| El tiempo de inferencia introduce lag visible en el movimiento | Baja | El diseño dual-core ya lo mitiga; ajustar frecuencia de actualización si es necesario |

---

## Notas

- El código actual no usa mutex para los globales compartidos entre núcleos. Mientras solo un núcleo escriba y el otro lea, es funcionalmente seguro para este caso de uso.
- El rango de coordenadas del Grove AI V2 es **0–240** en ambos ejes (resolución del modelo, no de la cámara física).
- Los MG995 operan en el rango **0°–180°**. El centro mecánico (90°) debe coincidir con el centro visual de la cámara.

# Guion del video · LinUC Pájaro Amarillo (15 minutos)

- **Responsables del guion:** Luigi Ravelli y Andrés Rosas (cronometraje)
- **Presentación asociada:** `docs/presentacion/Presentacion_LinUC.pdf` (15 diapositivas)
- **Formato:** videollamada con los 5 integrantes en cámara; Luigi comparte pantalla (presentación + Ubuntu con `./build/linuc` listo). Grabación con OBS Studio o `Win + Alt + R`.

## Distribución de tiempos

| Bloque | Diapositivas | Demo en pantalla | Quién habla | Duración | Acumulado |
|---|---|---|---|---:|---:|
| Apertura | 1 a 4 | Compilar con `./build.sh` (42/42 en verde) | Alfredo, Luigi y Miguel | 2:00 | 2:00 |
| Algoritmos | 5 a 8 | Conjunto 1 en la pestaña 2 de Qt 6 | Miguel, Luigi, Guillermo, Andrés y Alfredo | 5:00 | 7:00 |
| Métricas y comparación | 9 | Pestaña 3: tabla, barras y empate | Alfredo | 2:00 | 9:00 |
| Validación | 10 | Abrir `multiples_errores.csv` en Qt 6 | Miguel | 1:00 | 10:00 |
| Verificación y pruebas | 11 a 13 | `test_algoritmos` y `test_coherencia` | Guillermo y Andrés | 3:00 | 13:00 |
| Cierre | 14 y 15 | — | Alfredo y Andrés | 2:00 | 15:00 |

---

## Guion paso a paso

### Bloque 1 · Apertura (0:00 – 2:00)
- **Diapositiva 1 · Alfredo (0:25):** saluda, presenta al Equipo 5, la materia (Sistemas Operativos, NRC 15784, UCAB) y al Prof. Gustavo Lara Jr., e introduce **LinUC Pájaro Amarillo**.
- **Diapositiva 2 · Luigi (0:30):** resume el objetivo, los 5 algoritmos (6 modos), las 8 métricas y la interfaz gráfica en Qt 6 con soporte CSV.
- **Diapositiva 3 · Luigi (0:35):** explica la arquitectura modular (`linuc_core` separado de la interfaz Qt 6 y `tests/`). Muestra brevemente en la terminal: `linuc$ ./build.sh` con compilación sin advertencias y `42/42` pruebas aprobadas.
- **Diapositiva 4 · Miguel (0:30):** repasa las reglas clave (CPU única, costo 0, desempate por llegada e ID natural, estados y reglas de desalojo/quantum).

### Bloque 2 · Algoritmos y demo (2:00 – 7:00)
Luigi deja abierta la ventana `./build/linuc` en la pestaña **1. Procesos**, carga `tests/conjuntos/conjunto1.csv` y pasa a **2. Simular un algoritmo**.
- **Diapositiva 5 · Miguel (1:15):** explica FCFS y SJF no apropiativos. Luigi simula ambos con Conjunto 1 (TE prom. `8.75` y `7.75`, `TR = TE`).
- **Diapositiva 6 · Luigi (1:15):** explica SRTF y por qué funciona `std::priority_queue` cuando solo cambia el restante del proceso en CPU. Simula SRTF en Conjunto 1 (TE prom. `6.50`, desalojo en `t=1`) y menciona el ejemplo de clase (TF `16, 7, 5, 11`).
- **Diapositiva 7 · Guillermo (1:15):** explica Round Robin y los 3 casos de borde (llegada simultánea al vencimiento, término exacto y cola vacía). Luigi simula `RR q=2` (TE prom. `12.75`, TR prom. `2.00`).
- **Diapositiva 8 · Andrés y Alfredo (1:15):** Andrés explica Prioridades sin desalojo y el riesgo de inanición (`7.75`); Alfredo explica Prioridades con desalojo y por qué empata con SRTF en el Conjunto 1 (`6.50`). Luigi simula ambas variantes.

### Bloque 3 · Métricas y comparación (7:00 – 9:00)
- **Diapositiva 9 · Alfredo (2:00):** explica las fórmulas (TTR, TE, TR, throughput, uso de CPU) y cómo `elegirMejor()` evita errores de redondeo usando `sumaEspera`.
  - **Demo:** Luigi cambia a la pestaña **3. Comparar todos**, pulsa **Comparar los 8**, cambia el desplegable **Barras de** entre espera y respuesta, y señala el empate resaltado en verde (`SRTF` y `Prioridades con desalojo`, `6.50 u.t.`).

### Bloque 4 · Validación CSV (9:00 – 10:00)
- **Diapositiva 10 · Miguel (1:00):** explica los formatos aceptados (`,`, `;`, CRLF, BOM UTF-8, espacios y líneas vacías) y la validación estricta.
  - **Demo:** Luigi pulsa **Abrir CSV…** en la pestaña 1 y selecciona `tests/invalidos/multiples_errores.csv`. Se ve el diálogo con los 7 errores y cómo la tabla previa del Conjunto 1 se conserva intacta.

### Bloque 5 · Verificación y pruebas (10:00 – 13:00)
- **Diapositiva 11 · Guillermo (1:00):** muestra cómo las 18 configuraciones de `resultados_esperados.md` y el ejemplo de clase coinciden con `test_algoritmos` (19/19).
- **Diapositiva 12 · Guillermo (1:00):** comenta el gráfico comparativo de los 3 conjuntos (empate `6.50` en C1, SRTF `4.00` en C2, SRTF `2.20` en C3 con CPU ociosa de `14` a `16` y uso `88.24 %`).
- **Diapositiva 13 · Andrés (1:00):** resume las 42 pruebas automáticas y los invariantes de `test_coherencia` sobre 200 conjuntos aleatorios.
  - **Demo:** Luigi muestra la salida en terminal de `./build/pruebas --gtest_filter="SRTF.*:CoherenciaTest.*"`.

### Bloque 6 · Cierre (13:00 – 15:00)
- **Diapositiva 14 · Alfredo (1:00):** presenta las conclusiones principales (SRTF vs. RR `q=2`, efecto del desalojo y calidad del entregable).
- **Diapositiva 15 · Andrés (1:00):** comparte las lecciones aprendidas del Equipo 5 y cierra agradeciendo al profesor.

---

## Lista de preparación antes de grabar

- [ ] En Ubuntu, ejecutar `export PS1='linuc$ '` para no mostrar usuario ni nombre de equipo.
- [ ] Confirmar que `~/linuc-pajaro-amarillo` esté compilado (`./build.sh` en verde, 42/42).
- [ ] Tener abierto `docs/presentacion/Presentacion_LinUC.pdf` (o `presentacion.html` en modo presentación con tecla `F`).
- [ ] Tener abierto `./build/linuc` y ubicada la carpeta `tests/invalidos/` para el diálogo CSV.
- [ ] Verificar que no aparezcan correos, C.I., notificaciones personales ni barras de marcadores en pantalla.
- [ ] Si en el ensayo se pasa de 15:00, recortar pausas en la demo de algoritmos (nunca las conclusiones).

## Tabla de cronometraje para el ensayo (Andrés)

| Bloque | Meta | Tiempo ensayo | Ajuste necesario |
|---|---:|---:|---|
| Apertura (1–4) | 2:00 | __:__ | |
| Algoritmos (5–8) | 5:00 | __:__ | |
| Métricas y comparación (9) | 2:00 | __:__ | |
| Validación CSV (10) | 1:00 | __:__ | |
| Verificación y pruebas (11–13) | 3:00 | __:__ | |
| Cierre (14–15) | 2:00 | __:__ | |
| **Total** | **15:00** | **__:__** | |

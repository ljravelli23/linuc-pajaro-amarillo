# Resultados esperados · 18 configuraciones

> **Proyecto:** LinUC Pájaro Amarillo · Equipo 5 · Sistemas Operativos (NRC 15784)  
> **Responsable:** Guillermo Salas  
> **Fuente:** reglas de la sección 3 de `docs/PLAN_DE_ACCION.md` y hojas de cálculo a mano (18 configuraciones: 6 algoritmos × 3 conjuntos).

---

## Datos de los conjuntos

| Conjunto | Procesos `(id, llegada, ráfaga, prioridad)` |
|---|---|
| **Conjunto 1 (enunciado)** | P1 `(0, 8, 3)`, P2 `(1, 4, 1)`, P3 `(2, 9, 4)`, P4 `(3, 5, 2)` |
| **Conjunto 2 (enunciado)** | P1 `(0, 10, 2)`, P2 `(2, 3, 1)`, P3 `(4, 6, 3)`, P4 `(6, 1, 1)`, P5 `(8, 4, 2)` |
| **Conjunto 3 (nuestro)** | P1 `(0, 4, 4)`, P2 `(1, 6, 3)`, P3 `(1, 2, 2)`, P4 `(4, 2, 3)`, P5 `(16, 1, 2)` |

---

## 1. FCFS

### FCFS · Conjunto 1 (Hoja 1 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 8 | 8 | 0 | 0 |
| P2 | 8 | 12 | 11 | 7 | 7 |
| P3 | 12 | 21 | 19 | 10 | 10 |
| P4 | 21 | 26 | 23 | 18 | 18 |

- **TTR promedio:** 15,25 · **TE promedio:** 8,75 · **TR promedio:** 8,75
- **Tiempo total:** 26 · **Tiempo ocioso:** 0
- **Throughput:** 4 / 26 = 0,15 procesos/u.t. (15,38 %) · **Uso de CPU:** 100,00 %

### FCFS · Conjunto 2 (Hoja 2 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 10 | 10 | 0 | 0 |
| P2 | 10 | 13 | 11 | 8 | 8 |
| P3 | 13 | 19 | 15 | 9 | 9 |
| P4 | 19 | 20 | 14 | 13 | 13 |
| P5 | 20 | 24 | 16 | 12 | 12 |

- **TTR promedio:** 13,20 · **TE promedio:** 8,40 · **TR promedio:** 8,40
- **Tiempo total:** 24 · **Tiempo ocioso:** 0
- **Throughput:** 5 / 24 = 0,21 procesos/u.t. (20,83 %) · **Uso de CPU:** 100,00 %

### FCFS · Conjunto 3 (Hoja 3 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 4 | 4 | 0 | 0 |
| P2 | 4 | 10 | 9 | 3 | 3 |
| P3 | 10 | 12 | 11 | 9 | 9 |
| P4 | 12 | 14 | 10 | 8 | 8 |
| P5 | 16 | 17 | 1 | 0 | 0 |

- **TTR promedio:** 7,00 · **TE promedio:** 4,00 · **TR promedio:** 4,00
- **Tiempo total:** 17 · **Tiempo ocioso:** 2
- **Throughput:** 5 / 17 = 0,29 procesos/u.t. (29,41 %) · **Uso de CPU:** 88,24 %

---

## 2. SJF (no apropiativo)

### SJF · Conjunto 1 (Hoja 4 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 8 | 8 | 0 | 0 |
| P2 | 8 | 12 | 11 | 7 | 7 |
| P3 | 17 | 26 | 24 | 15 | 15 |
| P4 | 12 | 17 | 14 | 9 | 9 |

- **TTR promedio:** 14,25 · **TE promedio:** 7,75 · **TR promedio:** 7,75
- **Tiempo total:** 26 · **Tiempo ocioso:** 0
- **Throughput:** 4 / 26 = 0,15 procesos/u.t. (15,38 %) · **Uso de CPU:** 100,00 %

### SJF · Conjunto 2 (Hoja 5 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 10 | 10 | 0 | 0 |
| P2 | 11 | 14 | 12 | 9 | 9 |
| P3 | 18 | 24 | 20 | 14 | 14 |
| P4 | 10 | 11 | 5 | 4 | 4 |
| P5 | 14 | 18 | 10 | 6 | 6 |

- **TTR promedio:** 11,40 · **TE promedio:** 6,60 · **TR promedio:** 6,60
- **Tiempo total:** 24 · **Tiempo ocioso:** 0
- **Throughput:** 5 / 24 = 0,21 procesos/u.t. (20,83 %) · **Uso de CPU:** 100,00 %

### SJF · Conjunto 3 (Hoja 6 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 4 | 4 | 0 | 0 |
| P2 | 8 | 14 | 13 | 7 | 7 |
| P3 | 4 | 6 | 5 | 3 | 3 |
| P4 | 6 | 8 | 4 | 2 | 2 |
| P5 | 16 | 17 | 1 | 0 | 0 |

- **TTR promedio:** 5,40 · **TE promedio:** 2,40 · **TR promedio:** 2,40
- **Tiempo total:** 17 · **Tiempo ocioso:** 2
- **Throughput:** 5 / 17 = 0,29 procesos/u.t. (29,41 %) · **Uso de CPU:** 88,24 %

---

## 3. Round Robin (q = 2)

### Round Robin q = 2 · Conjunto 1 (Hoja 7 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 22 | 22 | 14 | 0 |
| P2 | 2 | 12 | 11 | 7 | 1 |
| P3 | 4 | 26 | 24 | 15 | 2 |
| P4 | 8 | 23 | 20 | 15 | 5 |

- **TTR promedio:** 19,25 · **TE promedio:** 12,75 · **TR promedio:** 2,00
- **Tiempo total:** 26 · **Tiempo ocioso:** 0
- **Throughput:** 4 / 26 = 0,15 procesos/u.t. (15,38 %) · **Uso de CPU:** 100,00 %

### Round Robin q = 2 · Conjunto 2 (Hoja 8 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 24 | 24 | 14 | 0 |
| P2 | 2 | 9 | 7 | 4 | 0 |
| P3 | 6 | 22 | 18 | 12 | 2 |
| P4 | 9 | 10 | 4 | 3 | 3 |
| P5 | 12 | 20 | 12 | 8 | 4 |

- **TTR promedio:** 13,00 · **TE promedio:** 8,20 · **TR promedio:** 1,80
- **Tiempo total:** 24 · **Tiempo ocioso:** 0
- **Throughput:** 5 / 24 = 0,21 procesos/u.t. (20,83 %) · **Uso de CPU:** 100,00 %

### Round Robin q = 2 · Conjunto 3 (Hoja 9 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 8 | 8 | 4 | 0 |
| P2 | 2 | 14 | 13 | 7 | 1 |
| P3 | 4 | 6 | 5 | 3 | 3 |
| P4 | 8 | 10 | 6 | 4 | 4 |
| P5 | 16 | 17 | 1 | 0 | 0 |

- **TTR promedio:** 6,60 · **TE promedio:** 3,60 · **TR promedio:** 1,60
- **Tiempo total:** 17 · **Tiempo ocioso:** 2
- **Throughput:** 5 / 17 = 0,29 procesos/u.t. (29,41 %) · **Uso de CPU:** 88,24 %

---

## 4. Prioridades sin desalojo

### Prioridades sin desalojo · Conjunto 1 (Hoja 10 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 8 | 8 | 0 | 0 |
| P2 | 8 | 12 | 11 | 7 | 7 |
| P3 | 17 | 26 | 24 | 15 | 15 |
| P4 | 12 | 17 | 14 | 9 | 9 |

- **TTR promedio:** 14,25 · **TE promedio:** 7,75 · **TR promedio:** 7,75
- **Tiempo total:** 26 · **Tiempo ocioso:** 0
- **Throughput:** 4 / 26 = 0,15 procesos/u.t. (15,38 %) · **Uso de CPU:** 100,00 %

### Prioridades sin desalojo · Conjunto 2 (Hoja 11 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 10 | 10 | 0 | 0 |
| P2 | 10 | 13 | 11 | 8 | 8 |
| P3 | 18 | 24 | 20 | 14 | 14 |
| P4 | 13 | 14 | 8 | 7 | 7 |
| P5 | 14 | 18 | 10 | 6 | 6 |

- **TTR promedio:** 11,80 · **TE promedio:** 7,00 · **TR promedio:** 7,00
- **Tiempo total:** 24 · **Tiempo ocioso:** 0
- **Throughput:** 5 / 24 = 0,21 procesos/u.t. (20,83 %) · **Uso de CPU:** 100,00 %

### Prioridades sin desalojo · Conjunto 3 (Hoja 12 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 4 | 4 | 0 | 0 |
| P2 | 6 | 12 | 11 | 5 | 5 |
| P3 | 4 | 6 | 5 | 3 | 3 |
| P4 | 12 | 14 | 10 | 8 | 8 |
| P5 | 16 | 17 | 1 | 0 | 0 |

- **TTR promedio:** 6,20 · **TE promedio:** 3,20 · **TR promedio:** 3,20
- **Tiempo total:** 17 · **Tiempo ocioso:** 2
- **Throughput:** 5 / 17 = 0,29 procesos/u.t. (29,41 %) · **Uso de CPU:** 88,24 %

---

## 5. Prioridades con desalojo

### Prioridades con desalojo · Conjunto 1 (Hoja 13 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 17 | 17 | 9 | 0 |
| P2 | 1 | 5 | 4 | 0 | 0 |
| P3 | 17 | 26 | 24 | 15 | 15 |
| P4 | 5 | 10 | 7 | 2 | 2 |

- **TTR promedio:** 13,00 · **TE promedio:** 6,50 · **TR promedio:** 4,25
- **Tiempo total:** 26 · **Tiempo ocioso:** 0
- **Throughput:** 4 / 26 = 0,15 procesos/u.t. (15,38 %) · **Uso de CPU:** 100,00 %

### Prioridades con desalojo · Conjunto 2 (Hoja 14 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 14 | 14 | 4 | 0 |
| P2 | 2 | 5 | 3 | 0 | 0 |
| P3 | 18 | 24 | 20 | 14 | 14 |
| P4 | 6 | 7 | 1 | 0 | 0 |
| P5 | 14 | 18 | 10 | 6 | 6 |

- **TTR promedio:** 9,60 · **TE promedio:** 4,80 · **TR promedio:** 4,00
- **Tiempo total:** 24 · **Tiempo ocioso:** 0
- **Throughput:** 5 / 24 = 0,21 procesos/u.t. (20,83 %) · **Uso de CPU:** 100,00 %

### Prioridades con desalojo · Conjunto 3 (Hoja 15 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 14 | 14 | 10 | 0 |
| P2 | 3 | 9 | 8 | 2 | 2 |
| P3 | 1 | 3 | 2 | 0 | 0 |
| P4 | 9 | 11 | 7 | 5 | 5 |
| P5 | 16 | 17 | 1 | 0 | 0 |

- **TTR promedio:** 6,40 · **TE promedio:** 3,40 · **TR promedio:** 1,40
- **Tiempo total:** 17 · **Tiempo ocioso:** 2
- **Throughput:** 5 / 17 = 0,29 procesos/u.t. (29,41 %) · **Uso de CPU:** 88,24 %

---

## 6. SRTF (SJF expropiativo)

### SRTF · Conjunto 1 (Hoja 16 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 17 | 17 | 9 | 0 |
| P2 | 1 | 5 | 4 | 0 | 0 |
| P3 | 17 | 26 | 24 | 15 | 15 |
| P4 | 5 | 10 | 7 | 2 | 2 |

- **TTR promedio:** 13,00 · **TE promedio:** 6,50 · **TR promedio:** 4,25
- **Tiempo total:** 26 · **Tiempo ocioso:** 0
- **Throughput:** 4 / 26 = 0,15 procesos/u.t. (15,38 %) · **Uso de CPU:** 100,00 %

### SRTF · Conjunto 2 (Hoja 17 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 24 | 24 | 14 | 0 |
| P2 | 2 | 5 | 3 | 0 | 0 |
| P3 | 5 | 12 | 8 | 2 | 1 |
| P4 | 6 | 7 | 1 | 0 | 0 |
| P5 | 12 | 16 | 8 | 4 | 4 |

- **TTR promedio:** 8,80 · **TE promedio:** 4,00 · **TR promedio:** 1,00
- **Tiempo total:** 24 · **Tiempo ocioso:** 0
- **Throughput:** 5 / 24 = 0,21 procesos/u.t. (20,83 %) · **Uso de CPU:** 100,00 %

### SRTF · Conjunto 3 (Hoja 18 de 18)

| Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
|---|---|---|---|---|---|
| P1 | 0 | 6 | 6 | 2 | 0 |
| P2 | 8 | 14 | 13 | 7 | 7 |
| P3 | 1 | 3 | 2 | 0 | 0 |
| P4 | 6 | 8 | 4 | 2 | 2 |
| P5 | 16 | 17 | 1 | 0 | 0 |

- **TTR promedio:** 5,20 · **TE promedio:** 2,20 · **TR promedio:** 1,80
- **Tiempo total:** 17 · **Tiempo ocioso:** 2
- **Throughput:** 5 / 17 = 0,29 procesos/u.t. (29,41 %) · **Uso de CPU:** 88,24 %

---

## Nota

Round Robin con `q = 4` y `q = 6` no lleva hoja a mano; lo cubre `tests/test_coherencia.cpp`.

# Guion del video · LinUC Pájaro Amarillo (15 minutos)

- **Responsables del guion:** Luigi Ravelli y Andrés Rosas (cronometraje)
- **Presentación asociada:** `docs/presentacion/Presentacion_LinUC.pdf` (15 diapositivas)
- **Formato:** un solo video en `.mp4`, grabado en videollamada con los 5 integrantes en cámara de principio a fin. Luigi comparte pantalla (presentación y Ubuntu con `./build/linuc` listo); en la grabación se ven a la vez las cámaras y la pantalla compartida.
- **Partes:** primero la **presentación** con las 15 diapositivas (9:30) y después la **demostración** del programa con todos sus flujos y casos borde (5:30).
- **Cómo leer este guion:** cada bloque dice quién habla, cuánto dura, qué se ve en pantalla y el texto a decir. El texto se puede decir con palabras propias, siempre que se mantengan las cifras y los términos técnicos.

## Distribución de tiempos

| Parte | Bloque | Pantalla | Quién habla | Duración | Acumulado |
|---|---|---|---|---:|---:|
| Presentación | Equipo y roles | Diapositiva 1 | Los 5 | 2:00 | 2:00 |
| Presentación | Objetivo, arquitectura y reglas | Diapositivas 2 a 4 | Luigi y Miguel | 1:20 | 3:20 |
| Presentación | Algoritmos | Diapositivas 5 a 8 | Miguel, Luigi, Guillermo, Andrés y Alfredo | 2:20 | 5:40 |
| Presentación | Métricas y archivos CSV | Diapositivas 9 y 10 | Alfredo y Miguel | 1:10 | 6:50 |
| Presentación | Verificación y pruebas | Diapositivas 11 a 13 | Guillermo y Andrés | 1:30 | 8:20 |
| Presentación | Conclusiones y lecciones | Diapositivas 14 y 15 | Alfredo y Andrés | 1:10 | 9:30 |
| Demostración | Compilación y pruebas | Terminal | Guillermo | 0:30 | 10:00 |
| Demostración | Pestaña Procesos | `./build/linuc` | Andrés | 1:00 | 11:00 |
| Demostración | Archivos CSV | `./build/linuc` | Miguel | 0:45 | 11:45 |
| Demostración | Simular un algoritmo | `./build/linuc` | Luigi y Guillermo | 1:30 | 13:15 |
| Demostración | Comparar todos | `./build/linuc` | Alfredo | 1:15 | 14:30 |
| Demostración | Ayuda y despedida | `./build/linuc` | Andrés | 0:30 | 15:00 |

---

## Parte 1 · Presentación con diapositivas (0:00 – 9:30)

### Equipo y roles (0:00 – 2:00) · Diapositiva 1

**Alfredo (0:15):**
> Buenas, profesor Gustavo Lara. Somos el Equipo 5 de Sistemas Operativos de la UCAB y le presentamos LinUC Pájaro Amarillo, un simulador de planificación de CPU en C++17 con interfaz gráfica en Qt 6.

**Luigi (0:18):**
> Soy Luigi Ravelli, Director de Orquesta del CPU. Coordiné el plan de trabajo; programé el motor de simulación, los cinco algoritmos y la lectura, guardado y exportación de archivos CSV; y armé el manual y estas diapositivas.

**Alfredo (0:18):**
> Soy Alfredo Gruber, Concertino de Interfaz y Métricas. Programé el cálculo de las métricas y la conclusión automática del mejor algoritmo, y la ventana en Qt 6 con el diagrama de Gantt, las barras, las tablas y la bitácora.

**Guillermo (0:18):**
> Soy Guillermo Salas, Afinador de Algoritmos. Calculé los resultados esperados de las dieciocho configuraciones, escribí las pruebas automáticas de los seis modos y el informe de verificación.

**Miguel (0:18):**
> Soy Miguel Delgado, Guardián de la Partitura. Armé el catálogo de archivos CSV de prueba, con archivos válidos, con formatos raros e inválidos, sus pruebas automáticas y el informe de robustez.

**Andrés (0:18):**
> Soy Andrés Rosas, Crítico de Ensayos. Programé el generador de conjuntos y de procesos aleatorios, las pruebas de coherencia sobre doscientos conjuntos al azar, la lista de verificación y el informe de usabilidad.

**Alfredo (0:15):**
> Además, cada uno resolvió a mano su algoritmo en los tres conjuntos. Esas hojas están escaneadas en el repositorio y las usamos para comprobar el simulador.

### Objetivo, arquitectura y reglas (2:00 – 3:20)

**Luigi · Diapositiva 2 (0:15):**
> El objetivo fue un simulador confiable para comparar los algoritmos clásicos de planificación: cinco algoritmos en seis modos y ocho métricas, con procesos desde conjuntos predefinidos, una tabla editable, un generador aleatorio o archivos CSV.

**Luigi · Diapositiva 3 (0:35):**
> Separamos la lógica, en la biblioteca estática linuc_core, de la interfaz en Qt; así los algoritmos se prueban con GoogleTest sin abrir la ventana. El motor está en la clase base Planificador: su método simular avanza instante por instante y es igual para todos. Cada algoritmo solo define cómo entra un proceso a la cola, quién sale y si desaloja: es el patrón método plantilla. La alternativa, un bucle por algoritmo, repetía las llegadas, el Gantt y la bitácora cinco veces.

**Miguel · Diapositiva 4 (0:30):**
> Estas reglas son las mismas en el motor y en las hojas a mano. Hay una sola CPU, los tiempos son enteros y el cambio de contexto cuesta cero. Si dos procesos empatan, gana el que llegó primero y, si llegaron juntos, el de menor ID, comparando el número: P2 va antes que P10. Los estados son Nuevo, Listo, Ejecutando y Terminado; no hay Bloqueado porque no simulamos entrada y salida.

### Algoritmos (3:20 – 5:40)

**Miguel · Diapositiva 5 (0:35):**
> FCFS atiende por orden de llegada con una cola FIFO, una std::deque, y cada proceso corre hasta terminar; por eso el tiempo de respuesta es igual a la espera. Su problema es el efecto convoy: en el Conjunto 1 la espera promedio es 8,75. SJF usa una std::priority_queue ordenada por ráfaga, llegada e ID, y baja la espera a 7,75, aunque puede dejar esperando a los procesos largos.

**Luigi · Diapositiva 6 (0:35):**
> SRTF es la versión expropiativa de SJF: si llega un proceso con una ráfaga estrictamente menor a lo que le falta al de la CPU, lo desaloja. En el Conjunto 1, P2 desaloja a P1 en t igual a 1. La cola es una priority_queue por tiempo restante; funciona porque el único restante que cambia es el del proceso en CPU, que no está en la cola. Es el que logra la menor espera: 6,50.

**Guillermo · Diapositiva 7 (0:35):**
> Round Robin usa una cola FIFO y da turnos de hasta q unidades. Cubrimos tres casos borde: si un proceso llega justo cuando vence el quantum, entra a la cola antes que el desalojado; si termina justo al vencer, no vuelve a la cola; y si la cola está vacía, sigue con un quantum nuevo. En el Conjunto 1, con q igual a 2, 4 y 6 la espera es 12,75, 11,75 y 12,00, pero con 2 tiene la mejor respuesta de los ocho modos: 2,00.

**Andrés · Diapositiva 8 (0:17):**
> En Prioridades sin desalojo, el número menor es la prioridad más alta y solo se decide cuando la CPU queda libre. En el Conjunto 1 la espera es 7,75. Su riesgo es la inanición, que en sistemas reales se evita con envejecimiento.

**Alfredo · Diapositiva 8 (0:18):**
> Con desalojo, un proceso que llega saca al de la CPU solo si su prioridad es estrictamente mejor; con la misma prioridad no lo saca. En el Conjunto 1 sale el mismo orden que en SRTF y los dos empatan en 6,50.

### Métricas y archivos CSV (5:40 – 6:50)

**Alfredo · Diapositiva 9 (0:40):**
> Por cada proceso calculamos el retorno, que es TF menos llegada; la espera, que es retorno menos ráfaga; y la respuesta, que es la primera vez en CPU menos la llegada. Del sistema sacamos los tres promedios, el throughput, que es procesos entre tiempo total, y el uso de CPU. Para elegir el mejor, la función elegirMejor compara la suma entera de las esperas y no el promedio con decimales; así un empate nunca se rompe por un error de redondeo y se nombra a todos los empatados.

**Miguel · Diapositiva 10 (0:30):**
> Los archivos CSV llevan el encabezado id, llegada, ráfaga y prioridad. Aceptamos coma o punto y coma, como guarda Excel en español, saltos de línea de Windows o de Linux, BOM y espacios. Cada número se valida como entero exacto con std::from_chars. Si hay errores, se listan todos con su línea y su motivo, y la tabla que ya estaba cargada no se toca.

### Verificación y pruebas (6:50 – 8:20)

**Guillermo · Diapositiva 11 (0:30):**
> Para verificar, primero resolvimos a mano las dieciocho configuraciones: seis modos por tres conjuntos. Esos resultados están en resultados_esperados.md y en las hojas escaneadas. Luego test_algoritmos compara, proceso por proceso, el primer instante en CPU y el TF del simulador. Las diecinueve pruebas, con el ejemplo de clase, coinciden sin ninguna diferencia.

**Guillermo · Diapositiva 12 (0:30):**
> Este gráfico muestra la espera promedio de los ocho modos en los tres conjuntos. En el Conjunto 1 empatan SRTF y Prioridades con desalojo con 6,50; en el Conjunto 2 gana SRTF con 4,00; y en el Conjunto 3, que es nuestro conjunto propio, gana SRTF con 2,20, con la CPU ociosa de 14 a 16 y un uso de CPU de 88,24 por ciento.

**Andrés · Diapositiva 13 (0:30):**
> En total son cuarenta y dos pruebas en GoogleTest y todas aprueban. Además de los casos exactos, test_coherencia genera doscientos conjuntos al azar, con las semillas 1 a 200, y revisa en los ocho modos reglas que siempre deben cumplirse: ningún proceso empieza antes de llegar, el Gantt no tiene huecos ni solapamientos, cada proceso recibe exactamente su ráfaga y la CPU nunca está ociosa si hay procesos listos.

### Conclusiones y lecciones (8:20 – 9:30)

**Alfredo · Diapositiva 14 (0:40):**
> Como conclusiones: SRTF logró la menor espera en los tres conjuntos y en el ejemplo de clase, empatado con Prioridades con desalojo en el Conjunto 1. Round Robin con q igual a 2 dio la mejor respuesta del Conjunto 1, aunque con más espera: ese es el compromiso de los sistemas interactivos. Y el desalojo ayudó a Prioridades en los conjuntos 1 y 2, pero no en el 3, con 3,40 contra 3,20: depende de cuándo llegan los procesos urgentes.

**Andrés · Diapositiva 15 (0:30):**
> Nos llevamos cuatro lecciones: separar la lógica de la interfaz nos dejó pasar a Qt 6 sin reescribir los algoritmos; automatizar la verificación nos dio confianza al unir el trabajo de cada uno; acordar desde el inicio las reglas y los formatos evitó confusiones; y probar con archivos reales, como los de Excel, nos enseñó a cuidar los casos borde. Ahora les mostramos el programa funcionando.

---

## Parte 2 · Demostración del programa (9:30 – 15:00)

Luigi maneja la pantalla y cada uno narra su parte.

### Compilación y pruebas (9:30 – 10:00) · Guillermo

**En pantalla:** Luigi escribe `./build.sh` en la terminal y luego `./build/pruebas --gtest_filter="SRTF.*:CoherenciaTest.*"`.

**Guillermo (0:30):**
> Así se compila: build.sh configura con CMake, compila sin advertencias y corre las cuarenta y dos pruebas con ctest. Si falta Qt 6, compila solo la biblioteca y las pruebas, y avisa qué paquete instalar. Aquí corremos solo las pruebas de SRTF y las de coherencia, y todas aprueban.

### Pestaña Procesos (10:00 – 11:00) · Andrés

**En pantalla:** Luigi abre `./build/linuc`, que arranca con el ejemplo de clase. En **Conjunto** elige Conjunto 2 y pulsa **Cargar**. En **Aleatorios** pone 5 procesos y semilla 42, pulsa **Generar aleatorios** y lo repite. Pulsa **Agregar proceso** y edita una celda con doble clic. Cambia una ráfaga a `0`, va a la pestaña **2. Simular un algoritmo** y pulsa **Simular**. Vuelve, corrige el valor, selecciona una fila, pulsa **Borrar seleccionados** y luego **Vaciar**. Pulsa **Simular** con la tabla vacía.

**Andrés (1:00):**
> El programa abre con el ejemplo de clase ya cargado. Desde Conjunto cargamos cualquiera de los tres conjuntos. Con Generar aleatorios pedimos cinco procesos con semilla 42; si lo repetimos con la misma semilla salen exactamente los mismos, porque el generador usa mt19937 con esa semilla. Agregar proceso añade una fila con el siguiente ID libre, y cualquier celda se edita con doble clic. Primer caso borde: con una ráfaga en cero, al simular aparece el error con su fila y no se simula nada. Corregimos, borramos una fila y vaciamos la tabla. Segundo caso borde: con la tabla vacía, el programa avisa que no hay procesos.

### Archivos CSV (11:00 – 11:45) · Miguel

**En pantalla:** Luigi pulsa **Abrir CSV…** y abre `tests/validos_raros/punto_y_coma.csv`. Luego abre `tests/invalidos/multiples_errores.csv` y cierra el aviso. Pulsa **Guardar CSV…** y guarda en un archivo nuevo. Por último abre `tests/conjuntos/conjunto1.csv`.

**Miguel (0:45):**
> Abrimos un CSV separado con punto y coma, como lo guarda Excel en español, y carga sin problema. Ahora uno con varios errores: el programa los lista todos, siete, cada uno con su línea y su motivo, y la tabla que estaba cargada queda igual. Con Guardar CSV guardamos los procesos actuales en un archivo nuevo. Y abrimos el Conjunto 1 para las simulaciones.

### Simular un algoritmo (11:45 – 13:15) · Luigi y Guillermo

**En pantalla:** en la pestaña **2. Simular un algoritmo**, Luigi simula FCFS, SJF y SRTF; en SRTF muestra el Gantt, la tabla, el resumen y la bitácora, y la oculta y la muestra con **Mostrar la bitácora**. Después elige Round Robin con quantum 2, 4 y 6, y las dos variantes de Prioridades. Al final pulsa **Exportar CSV…**.

**Luigi (0:45):**
> En la pestaña dos elegimos el algoritmo. En FCFS, SJF y SRTF el campo Quantum está deshabilitado porque no lo usan. Con SRTF se ve el diagrama de Gantt, con un color fijo por proceso; la tabla por proceso con la fila de promedios; el resumen del sistema; y la bitácora instante por instante, que dice quién llega, quién entra a la CPU y cómo queda la cola. La bitácora se puede ocultar con esta casilla.

**Guillermo (0:35):**
> En Round Robin se habilita el quantum. Con 2 la espera promedio es 12,75; con 4, 11,75; y con 6, 12,00. Y estas son las dos variantes de Prioridades: 7,75 sin desalojo y 6,50 con desalojo.

**Luigi (0:10):**
> Con Exportar CSV guardamos la tabla y el resumen de esta simulación.

### Comparar todos (13:15 – 14:30) · Alfredo

**En pantalla:** en la pestaña **3. Comparar todos**, Luigi pulsa **Comparar los 8**, cambia **Barras de** entre espera, retorno y respuesta, y pulsa **Exportar CSV…**. Luego carga el Conjunto 3 en la pestaña 1, pulsa **Comparar los 8** y, en la pestaña 2, simula SRTF para mostrar el bloque gris «ociosa».

**Alfredo (1:15):**
> En la pestaña tres, Comparar los 8 corre los ocho modos con los mismos procesos. En el Conjunto 1 quedan marcadas en verde las dos filas empatadas, SRTF y Prioridades con desalojo, con 6,50, y la conclusión las nombra a las dos. Con Barras de cambiamos entre espera, retorno y respuesta; la barra más corta sale en verde. Exportar CSV guarda la tabla y la conclusión. Último caso borde: el Conjunto 3, donde P2 y P3 llegan juntos en t igual a 1 y la CPU queda ociosa. Gana SRTF con 2,20, el uso de CPU baja a 88,24 por ciento y, en el Gantt, el bloque gris marca la CPU ociosa de 14 a 16.

### Ayuda y despedida (14:30 – 15:00) · Andrés

**En pantalla:** Luigi abre la pestaña **Ayuda**.

**Andrés (0:30):**
> En la pestaña Ayuda está el resumen de uso, el formato de los CSV, las reglas de simulación y las fórmulas. Con esto terminamos la demostración de LinUC Pájaro Amarillo. Gracias, profesor; quedamos atentos a sus preguntas.

---

## Lista de preparación antes de grabar

- [ ] Los 5 con cámara encendida y buena luz; en la grabación se ven las cámaras junto con la pantalla compartida.
- [ ] En Ubuntu, ejecutar `export PS1='linuc$ '` para no mostrar usuario ni nombre de equipo.
- [ ] Repo actualizado y compilado (`git pull` y `./build.sh` en verde, 42/42).
- [ ] Abierto `docs/presentacion/Presentacion_LinUC.pdf` (o `presentacion.html` en modo presentación con la tecla `F`).
- [ ] Abierto `./build/linuc` y a mano las carpetas `tests/conjuntos/`, `tests/validos_raros/` y `tests/invalidos/`.
- [ ] Sin correos, C.I., notificaciones personales ni barras de marcadores en pantalla.
- [ ] Si en el ensayo se pasa de 15:00, recortar pausas en la demostración, nunca la presentación de roles ni las conclusiones.

## Tabla de cronometraje para el ensayo (Andrés)

| Parte | Bloque | Meta | Tiempo ensayo | Ajuste necesario |
|---|---|---:|---:|---|
| Presentación | Equipo y roles (1) | 2:00 | __:__ | |
| Presentación | Objetivo, arquitectura y reglas (2–4) | 1:20 | __:__ | |
| Presentación | Algoritmos (5–8) | 2:20 | __:__ | |
| Presentación | Métricas y archivos CSV (9–10) | 1:10 | __:__ | |
| Presentación | Verificación y pruebas (11–13) | 1:30 | __:__ | |
| Presentación | Conclusiones y lecciones (14–15) | 1:10 | __:__ | |
| Demostración | Compilación y pruebas | 0:30 | __:__ | |
| Demostración | Pestaña Procesos | 1:00 | __:__ | |
| Demostración | Archivos CSV | 0:45 | __:__ | |
| Demostración | Simular un algoritmo | 1:30 | __:__ | |
| Demostración | Comparar todos | 1:15 | __:__ | |
| Demostración | Ayuda y despedida | 0:30 | __:__ | |
| | **Total** | **15:00** | **__:__** | |

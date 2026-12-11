# Plan de acción · LinUC Pájaro Amarillo

> **Equipo 5** · Sistemas Operativos (NRC 15784) · Prof. Gustavo Lara Jr.
>
> - **Entrega:** domingo 20 de diciembre: el software (link del repositorio), el manual en PDF y el video.
> - **Defensa:** jueves 7 de enero de 2027, virtual y con nuestras laptops.

**Cómo leer esto:**
- La sección 1 es el resumen.
- En la sección 6 busca tu nombre: ahí está todo lo tuyo, paso a paso.
- Todos programamos una parte y cada uno sube sus commits desde su cuenta. Los comandos están en la sección 8.
- Las reglas de la sección 3 valen igual para el programa y para las hojas a mano.

## Índice

1. Resumen
2. Lo que ya está decidido
3. Reglas de simulación
4. Datos de los conjuntos
5. Calendario por semanas
6. Qué hace cada integrante
7. Preparar la computadora
8. Git y GitHub
9. Arquitectura: carpetas, archivos y funciones
10. Pruebas automáticas
11. Cálculo a mano: las 18 hojas
12. Manual de usuario
13. Video del 20 de diciembre
14. Defensa del 7 de enero
15. Si sobra tiempo
16. Riesgos y plan B

## 1. Resumen

Hacemos un simulador de planificación de CPU **en consola**, en C++17 sobre Ubuntu 24.04. Tiene FCFS, SJF, SRTF, Round Robin y Prioridades (con y sin desalojo). Muestra:
- la bitácora;
- el diagrama de Gantt con colores;
- las métricas por proceso y del sistema;
- una tabla comparativa con barras;
- la conclusión del mejor algoritmo.

**Todos programamos una parte.** Cada uno tiene sus propios archivos y los sube con sus commits, desde su cuenta. Las partes siguen la matriz del anteproyecto:
- Luigi y Alfredo hacen el programa, como dice la matriz.
- Guillermo, Miguel y Andrés convierten en pruebas automáticas lo que la matriz ya les daba: comparar con las hojas a mano, probar las entradas inválidas y hacer las pruebas de regresión.
- Andrés, además, hace el generador de procesos, que usa en sus pruebas.

| Integrante | Rol | Su parte del código | Pruebas y documentos | Algoritmo a mano y en la defensa |
|---|---|---|---|---|
| Luigi Ravelli | Director de Orquesta del CPU | Estructura y compilación, proceso, motor, los 5 algoritmos, lectura de CSV y `main.cpp` | Introducción e Instalación del manual · arma el manual · versiones, video y entrega | SRTF |
| Alfredo Gruber | Concertino de Interfaz y Métricas | Métricas, conclusión y consola (menús, tablas, Gantt y barras) | `test_metricas` · Guía de uso del manual · diapositivas con Luigi | Prioridades con desalojo |
| Guillermo Salas | Afinador de Algoritmos | `test_algoritmos`: compara el simulador con los resultados esperados | Revisa las 18 hojas que hacemos entre todos · resultados esperados · informe de verificación · Ejemplos prácticos del manual | Round Robin q=2 |
| Miguel Delgado | Guardián de la Partitura | CSV de prueba y `test_csv`: cada archivo malo tiene que dar su mensaje | Catálogo de casos · informe de robustez · valida la Instalación | FCFS y SJF |
| Andrés Rosas | Crítico de Ensayos | Generador de procesos y `test_coherencia`: 200 conjuntos al azar | Lista de verificación · usabilidad y regresión · capturas · Solución de problemas · cronometra | Prioridades sin desalojo |

**Hitos**

| Hito | Cuándo | Qué tiene que estar listo |
|---|---|---|
| H0 | domingo 22 de noviembre | Todos con Ubuntu y el repo clonado, y la estructura en `main` |
| H1 | domingo 13 de diciembre | Todo funciona en consola y todas las pruebas pasan. Versión `v1.0-rc` |
| H2 | sábado 19 de diciembre | Manual en PDF, diapositivas, informes de pruebas, las 18 hojas subidas y código congelado |
| H3 | domingo 20 de diciembre | Video grabado, versión `v1.0` y entrega |
| H4 | jueves 7 de enero | Defensa virtual, con un ensayo antes |

## 2. Lo que ya está decidido

- **Interfaz:** consola avanzada, con menús, colores, Gantt y barras.
  - Si sobra tiempo, se mejora (sección 15).
  - El anteproyecto ya traía la consola como contingencia.
- **Algoritmos:**
  - FCFS.
  - SJF no apropiativo.
  - SRTF, que en clase se llamó «SJF expropiativo».
  - Round Robin con quantum 2, 4 o 6, o el que se escriba.
  - Prioridades con y sin desalojo.
- **Métricas:**
  - Las 6 del enunciado: retorno, espera y respuesta por proceso; retorno promedio, espera promedio y uso de CPU.
  - Dos extra, vistas en clase: throughput y respuesta promedio.
  - Todo con 2 decimales.
- **Mejor algoritmo:** el de menor espera promedio. Si hay empate, se nombra a todos los empatados.
- **CSV:** encabezado `id,llegada,rafaga,prioridad`.
- **Conjunto 3:** lo armamos nosotros (sección 4).
- **Cálculo a mano:** 18 hojas repartidas entre los cinco, que se hacen en la última semana (sección 11).
- **Manual:** de 7 a 8 páginas, con las 5 secciones del enunciado.
- **Entrega del 20 de diciembre:** el software, el manual y el video.
  - El software va en el repositorio: código, script de compilación, ejecutable y CSV de ejemplo.
  - El manual va en PDF, también en el repositorio, porque el enunciado lo pone entre los entregables (punto 11.3).
- **Video:** es la presentación del punto 11.4 del enunciado: 15 minutos, hasta 15 diapositivas, la demo, la comparación de resultados, las conclusiones y las lecciones aprendidas (sección 13).
- **Defensa:** jueves 7 de enero, virtual, con las mismas diapositivas (sección 14).
- **Plataforma:**
  - Ubuntu 24.04 LTS. Quien use Windows lo instala en WSL 2 (sección 7).
  - C++17, GCC 13, CMake y GoogleTest.
- **Git:** cada uno hace sus ramas y sus commits desde su cuenta, y fusiona su propia rama cuando compila y pasan todas las pruebas (sección 8).
- **Privacidad:** el repo es público. No pueden aparecer C.I., correos ni teléfonos en archivos, fotos, commits ni capturas.

## 3. Reglas de simulación

Valen para el programa **y** para las hojas a mano.

1. Hay una sola CPU, los tiempos son enteros y el cambio de contexto cuesta 0.
2. Un proceso que llega en el instante *t* puede usar la CPU desde *t*.
3. **Desempate general:** gana el que llegó antes. Si llegaron juntos, gana el de menor ID (P2 va antes que P10).
4. **FCFS:** la cola atiende por orden de llegada y nadie se interrumpe.
5. **SJF (no apropiativo):** cuando la CPU se libera, entra el de menor ráfaga. Al que está en la CPU no se le interrumpe.
6. **SRTF (SJF expropiativo):**
   - Cuando llega un proceso, desaloja al de la CPU solo si su ráfaga es **estrictamente menor** que lo que le queda al de la CPU.
   - Si es igual, no desaloja.
   - El desalojado vuelve a la cola con lo que le falta.
7. **Round Robin:** cola FIFO; cada proceso usa la CPU hasta *q* unidades seguidas.
   - Al vencer el quantum, el proceso pasa al final de la cola.
   - Si en ese mismo instante llega otro, **el que llega entra primero** a la cola.
   - Si termina justo cuando vence el quantum, termina y no vuelve a la cola.
   - Si el quantum vence y la cola está vacía, sigue en la CPU con un quantum nuevo.
8. **Prioridades:** el número menor es la prioridad más alta.
   - Sin desalojo: cuando la CPU se libera, entra el de mejor prioridad.
   - Con desalojo: el que llega desaloja solo si su prioridad es **estrictamente mejor**. Con la misma prioridad **no** desaloja.
9. **Métricas:**
   - **TF:** instante en que termina.
   - **TTR (retorno)** = TF − llegada.
   - **TE (espera)** = TTR − ráfaga.
   - **TR (respuesta)** = primera vez en la CPU − llegada.
   - **Tiempo total:** el último TF, contado desde t = 0.
   - **Throughput** = procesos terminados ÷ tiempo total. En clase se escribió como porcentaje: 4/16 = 25 %.
   - **Uso de CPU** = tiempo con la CPU ocupada ÷ tiempo total × 100.
10. **Estados:** Nuevo → Listo (llega) → Ejecutando (entra a la CPU) → Listo (lo desalojan o se le vence el quantum) → … → Terminado.

## 4. Datos de los conjuntos

Cada celda es (llegada, ráfaga, prioridad).

| Proceso | Conjunto 1 (enunciado) | Conjunto 2 (enunciado) | Conjunto 3 (nuestro) |
|---|---|---|---|
| P1 | 0, 8, 3 | 0, 10, 2 | 0, 4, 4 |
| P2 | 1, 4, 1 | 2, 3, 1 | 1, 6, 3 |
| P3 | 2, 9, 4 | 4, 6, 3 | 1, 2, 2 |
| P4 | 3, 5, 2 | 6, 1, 1 | 4, 2, 3 |
| P5 | — | 8, 4, 2 | 16, 1, 2 |

- **Conjunto 3:**
  - Está armado para pasar por los casos difíciles: llegadas simultáneas, empates de ráfaga y de prioridad, una CPU ociosa y los casos de borde de Round Robin y de los desalojos.
  - El enunciado pide al menos 4 procesos y este tiene 5.
- **Ejemplo de clase** («SJF expropiativo»), caso extra con resultados conocidos:
  - Procesos: P1 (0, 7), P2 (2, 4), P3 (4, 1) y P4 (5, 4).
  - En clase dio TF 16, 7, 5 y 11.
  - En el CSV todos llevan prioridad 1.
- Las maquetas de pantalla de la sección 9 usan el ejemplo de clase.

## 5. Calendario por semanas

### Del 9 al 15 de noviembre

- **Luigi:** el plan de acción.

### Del 16 al 22 de noviembre · H0

- **Todos:**
  - Leer este plan.
  - Instalar Ubuntu y las herramientas, aceptar la invitación al repo, configurar el correo privado y clonar (sección 7).
- **Luigi:**
  - Sube `feat/estructura`: carpetas, CMake, `build.sh`, los encabezados de la sección 9.2 y un archivo vacío para cada parte. Así nadie tiene que tocar el `CMakeLists.txt`.
  - Sube `feat/motor-y-algoritmos`: el proceso, el motor, los 5 algoritmos y la prueba del ejemplo de clase. Quedó en `main` el domingo 22, antes de lo previsto.

### Del 23 al 29 de noviembre

Con la estructura y el motor en `main`, cada uno crea su rama (comandos en la sección 8):
- **Alfredo:** `feat/metricas`.
- **Andrés:** `feat/generador` y la lista de verificación.
- **Miguel:** `test/csv-archivos`, con los CSV y el catálogo.
- **Guillermo:** la plantilla de `resultados_esperados.md`.

### Del 30 de noviembre al 6 de diciembre

- **Luigi:** `feat/csv`, con los archivos de Miguel.
- **Alfredo:** `feat/consola`, con los menús, las tablas, el Gantt con colores, las barras y la conclusión.

### Del 7 al 13 de diciembre · H1

- **Guillermo:**
  - Llena `resultados_esperados.md` con las 18 configuraciones de la sección 11.
  - En la rama `test/algoritmos`, convierte cada configuración en una prueba (sección 10).
  - Si una prueba falla, la revisa con el dueño del algoritmo y con Luigi, y la anota en el informe de verificación.
- **Miguel:**
  - En la rama `test/csv`, escribe `test_csv` con sus archivos.
  - Prueba en el programa cada caso inválido y anota cada fallo en el informe de robustez.
- **Andrés:**
  - En la rama `test/coherencia`, escribe `test_coherencia`.
  - Hace la primera pasada de la lista de verificación.
- **Alfredo:** completa `test_metricas` en la rama `test/metricas`.
- **Luigi:** corrige los errores que salgan e integra la consola en `main.cpp`, con Alfredo.
- **Domingo 13:** si todas las pruebas pasan, Luigi marca la versión `v1.0-rc`.

### Del 14 al 20 de diciembre · H2 y H3

- **Manual:**
  - Cada dueño escribe su sección (sección 12).
  - Andrés pone las capturas.
  - Luigi lo arma y lo exporta a PDF.
- **Diapositivas del video:** cada uno hace las de su parte (sección 13), y Alfredo y Luigi las arman.
- **Miguel:** sigue la sección «Instalación» al pie de la letra, anota cada tropiezo y termina el informe de robustez.
- **Todos:**
  - Ponen los comentarios de cabecera en sus archivos y funciones.
  - Hacen sus hojas a mano (sección 11) y las suben a más tardar el sábado 19.
- **Andrés:** hace la regresión final con la lista.
- **Luigi y Andrés:** escriben el guion del video y hacen una grabación de prueba, que Andrés cronometra.
- **Sábado 19 en la noche:** se congela el código. Desde aquí solo se corrigen errores.
- **Domingo 20 · entrega:**
  - Se graba el video, con las diapositivas y la demo (sección 13).
  - Luigi marca la versión `v1.0` y publica el release con el ejecutable, los CSV y el manual.
  - Luigi entrega el link del repositorio y sube el video a Módulo.

### Enero · H4 · defensa del jueves 7

- **Luigi y Alfredo:** repasan las diapositivas del video para usarlas en la defensa.
- **Andrés:** un ensayo cronometrado unos días antes.
- **Todos:** repasan su algoritmo y su parte del código (sección 14).

## 6. Qué hace cada integrante

Cada uno trabaja **solo en sus archivos** (la tabla de dueños está en la sección 9.1) y sube sus commits desde su cuenta, con los comandos de la sección 8.

### Luigi · Director de Orquesta del CPU

**Entregables:**
- `CMakeLists.txt`, `build.sh` y `.gitattributes`.
- `Core/process`, `Core/scheduler` y `Core/algorithms/*`.
- `Utils/file_handler`.
- `main.cpp`, junto con Alfredo.
- En `test_algoritmos`, la prueba del ejemplo de clase, y en `test_csv`, un caso de muestra. Les sirven de modelo a Guillermo y a Miguel.
- Las versiones `v1.0-rc` y `v1.0`.
- Las secciones «Introducción» e «Instalación» del manual, y el manual armado.
- El video, que sube a Módulo; el release y el contacto con el profesor.

**Paso a paso:**
1. Semana del 16 de noviembre, rama `feat/estructura`:
   - Carpetas, CMake, `build.sh` y `.gitattributes`.
   - Los encabezados de la sección 9.2 y un archivo vacío para cada parte, todo compilando.
   - Se fusiona apenas compile y pase las pruebas, para que los demás arranquen.
2. Rama `feat/motor-y-algoritmos`, en `main` desde el domingo 22 de noviembre:
   - `process.cpp` y `scheduler.cpp`, con el motor de la sección 9.3.
   - Los 5 algoritmos (sección 9.4).
   - En `test_algoritmos`, la prueba del ejemplo de clase.
3. Semana del 30 de noviembre, rama `feat/csv`:
   - Carga, validación, guardado y exportación de CSV (sección 9.8), probados con los archivos de Miguel.
   - En `test_csv`, un caso de muestra.
4. Semana del 7 de diciembre: corrige los errores que salgan e integra la consola en `main.cpp`, con Alfredo. El domingo 13, `v1.0-rc`.
5. Semana del 14 de diciembre:
   - Escribe «Introducción» e «Instalación» y arma el manual.
   - Arma las diapositivas con Alfredo y escribe el guion del video.
   - Sus 3 hojas de SRTF.
6. Domingo 20: video, `v1.0`, release y entrega.

**En la defensa explicas:**
- La arquitectura.
- El motor, instante por instante.
- SRTF.
- Por qué una `priority_queue` sirve aunque el restante cambie.

### Alfredo · Concertino de Interfaz y Métricas

**Entregables:**
- `Core/metrics`, con la comparación y la conclusión.
- `UI/results_display` y `UI/interface`.
- `main.cpp`, junto con Luigi.
- `test_metricas`.
- La sección «Guía de uso» del manual.
- Las diapositivas: las arma con Luigi, con las que le pasa cada uno.
- Además, copresenta la demo.

**Paso a paso:**
1. Semana del 16 de noviembre: instalar el entorno y clonar el repo.
2. Semana del 23 de noviembre, rama `feat/metricas`:
   - Las funciones de la sección 9.5.
   - Las primeras pruebas de `test_metricas`, con el ejemplo de clase. Los resultados de prueba se pueden armar a mano, sin esperar al motor.
3. Semana del 30 de noviembre, rama `feat/consola`: `results_display` (sección 9.6) e `interface` (sección 9.7).
4. Semana del 7 de diciembre, rama `test/metricas`: completa `test_metricas`, con la CPU ociosa y un empate armado a propósito.
5. Semana del 14 de diciembre:
   - Escribe la «Guía de uso» con las capturas de Andrés y pone los comentarios de cabecera.
   - Arma las diapositivas con Luigi.
   - Sus 3 hojas de Prioridades con desalojo.
6. Solo si H1 quedó listo a tiempo: la mejora del reporte con gráficos (sección 15).

**En la defensa explicas:**
- Las fórmulas.
- La conclusión y los empates.
- La interfaz.
- Prioridades con desalojo.

### Guillermo · Afinador de Algoritmos

**Entregables:**
- Sus 3 hojas de Round Robin q=2 y la revisión de las 18.
- `docs/calculos/resultados_esperados.md`.
- `tests/test_algoritmos.cpp`, con un caso por configuración.
- `docs/informes/verificacion.md`.
- La sección «Ejemplos prácticos» del manual.

**Paso a paso:**
1. Semana del 23 de noviembre: crear `resultados_esperados.md`, con una tabla por conjunto y algoritmo como esta:

   | Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
   |---|---|---|---|---|---|

   Debajo de cada tabla van los promedios, el throughput y el uso de CPU.
2. Semana del 7 de diciembre, rama `test/algoritmos`:
   - Llenar `resultados_esperados.md` con las 18 configuraciones de la sección 11.
   - En `test_algoritmos.cpp`, escribir un caso por configuración copiando el modelo del ejemplo de clase (sección 10).
   - Correr `./build.sh`. Cada prueba que falla es una diferencia entre un valor esperado y el simulador.
   - Anotar cada diferencia en el informe de verificación, con la configuración, el proceso, el valor esperado y el del simulador.
   - Con el dueño del algoritmo y con Luigi, rehacer el tramo con las reglas de la sección 3 y ver quién se equivocó.
3. Semana del 14 de diciembre:
   - El informe de verificación.
   - «Ejemplos prácticos»: los conjuntos 1 y 3, explicados y con capturas.
   - Sus diapositivas: Round Robin, la verificación y los resultados (sección 13).
   - Sus 3 hojas de RR q=2, con las cuatro reglas de RR de la sección 3.
   - Revisar las hojas de todos con las pruebas de coherencia de la sección 11.

**En la defensa explicas:**
- Round Robin con sus casos de borde.
- Cómo verificamos los resultados: las hojas y `test_algoritmos`.

### Miguel · Guardián de la Partitura

**Entregables:**
- Sus 6 hojas de FCFS y SJF.
- `tests/conjuntos/*.csv`, `tests/invalidos/*.csv` y `tests/validos_raros/*.csv`.
- `tests/CATALOGO_CASOS.md`.
- `tests/test_csv.cpp`.
- `docs/informes/robustez.md`.
- La validación de la sección «Instalación».

**Paso a paso:**
1. Semana del 23 de noviembre, rama `test/csv-archivos`: los CSV de la sección 9.8 y el catálogo, que dice de cada archivo qué prueba y qué debe pasar. Se fusiona temprano, porque Luigi los usa para probar la lectura de CSV.
2. Semana del 7 de diciembre:
   - Cuando `feat/csv` esté en `main`, en la rama `test/csv`: un caso por cada archivo del catálogo en `test_csv.cpp`, copiando el caso de muestra de Luigi, y una prueba que revise que los conjuntos del generador de Andrés coincidan con sus CSV.
   - Probar en el programa cada archivo inválido, y también los errores al escribir a mano: letras, negativos, quantum 0, Enter vacío y Ctrl+D.
   - Anotar cada fallo en el informe de robustez.
3. Semana del 14 de diciembre:
   - Seguir paso a paso la «Instalación» del manual en su Ubuntu y anotar cada tropiezo.
   - Terminar el informe de robustez.
   - Sus diapositivas: las reglas de simulación, FCFS y SJF, y la validación de entradas (sección 13).
   - Sus 6 hojas de FCFS y SJF.

**En la defensa explicas:**
- FCFS y SJF.
- La validación de entradas, con la demo de un CSV malo y `test_csv`.

### Andrés · Crítico de Ensayos

**Entregables:**
- Sus 3 hojas de Prioridades sin desalojo.
- `Utils/process_generator`: los conjuntos predefinidos y los aleatorios (sección 9.9).
- `tests/test_coherencia.cpp` (sección 10).
- `docs/informes/lista_de_verificacion.md` y `docs/informes/usabilidad_y_regresion.md`.
- Las capturas.
- La sección «Solución de problemas».
- Los cronometrajes.

**Paso a paso:**
1. Semana del 23 de noviembre:
   - La lista de verificación. Tiene que cubrir:
     - cada opción del menú;
     - cada algoritmo;
     - cada mensaje de error;
     - los colores encendidos y apagados;
     - una terminal angosta;
     - salir y volver a entrar.
   - Rama `feat/generador`: `conjuntoPredefinido`, `ejemploDeClase` y `generarAleatorios`.
2. Semana del 7 de diciembre, cuando el generador esté en `main`:
   - Rama `test/coherencia`: `test_coherencia.cpp`, con las reglas de la sección 10.
   - La primera pasada de la lista, anotando cada fallo en el informe de usabilidad y regresión.
3. Semana del 14 de diciembre:
   - Las capturas de la sección 12.
   - «Solución de problemas».
   - La regresión final, que es repetir la lista completa después de los últimos cambios.
   - Sus diapositivas: Prioridades sin desalojo, las pruebas y las lecciones aprendidas (sección 13).
   - Cronometrar la grabación de prueba del video.
   - Sus 3 hojas de Prioridades sin desalojo.
4. En enero, cronometrar el ensayo de la defensa.

**En la defensa explicas:**
- Prioridades sin desalojo.
- La inanición.
- Cómo probamos la aplicación: la lista y `test_coherencia`.

## 7. Preparar la computadora

**En Windows**, abrir PowerShell y correr:

```powershell
wsl --install -d Ubuntu-24.04
```

- Pide crear un usuario y una contraseña de Linux.
  - El usuario va en minúsculas y sin espacios, por ejemplo `luigi`. Con mayúsculas sale «Invalid username».
  - La contraseña es nueva y solo vale para Ubuntu; no es la de Windows. No se ve al escribirla, y es normal. Si las dos no coinciden, se responde `y` y se repite.
- Al terminar, esa misma ventana ya es Ubuntu.
- Si pide reiniciar, se reinicia y se abre «Ubuntu 24.04» desde el menú Inicio.

**¿Estoy en Windows o en Ubuntu?** Mira cómo empieza la línea:
- `PS C:\Users\...>` es PowerShell, en Windows. Ahí funcionan los comandos que empiezan con `wsl`.
- `usuario@nombre-de-la-pc:~$` es Ubuntu. Ahí `wsl` no existe y van los comandos de Linux.
- Desde PowerShell se entra a Ubuntu con `wsl -d Ubuntu-24.04`, y se sale con `exit`.

**Antes de clonar**, aceptar la invitación al repo en https://github.com/ljravelli23/linuc-pajaro-amarillo/invitations (también llega por correo).

**Dentro de Ubuntu:**

```bash
sudo apt update && sudo apt install -y build-essential cmake git libgtest-dev gh
gh auth login                  # GitHub.com, HTTPS y entrar con el navegador
gh repo clone ljravelli23/linuc-pajaro-amarillo
cd linuc-pajaro-amarillo
git config user.name "Tu nombre"
git config user.email "TU_DIRECCION@users.noreply.github.com"
./build.sh                     # funciona cuando la estructura esté en main
```

- `sudo` pide la contraseña de Linux.
- En `gh auth login`, si no se abre el navegador, se abre https://github.com/login/device en Windows y se escribe el código que muestra la terminal.
- **Correo privado:**
  - En GitHub, entrar a Settings → Emails.
  - Activar «Keep my email addresses private» y también «Block command line pushes that expose my email».
  - Copiar la dirección que termina en `@users.noreply.github.com` y usarla en el `git config` de arriba.
  - Así tu correo real no queda público en los commits.
- **Dónde trabajar:**
  - Dentro de Ubuntu (`~/linuc-pajaro-amarillo`), no en `/mnt/c/...`. Es más rápido y da menos problemas.
  - Los archivos de Windows se ven desde Ubuntu en `/mnt/c/Users/<usuario>/...`.
  - Para editar sirve cualquier editor. Con VS Code y su extensión WSL, `code .` abre la carpeta desde Ubuntu.
- Si alguien tiene Mac, que le avise a Luigi.
- Si alguien no puede instalar Ubuntu, igual hace su parte: instala Git para Windows y usa en PowerShell los comandos de la sección 8, menos `./build.sh`. Luigi compila, prueba y fusiona su rama.

## 8. Git y GitHub

### Reglas

- Nadie hace commits directo en `main`. Cada uno trabaja en su rama, la sube y la fusiona en `main` cuando `./build.sh` compila y pasan todas las pruebas.
- Cada uno hace sus ramas y sus commits desde su propia cuenta. Así queda registrado lo que aportó cada quien.
- Cada uno toca solo sus archivos (sección 9.1). Si necesitas cambiar uno ajeno, avísale a su dueño.
- Una rama por tarea, con nombre `tipo/tema`. Los tipos son `feat/`, `test/`, `docs/` y `fix/`.
- Commits pequeños y frecuentes: uno cada vez que algo funcione, no uno gigante al final.
- Los mensajes van en español y en imperativo, como «Agrega SRTF» o «Corrige el empate de SJF».
- Nada de datos personales (C.I., correos, teléfonos) en archivos, fotos, capturas ni commits.

### Comandos, paso a paso

Se escriben en Ubuntu, dentro de la carpeta del repo (`cd ~/linuc-pajaro-amarillo`). El ejemplo usa la rama y el archivo de Guillermo; cada uno pone los suyos.

```bash
# 1. Antes de empezar una tarea: traer lo último de main y crear tu rama
git switch main
git pull
git switch -c test/algoritmos

# 2. Trabajar y probar
./build.sh

# 3. Guardar un avance (se repite cada vez que algo funcione)
git status                          # muestra qué archivos cambiaste
git add tests/test_algoritmos.cpp   # solo tus archivos
git commit -m "Agrega las pruebas de FCFS del conjunto 1"

# 4. Subir la rama (la primera vez con -u; después basta con git push)
git push -u origin test/algoritmos

# 5. Fusionar tu rama en main, cuando ./build.sh pase en tu rama
git switch main
git pull                                   # trae lo último de main
git merge --no-ff test/algoritmos          # une tu rama con main
./build.sh                                 # compila y corre todas las pruebas otra vez
git push                                   # sube main
git push origin --delete test/algoritmos   # borra la rama en GitHub
git branch -d test/algoritmos              # y en tu computadora

# 6. Avisar en el grupo que tu rama ya está en main
```

**Solo Luigi** (marcar versiones):

```bash
git switch main
git pull
git tag -a v1.0-rc -m "Versión candidata"
git push origin v1.0-rc
```

**Si algo sale mal:**

| Mensaje o situación | Qué hacer |
|---|---|
| `Author identity unknown` | Falta el `git config` de la sección 7 |
| `git push` pide usuario y contraseña | Falta `gh auth login` |
| `rejected` y `fetch first` al subir `main` | Alguien fusionó antes que tú. Deshaz tu fusión con `git reset --hard origin/main` y repite el paso 5 |
| Hiciste cambios estando en `main` | `git switch -c tu-rama` se los lleva a una rama nueva, sin perderlos |
| `CONFLICT` al fusionar | Corre `git merge --abort` y avísale a Luigi |
| `./build.sh` falla después de fusionar | No subas `main`. Deshaz la fusión con `git reset --hard origin/main`, corrige en tu rama y repite el paso 5 |

### Ramas

| Rama | Dueño | Contenido | Cuándo |
|---|---|---|---|
| `docs/plan-de-accion` | Luigi | Este plan | 14 y 15 nov, y 10 dic |
| `feat/estructura` | Luigi | Carpetas, CMake, `build.sh`, encabezados y un archivo vacío por parte | semana del 16 nov |
| `feat/motor-y-algoritmos` | Luigi | Proceso, motor, los 5 algoritmos y la prueba del ejemplo de clase | semana del 16 nov (en `main` el 22) |
| `feat/csv` | Luigi | Leer, validar, guardar y exportar CSV | semana del 30 nov |
| `feat/metricas` | Alfredo | Métricas, comparación, conclusión y las primeras pruebas de `test_metricas` | semana del 23 nov |
| `feat/consola` | Alfredo | Menús, tablas, Gantt, barras y colores | semana del 30 nov |
| `test/metricas` | Alfredo | `test_metricas` completo | semana del 7 dic |
| `test/csv-archivos` | Miguel | CSV válidos e inválidos y el catálogo | semana del 23 nov |
| `test/csv` | Miguel | `test_csv` | semana del 7 dic |
| `feat/generador` | Andrés | Conjuntos predefinidos y aleatorios | semana del 23 nov |
| `test/coherencia` | Andrés | `test_coherencia` | semana del 7 dic |
| `test/algoritmos` | Guillermo | `test_algoritmos`, con un caso por configuración, y `resultados_esperados.md` lleno | semana del 7 dic |
| `docs/calculos-a-mano` | Guillermo | La plantilla de `resultados_esperados.md` | semana del 23 nov |
| `docs/hojas-<algoritmo>`, como `docs/hojas-srtf` | Cada uno, la suya | El PDF de sus hojas a mano | semana del 14 dic |
| `docs/informes` | Guillermo, Miguel y Andrés, cada uno con su archivo | Verificación, robustez, lista de verificación y usabilidad | semanas del 7 y del 14 dic |
| `docs/manual` | Luigi, que lo arma | Manual en PDF | semana del 14 dic |
| `fix/<tema>` | Quien corrija | El arreglo de un error | cuando haga falta |
| `feat/reporte-html` | Alfredo | Mejora opcional (sección 15) | solo si sobra tiempo |

### Errores encontrados

- Cada error se anota en el informe de quien lo encontró (`docs/informes/`).
- Prefijos: `[Verificación]`, `[Robustez]`, `[Usabilidad]` o `[Error]`.
- Ejemplo, con datos inventados: `[Verificación] C2 · RR q=2 · P3: TF esperado 21, simulador 19`.
- El arreglo va en una rama `fix/<tema>`, y su commit dice qué error corrige.

### Revisión de cada cambio

- Antes de subir su rama, cada uno corre `./build.sh`, que compila y corre todas las pruebas. Si algo sale en rojo, no se sube.
- Quien fusiona lo corre otra vez después de la fusión, antes de subir `main`.

### Versiones

- `v1.0-rc` el domingo 13 de diciembre, si todo funciona.
- `v1.0` el domingo 20: es lo que se entrega.
- Después del 20 no se toca `main` hasta la defensa.

## 9. Arquitectura: carpetas, archivos y funciones

Los archivos llevan los nombres del anteproyecto. Las clases y funciones van en español, para poder explicarlas en la defensa.

### 9.1 Carpetas

```
linuc-pajaro-amarillo/
├── CMakeLists.txt                  compila la biblioteca, el programa y las pruebas
├── build.sh                        ./build.sh compila y corre las pruebas
├── main.cpp                        arranque del programa
├── .gitattributes                  fuerza saltos de línea LF (si no, build.sh falla en Ubuntu)
├── Core/
│   ├── process.h/.cpp              el proceso y sus estados
│   ├── scheduler.h/.cpp            clase base Planificador y motor de simulación
│   ├── algorithms/
│   │   ├── fcfs.h/.cpp
│   │   ├── sjf.h/.cpp
│   │   ├── srtf.h/.cpp
│   │   ├── round_robin.h/.cpp
│   │   └── priority.h/.cpp
│   └── metrics.h/.cpp              métricas, comparación y conclusión
├── UI/
│   ├── interface.h/.cpp            menús de la consola
│   └── results_display.h/.cpp      bitácora, tablas, Gantt, barras y colores
├── Utils/
│   ├── file_handler.h/.cpp         leer, validar, guardar y exportar CSV
│   └── process_generator.h/.cpp    conjuntos predefinidos y aleatorios
├── tests/
│   ├── conjuntos/                  CSV válidos: conjuntos 1 a 3, ejemplo de clase y extremos
│   ├── invalidos/                  CSV con errores a propósito
│   ├── validos_raros/              CSV válidos con formato raro (;, BOM, saltos de Windows)
│   ├── CATALOGO_CASOS.md           qué prueba cada archivo y qué debe pasar
│   ├── util_pruebas.h              ayudas para las pruebas: procesos(), inicio(), fin() y ruta()
│   ├── test_algoritmos.cpp
│   ├── test_coherencia.cpp
│   ├── test_metricas.cpp
│   └── test_csv.cpp
└── docs/
    ├── PLAN_DE_ACCION.md           este documento
    ├── anteproyecto/
    ├── calculos/                   las 18 hojas y resultados_esperados.md
    ├── informes/                   verificación, robustez, lista de verificación y usabilidad
    └── manual/                     Manual_de_usuario.pdf
```

**Dueños de los archivos.** Cada uno toca solo los suyos.

| Archivos | Dueño |
|---|---|
| `CMakeLists.txt`, `build.sh`, `.gitattributes` y `tests/util_pruebas.h` | Luigi |
| `Core/process`, `Core/scheduler`, `Core/algorithms/` y `Utils/file_handler` | Luigi |
| `main.cpp` | Luigi y Alfredo |
| `Core/metrics`, `UI/` y `tests/test_metricas.cpp` | Alfredo |
| `tests/test_algoritmos.cpp` y `docs/calculos/resultados_esperados.md` | Guillermo. La prueba del ejemplo de clase la deja Luigi |
| `tests/conjuntos/`, `tests/invalidos/`, `tests/validos_raros/`, `tests/CATALOGO_CASOS.md` y `tests/test_csv.cpp` | Miguel. El caso de muestra lo deja Luigi |
| `Utils/process_generator` y `tests/test_coherencia.cpp` | Andrés |
| `docs/informes/` | Guillermo, Miguel y Andrés, cada uno con su archivo |
| Las hojas en `docs/calculos/` | Cada uno, la suya |

### 9.2 Contrato de datos

Estos encabezados se suben primero, para que todos programen contra lo mismo. Algún detalle puede cambiar; la idea, no.

```cpp
// Core/process.h
enum class Estado { Nuevo, Listo, Ejecutando, Terminado };

struct Proceso {
    std::string id;           // "P1"; único
    int llegada   = 0;        // >= 0
    int rafaga    = 1;        // >= 1
    int prioridad = 0;        // >= 0; número menor = más prioridad
    // Lo llena el motor durante la simulación:
    int restante  = 0;        // lo que le falta de ráfaga
    int inicio    = -1;       // primer instante en la CPU (-1 = todavía no)
    int fin       = -1;       // TF (-1 = no ha terminado)
    Estado estado = Estado::Nuevo;
};

bool idMenor(const std::string& a, const std::string& b);  // "P2" va antes que "P10"
std::string textoEstado(Estado e);

// Core/scheduler.h
struct Bloque { int desde; int hasta; std::string id; };   // id vacío = CPU ociosa
struct Evento { int t; std::string texto; };                // una línea de la bitácora

struct ResultadoSimulacion {
    std::string algoritmo;            // por ejemplo "Round Robin (q=2)"
    std::vector<Proceso> procesos;    // con inicio, fin y estado final
    std::vector<Bloque> gantt;
    std::vector<Evento> bitacora;
    int tiempoTotal  = 0;             // último TF, contado desde t = 0
    int tiempoOcioso = 0;
};

class Planificador {
public:
    virtual ~Planificador() = default;
    ResultadoSimulacion simular(std::vector<Proceso> procesos);  // el motor, igual para todos
    virtual std::string nombre() const = 0;
protected:
    // Lo que cada algoritmo define:
    virtual void agregarListo(int i) = 0;          // el proceso i entra a la cola de listos
    virtual bool hayListos() const = 0;
    virtual int  sacarSiguiente() = 0;             // elige y saca al siguiente
    virtual std::vector<int> verCola() const = 0;  // la cola en orden, para la bitácora
    virtual bool debeDesalojar(int enCpu) const { return false; }
    virtual int  quantum() const { return 0; }     // 0 = sin quantum
    std::vector<Proceso> p_;                       // los procesos de la simulación en curso
};

enum class Algoritmo { FCFS, SJF, SRTF, RoundRobin, PrioridadSinDesalojo, PrioridadConDesalojo };
std::unique_ptr<Planificador> crearPlanificador(Algoritmo a, int quantum = 0);
```

### 9.3 El motor paso a paso (`Planificador::simular`)

1. Copia los procesos, les pone `restante = ráfaga` y el estado Nuevo, y los ordena por (llegada, ID) con `std::sort`.
2. Repite en cada instante t = 0, 1, 2…, mientras falte alguno por terminar:
   1. **Llegadas:** los que llegan en t pasan a Listo y entran a la cola, en orden de ID.
   2. **Si hay alguien en la CPU:**
      - **Round Robin:** si ya usó *q* unidades y hay alguien en la cola, vuelve al final, detrás de los que acaban de llegar, y pasa a Listo. Si la cola está vacía, sigue con un quantum nuevo.
      - **SRTF y Prioridades con desalojo:** si `debeDesalojar()` dice que sí, vuelve a la cola y pasa a Listo.
   3. **Si la CPU está libre y hay alguien en la cola:**
      - `sacarSiguiente()` lo elige y pasa a Ejecutando.
      - Si es su primera vez en la CPU, `inicio = t`.
   4. **Gantt:** si la CPU tiene a alguien, se alarga su bloque o se abre uno nuevo. Si no, se abre un bloque «ociosa».
   5. **Ejecución:** corre una unidad y `restante` baja en 1. Si llega a 0, `fin = t + 1` y pasa a Terminado.
   6. **Bitácora:** se anota cada evento con su instante y cómo quedó la cola.
3. Devuelve un `ResultadoSimulacion` con:
   - los procesos, con su inicio y su fin;
   - el Gantt;
   - la bitácora;
   - el tiempo total y el tiempo ocioso.

### 9.4 Los algoritmos (`Core/algorithms/`)

| Algoritmo | Clase | Cola de listos | Cuál sale | ¿Desaloja? |
|---|---|---|---|---|
| FCFS | `FCFS` | `std::deque` | El primero de la cola | No |
| SJF | `SJF` | `std::priority_queue` por (ráfaga, llegada, ID) | El de menor ráfaga | No |
| SRTF | `SRTF` | `std::priority_queue` por (restante, llegada, ID) | El de menor restante | Sí, si el mejor de la cola tiene **menos** restante que el de la CPU |
| Round Robin | `RoundRobin(q)` | `std::deque` | El primero de la cola | Al vencer el quantum, si hay alguien en la cola |
| Prioridades | `Prioridades(conDesalojo)` | `std::priority_queue` por (prioridad, llegada, ID) | El de mejor prioridad | Solo con desalojo, y si es **estrictamente** mejor |

**¿Por qué sirve la `priority_queue` en SRTF si el restante cambia?**
- Solo le baja el restante al que está en la CPU, y ese no está en la cola.
- Cuando lo desalojan, entra a la cola con su restante nuevo.
- Los que esperan no cambian, así que el orden de la cola sigue siendo válido.

`crearPlanificador(algoritmo, quantum)` arma el objeto correcto. La consola y la comparación lo usan para no repetir código.

### 9.5 Métricas y conclusión (`Core/metrics`)

```cpp
struct MetricasProceso { std::string id; int llegada, rafaga, prioridad, inicio, fin, retorno, espera, respuesta; };
struct MetricasSistema {
    int n = 0, tiempoTotal = 0, tiempoOcupado = 0, sumaEspera = 0;
    double retornoPromedio = 0, esperaPromedio = 0, respuestaPromedio = 0;
    double usoCpu = 0;        // porcentaje
    double throughput = 0;    // procesos por unidad de tiempo
};
struct FilaComparacion { std::string algoritmo; MetricasSistema m; };
struct Conclusion { std::vector<std::string> mejores; double espera = 0; std::string texto; };
```

| Función | Qué hace | Cómo |
|---|---|---|
| `calcularPorProceso` | TF, TTR, TE y TR de cada proceso | Fórmulas de la sección 3, con el `inicio` y el `fin` que dejó el motor |
| `calcularSistema` | Promedios, throughput y uso de CPU | Sumas ÷ n. El tiempo total es el último TF y el tiempo ocupado es la suma de las ráfagas |
| `compararTodos` | Corre las 8 configuraciones con los mismos procesos | FCFS, SJF, SRTF, RR con q=2, q=4 y q=6, y Prioridades sin y con desalojo |
| `elegirMejor` | Elige la menor espera promedio y nombra a todos los empatados | Compara la **suma entera** de esperas (n es el mismo), así no hay errores de redondeo |

### 9.6 Pantallas de resultados (`UI/results_display`)

| Función | Qué muestra |
|---|---|
| `mostrarBitacora` | Una línea por instante con los eventos y la cola, con lo que le falta a cada proceso, como en clase |
| `mostrarGantt` | Bloques con el ID y un color por proceso, «ociosa» en gris y los tiempos debajo. Si el tiempo total es largo, se escala |
| `mostrarTablaProcesos` | Proceso, llegada, ráfaga, prioridad, inicio, TF, TTR, TE y TR |
| `mostrarResumen` | Promedios con 2 decimales, throughput y uso de CPU |
| `mostrarComparacion` | La tabla de las 8 configuraciones, con el mejor marcado |
| `mostrarBarras` | Barras horizontales de espera, retorno o respuesta promedio |
| `mostrarConclusion` | El texto final. Si hay empate, nombra a todos |

Los colores son códigos ANSI. Para terminales que no los muestran bien hay dos opciones:
- `--sin-color` los apaga.
- `--ascii` hace que las barras usen `#`.

### 9.7 La consola (`UI/interface`)

| Función | Qué hace |
|---|---|
| `ejecutar` | El bucle del menú principal. Si se le pasa un CSV al arrancar, lo carga |
| `menuCargar` | Abre un CSV, carga los conjuntos 1, 2 o 3 o el ejemplo de clase, o genera procesos aleatorios con una semilla |
| `menuProcesos` | Ver, agregar, editar, borrar y vaciar procesos, con la misma validación que el CSV |
| `menuSimular` | Elegir el algoritmo; luego muestra la bitácora (opcional), el Gantt, la tabla y el resumen. Ver la nota de abajo |
| `menuComparar` | Corre todo y muestra la tabla, las barras y la conclusión |
| `menuExportar` | Guarda en CSV el último resultado o la comparación |
| `menuOpciones` | Colores y modo ASCII |
| `mostrarAyuda` | Las reglas, las fórmulas y el formato del CSV |
| `leerEntero` y `leerTexto` | Leen del teclado sin que nada tumbe el programa: letras, Enter vacío, valores fuera de rango o Ctrl+D |

Nota sobre `menuSimular`:
- Si el algoritmo es Round Robin, pide el quantum: 2, 4, 6 u otro.
- Si es Prioridades, pregunta si va con o sin desalojo.

**Maquetas.** Usan el ejemplo de clase y la versión final puede variar.

**Menú principal**

```
 ==============================================================
   LinUC Pájaro Amarillo · Simulador de planificación de CPU
 ==============================================================
   Procesos cargados: 4 (ejemplo de clase)

   1) Cargar procesos
   2) Ver y editar procesos
   3) Simular un algoritmo
   4) Comparar todos los algoritmos
   5) Exportar resultados a CSV
   6) Opciones (colores)
   7) Ayuda
   0) Salir

   Elige una opción: _
```

**Bitácora (opcional, como en clase)**

```
 Bitácora · SRTF (SJF expropiativo)
 t=0   llega P1 · P1 entra a la CPU · Cola: —
 t=2   llega P2 · P2 desaloja a P1 (ráfaga 4 < le quedan 5) · Cola: P1(5)
 t=4   llega P3 · P3 desaloja a P2 (ráfaga 1 < le quedan 2) · Cola: P2(2), P1(5)
 t=5   termina P3 · llega P4 · P2 entra a la CPU · Cola: P4(4), P1(5)
 t=7   termina P2 · P4 entra a la CPU · Cola: P1(5)
 t=11  termina P4 · P1 entra a la CPU · Cola: —
 t=16  termina P1
```

**Gantt (en la terminal, cada proceso con su color)**

```
 Diagrama de Gantt · SRTF (SJF expropiativo)
 ┌────┬────┬──┬────┬────────┬──────────┐
 │ P1 │ P2 │P3│ P2 │   P4   │    P1    │
 └────┴────┴──┴────┴────────┴──────────┘
 0    2    4  5    7        11         16
```

**Tabla por proceso y resumen**

```
 Proceso  Llegada Ráfaga Prioridad Inicio   TF   TTR    TE    TR
 P1             0      7         1      0   16    16     9     0
 P2             2      4         1      2    7     5     1     0
 P3             4      1         1      4    5     1     0     0
 P4             5      4         1      7   11     6     2     2
 Promedio                                       7.00  3.00  0.50
 Throughput: 4 procesos / 16 u.t. = 0.25 por u.t. (25 %)
 Uso de CPU: 16 / 16 u.t. = 100.00 %
```

**Comparación, barras y conclusión**

```
 Algoritmo                 TTR prom.  TE prom.  TR prom.  Uso CPU  Throughput
 FCFS                           8.75      4.75      4.75  100.00 %   0.25
 SJF                            8.00      4.00      4.00  100.00 %   0.25
 SRTF (SJF expropiativo)        7.00      3.00      0.50  100.00 %   0.25  <- mejor
 Round Robin q=2                9.00      5.00      1.50  100.00 %   0.25
 Round Robin q=4                8.50      4.50      3.25  100.00 %   0.25
 Round Robin q=6               10.25      6.25      4.00  100.00 %   0.25
 Prioridades sin desalojo       8.75      4.75      4.75  100.00 %   0.25
 Prioridades con desalojo       8.75      4.75      4.75  100.00 %   0.25

 Tiempo de espera promedio (menor es mejor)
 FCFS                      ███████████████████ 4.75
 SJF                       ████████████████ 4.00
 SRTF (SJF expropiativo)   ████████████ 3.00  <- mejor
 Round Robin q=2           ████████████████████ 5.00
 Round Robin q=4           ██████████████████ 4.50
 Round Robin q=6           █████████████████████████ 6.25
 Prioridades sin desalojo  ███████████████████ 4.75
 Prioridades con desalojo  ███████████████████ 4.75

 Conclusión: para este conjunto, el mejor es SRTF (SJF expropiativo), con 3.00 u.t. de espera promedio.
```

Si hay empate, la conclusión nombra a todos. Por ejemplo: «Empate: A y B tienen la misma espera promedio; los dos son los mejores para este conjunto».

### 9.8 CSV y validación (`Utils/file_handler`)

```
id,llegada,rafaga,prioridad
P1,0,8,3
P2,1,4,1
```

- **También se aceptan:**
  - coma o punto y coma como separador (Excel en español guarda con `;`);
  - saltos de línea de Windows;
  - el BOM de UTF-8;
  - espacios alrededor de los valores;
  - líneas vacías.
- **Si hay errores:**
  - se muestran **todos**, con su número de línea;
  - no se carga nada;
  - los procesos que ya estaban se quedan.

| Función | Qué hace |
|---|---|
| `cargarCSV` | Lee y valida el archivo. Devuelve los procesos o la lista de errores |
| `validarProceso` | Aplica las mismas reglas a un proceso escrito a mano |
| `guardarCSV` | Guarda los procesos actuales |
| `exportarResultados` y `exportarComparacion` | Guardan los resultados en CSV |

Lo que devuelve `cargarCSV`:

```cpp
struct ErrorCSV { int linea; std::string mensaje; };   // linea 0 = el archivo completo
struct ResultadoCarga {
    std::vector<Proceso> procesos;    // vacío si hubo errores
    std::vector<ErrorCSV> errores;    // todos, en orden de línea
    bool ok() const { return errores.empty(); }
};
```

**Catálogo inicial de errores.** Miguel lo completa en `tests/CATALOGO_CASOS.md`.

| Caso | Ejemplo | Mensaje |
|---|---|---|
| No existe | `datos.csv` | No se encontró el archivo «datos.csv». |
| Vacío | — | El archivo está vacío. |
| Encabezado incorrecto | `id,llegada,rafaga` | La línea 1 debe ser: id,llegada,rafaga,prioridad |
| Faltan o sobran valores | `P1,0,8` | Línea 2: se esperaban 4 valores y hay 3. |
| Texto o decimal | `P1,0,abc,3` | Línea 2: la ráfaga de P1 debe ser un número entero (llegó «abc»). |
| Llegada negativa | `P1,-1,8,3` | Línea 2: la llegada de P1 no puede ser negativa. |
| Ráfaga 0 o negativa | `P1,0,0,3` | Línea 2: la ráfaga de P1 debe ser mayor que 0. |
| Prioridad negativa | `P1,0,8,-2` | Línea 2: la prioridad de P1 no puede ser negativa. |
| Sin ID | `,0,8,3` | Línea 2: falta el ID del proceso. |
| ID repetido | `P1` dos veces | Línea 4: el ID P1 está repetido (ya está en la línea 2). |
| Solo el encabezado | — | El archivo no tiene procesos. |
| Quantum 0 (en el menú) | `0` | El quantum debe ser un entero mayor que 0. |

**Archivos de Miguel:**
- `tests/conjuntos/`:
  - `conjunto1.csv`, `conjunto2.csv`, `conjunto3.csv` y `ejemplo_clase.csv`;
  - casos extremos: todos llegan en 0, CPU ociosa al inicio, un solo proceso y ráfagas iguales.
- `tests/invalidos/`: un archivo por cada fila del catálogo.
- `tests/validos_raros/`: separador `;`, saltos de Windows, BOM, espacios y líneas vacías.

### 9.9 Conjuntos y aleatorios (`Utils/process_generator`)

| Función | Qué hace |
|---|---|
| `conjuntoPredefinido(n)` | Devuelve los conjuntos 1, 2 y 3 de la sección 4. La prueba de Miguel revisa que coincidan con sus CSV |
| `ejemploDeClase()` | Devuelve el ejemplo de SJF expropiativo de clase |
| `generarAleatorios(cantidad, semilla, …)` | Genera procesos al azar con `std::mt19937`. La misma semilla da los mismos procesos, así un caso se puede repetir |

### 9.10 Arranque y compilación

- **`main.cpp`:**
  - Lee las opciones `--sin-color` y `--ascii`, y opcionalmente un CSV, y arranca la consola.
  - Ejemplo: `./build/linuc tests/conjuntos/conjunto1.csv`.
- **`CMakeLists.txt`:** compila en C++17 con `-Wall -Wextra -Wpedantic`. Arma tres cosas:
  - la biblioteca `linuc_core`, con Core y Utils;
  - el programa `linuc`;
  - las pruebas `pruebas`, con GoogleTest y `ctest`.
- **`build.sh`:** compila en Release y corre las pruebas.
  - `./build.sh debug` compila con símbolos de depuración.
  - `./build.sh --sin-pruebas` compila sin correr las pruebas.
- **Comentarios de cabecera:** cada archivo empieza con uno y cada función pública lleva el suyo. Cada uno pone su nombre en `@author`.

  ```cpp
  /**
   * @file srtf.cpp
   * @brief SRTF (SJF expropiativo): desaloja si llega uno con menos ráfaga
   *        que lo que le queda al que está en la CPU.
   * @author Luigi Ravelli
   * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
   */
  ```

## 10. Pruebas automáticas

Se hacen con GoogleTest y corren cada vez que se ejecuta `./build.sh` (sección 8). Cada archivo tiene su dueño:

| Archivo | Qué prueba | De dónde salen los valores esperados | Quién |
|---|---|---|---|
| `test_algoritmos.cpp` | El inicio y el TF de cada proceso en las 18 configuraciones de las hojas (6 en cada conjunto), más el ejemplo de clase | De `resultados_esperados.md` y del ejemplo de clase | Guillermo. Luigi deja el modelo con el ejemplo de clase |
| `test_coherencia.cpp` | Las reglas de abajo, con las 8 configuraciones, en los 3 conjuntos, el ejemplo de clase y 200 conjuntos al azar con semillas fijas | De las propias reglas | Andrés |
| `test_metricas.cpp` | Las fórmulas, los 2 decimales, la CPU ociosa y los empates | Del ejemplo de clase y de casos pequeños hechos a mano | Alfredo |
| `test_csv.cpp` | Que cada archivo inválido dé su mensaje, que los válidos raros carguen, que guardar y volver a cargar dé lo mismo y que los conjuntos del generador coincidan con los CSV | Del catálogo de Miguel | Miguel. Luigi deja un caso de muestra |

Round Robin con q=4 y q=6 no tiene hojas a mano. Lo cubre `test_coherencia`.

**Modelo de `test_algoritmos`.** Guillermo copia este bloque por cada configuración y cambia el nombre, los procesos y los valores:

```cpp
// Ejemplo de clase, SJF expropiativo (SRTF). En clase dio TF 16, 7, 5 y 11.
TEST(SRTF, EjemploDeClase) {
    auto r = crearPlanificador(Algoritmo::SRTF)->simular(
        procesos({{"P1", 0, 7, 1}, {"P2", 2, 4, 1}, {"P3", 4, 1, 1}, {"P4", 5, 4, 1}}));
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 16);
    EXPECT_EQ(inicio(r, "P2"), 2);   EXPECT_EQ(fin(r, "P2"), 7);
    EXPECT_EQ(inicio(r, "P3"), 4);   EXPECT_EQ(fin(r, "P3"), 5);
    EXPECT_EQ(inicio(r, "P4"), 7);   EXPECT_EQ(fin(r, "P4"), 11);
}
```

- `procesos()`, `inicio()`, `fin()` y `ruta()` son ayudas que trae `tests/util_pruebas.h`.
- Con el inicio y el TF salen todas las métricas de cada configuración.

**Reglas que revisa `test_coherencia`:**
- Todos los procesos terminan y ninguno empieza antes de llegar.
- Los bloques de cada proceso en el Gantt suman su ráfaga.
- Los bloques del Gantt van seguidos, sin pisarse ni dejar huecos, desde 0 hasta el tiempo total.
- La CPU nunca está ociosa si hay alguien en la cola.
- El último TF es igual a la suma de las ráfagas más el tiempo ocioso.
- En cada proceso, TTR = TE + ráfaga y TR ≤ TE.
- En FCFS, SJF y Prioridades sin desalojo, cada proceso corre de un tirón (un solo bloque), así que TR = TE.
- La misma semilla da los mismos procesos.

Además hay tres revisiones a mano, y cada una deja su informe en `docs/informes/`:
- la de robustez, de Miguel;
- la de usabilidad y regresión, de Andrés;
- la de verificación, de Guillermo.

## 11. Cálculo a mano: las 18 hojas

Se hacen en la última semana, la del 14 de diciembre, y se suben a más tardar el sábado 19.

| Integrante | Algoritmo (en los conjuntos 1, 2 y 3) | Hojas |
|---|---|---|
| Miguel | FCFS y SJF | 6 |
| Guillermo | Round Robin q=2, y además revisa todas | 3 |
| Andrés | Prioridades sin desalojo | 3 |
| Alfredo | Prioridades con desalojo | 3 |
| Luigi | SRTF | 3 |

**Cada hoja lleva, como en clase:**
1. Los datos del conjunto.
2. La bitácora por instante, con la cola y lo que le falta a cada proceso. Por ejemplo: «t=2: llega P2 · Cola: P1(5), P2(4)».
3. El diagrama de Gantt con los tiempos.
4. El reporte:
   - por proceso: 1.ª vez en la CPU, TF, TTR, TE y TR;
   - los promedios con 2 decimales;
   - el throughput y el uso de CPU.
5. Tu nombre, sin C.I.

**Antes de entregar, haz las pruebas de coherencia:**
- Los bloques de cada proceso en el Gantt suman su ráfaga.
- El último TF es igual a la suma de las ráfagas más el tiempo ocioso.
- En cada proceso, TTR = TE + ráfaga.
- TR es menor o igual que TE.
- En FCFS, SJF y Prioridades sin desalojo, TR = TE.

**Cómo se sube:**
- Se escanea con CamScanner, en un PDF por algoritmo: `FCFS_y_SJF.pdf`, `RR_q2.pdf`, `Prioridades_sin_desalojo.pdf`, `Prioridades_con_desalojo.pdf` y `SRTF.pdf`.
- Cada uno lo copia a `docs/calculos/` y lo sube en su propia rama, como `docs/hojas-srtf` (sección 8). Desde Ubuntu, los archivos de Windows están en `/mnt/c/Users/<usuario>/...`.

**Reglas de juego:**
- Las dudas sobre las reglas se resuelven con la sección 3.
- **Plazo:** sábado 19 de diciembre.

## 12. Manual de usuario

Son de 7 a 8 páginas, en PDF.

| Sección | Contenido | Quién | Páginas |
|---|---|---|---|
| Portada e índice | Título, equipo y versión, **sin C.I.** | Luigi | 0,5 |
| 1. Introducción | Qué es, algoritmos, métricas y alcance | Luigi | 1 |
| 2. Instalación paso a paso | WSL y Ubuntu, herramientas, clonar y compilar, con capturas | Luigi; Miguel la valida | 1,5 |
| 3. Guía de uso | Cada menú, el formato del CSV y cómo leer los resultados | Alfredo | 2 |
| 4. Ejemplos prácticos | Los conjuntos 1 y 3 paso a paso, con capturas | Guillermo | 2 |
| 5. Solución de problemas | Errores comunes y qué hacer | Andrés | 1 |

- **Cómo se escribe:** en un documento compartido (Google Docs o Word). Después se exporta a PDF y queda en `docs/manual/Manual_de_usuario.pdf`.
- **Capturas (Andrés):**
  - la compilación, con las pruebas en verde;
  - el menú principal;
  - una carga de CSV correcta y otra con errores;
  - el Gantt, la tabla y el resumen de un algoritmo;
  - la comparación, las barras y la conclusión;
  - una exportación.
- Antes de capturar, hay que correr `export PS1='linuc$ '` para que no salgan el usuario ni el nombre de la PC.
- **Ideas para «Solución de problemas»** (Andrés las comprueba):
  - `wsl` no reconoce el comando, o pide activar la virtualización.
  - No se encuentran `cmake` o `g++`.
  - No se encuentra GTest.
  - Sale «Permiso denegado» al correr `./build.sh`. Se arregla con `chmod +x build.sh`.
  - Los colores o el Gantt salen con caracteres raros. Se arregla con `--sin-color` o `--ascii`.
  - Un CSV hecho en Excel no carga.
  - No encuentro mi archivo de Windows. Está en `/mnt/c/...`.

## 13. Video del 20 de diciembre

Es la presentación que pide el enunciado (punto 11.4): **15 minutos**, con hasta 15 diapositivas, la demo del programa, la comparación de resultados, las conclusiones y las lecciones aprendidas.

**Diapositivas.** Se hacen en la semana del 14 de diciembre y se usan también en la defensa. Cada uno hace las suyas, y Alfredo y Luigi las arman:
1. Portada (Alfredo).
2. Objetivo y alcance (Luigi).
3. Arquitectura (Luigi).
4. Reglas de simulación (Miguel).
5. FCFS y SJF (Miguel).
6. SRTF (Luigi).
7. Round Robin (Guillermo).
8. Prioridades (Andrés y Alfredo).
9. Métricas y conclusión automática (Alfredo).
10. Validación de entradas (Miguel).
11. Verificación: las hojas a mano y `test_algoritmos` (Guillermo).
12. Resultados de los 3 conjuntos (Guillermo).
13. Pruebas y calidad (Andrés).
14. Conclusiones (Alfredo).
15. Lecciones aprendidas (Andrés, con lo que aporte cada uno).

**Guion y tiempos.** Cada uno presenta su parte:

| Parte | Diapositivas | Demo en el programa | Quién | Minutos |
|---|---|---|---|---|
| Apertura | 1 a 4 | Compilar con `./build.sh` y ver las pruebas en verde | Luigi y Miguel | 2 |
| Algoritmos | 5 a 8 | Cargar el Conjunto 1 y correr cada algoritmo | Cada uno el suyo | 5 |
| Métricas y comparación | 9 | Comparar todos: tabla, barras y conclusión | Alfredo | 2 |
| Validación | 10 | Cargar un CSV con errores: avisa y no se cae | Miguel | 1 |
| Verificación y pruebas | 11 a 13 | `test_algoritmos` y `test_coherencia` en la terminal | Guillermo y Andrés | 3 |
| Cierre | 14 y 15 | — | Alfredo y Andrés | 2 |

- **Grabación:**
  - Es una videollamada en la que salimos los cinco en cámara y Luigi comparte su pantalla.
  - Se graba con OBS Studio (gratis) o con la Barra de juegos de Windows (Win + Alt + R).
- **Ensayo:** antes se hace una grabación de prueba y Andrés la cronometra. Si pasa de 15 minutos, se acorta la demo, no las conclusiones.
- **Entrega:** Luigi sube el video a Módulo.

## 14. Defensa del 7 de enero

- Es virtual. Luigi comparte pantalla, con Ubuntu y el programa listos.
- Se usan las diapositivas del video (sección 13), y cada uno responde por su parte.
- **Plan B:** si algo falla en vivo, se muestra el video.

**Preguntas probables.** Cada uno prepara las de su parte.

| Pregunta | Idea de la respuesta |
|---|---|
| ¿Qué diferencia hay entre apropiativo y no apropiativo? | En el no apropiativo, el proceso usa la CPU hasta terminar. En el apropiativo, el planificador se la puede quitar, porque llega uno mejor o porque vence el quantum |
| ¿Por qué SJF baja la espera promedio? | Atiende primero lo corto, y así espera menos gente. Es óptimo cuando todos llegan juntos (Tanenbaum, sección 2.5); con llegadas distintas, no siempre |
| ¿Qué es la inanición y quién la sufre? | Es cuando un proceso nunca recibe la CPU porque siempre hay otro preferido. La sufren los procesos largos en SJF y SRTF, y los de baja prioridad en Prioridades. Se evita con envejecimiento, que no implementamos |
| ¿Qué pasa con RR si el quantum es muy grande o muy chico? | Si es muy grande, se parece a FCFS. Si es muy chico, hay muchos cambios de contexto: aquí cuestan 0, pero en un sistema real no |
| ¿Por qué con la misma prioridad no desaloja? | Es nuestra regla: solo se desaloja por algo estrictamente mejor, igual que en SRTF. Así no hay cambios de contexto inútiles |
| ¿Cómo calculan el uso de CPU y el throughput? | Con las fórmulas de la sección 3, usando como tiempo total el último TF |
| ¿Qué pasa si el CSV trae errores? | Muestra todos los errores con su línea, no se cae y no carga nada |
| ¿Cómo saben que los resultados están bien? | Por tres lados: el ejemplo de clase da lo mismo que en clase, `test_algoritmos` revisa las 18 configuraciones y `test_coherencia` revisa las reglas en 200 conjuntos al azar |
| ¿Qué estructura de datos usa cada algoritmo? | `deque` en FCFS y RR; `priority_queue` en SJF, SRTF y Prioridades; `sort` para ordenar por llegada |
| ¿Qué estados tiene un proceso? | Nuevo, Listo, Ejecutando y Terminado. No hay Bloqueado porque no simulamos entrada y salida |
| ¿Qué hizo cada uno? | Cada uno muestra sus archivos y sus commits. En GitHub se ven en Insights → Contributors |

## 15. Si sobra tiempo

Solo después de H1.

1. **Reporte con gráficos:**
   - Es un archivo HTML con el Gantt y las barras dibujados en SVG, sin librerías, que se abre en el navegador.
   - Es barato y suma en visualización.
2. **Modo directo:** `./build/linuc --csv archivo.csv --comparar` imprime la comparación sin menús. Sirve para el video y las capturas.
3. **Interfaz Qt:** la del anteproyecto. Solo si sobra mucho tiempo, y no es probable.

## 16. Riesgos y plan B

| Riesgo | Plan B |
|---|---|
| Ubuntu no se instala en alguna PC | Esa persona instala Git para Windows y sube su rama desde PowerShell. Luigi la compila, la prueba y la fusiona |
| Alguien no termina su parte de código a tiempo | Se fusiona lo que tenga, si compila y pasa las pruebas. Lo que falte lo terminan Luigi o un compañero, junto con el dueño |
| Falta alguna hoja el sábado 19 | Su dueño la termina con Guillermo ese mismo día |
| Una hoja y el simulador no coinciden | Dos personas rehacen el tramo con las reglas de la sección 3 y se corrige el que esté mal |
| Se sube un dato personal por error | Avisarle a Luigi enseguida, para sacarlo también del historial |
| Falla la demo en vivo en enero | Se muestra el video |

# Plan de acción · LinUC Pájaro Amarillo

> **Equipo 5** · Sistemas Operativos (NRC 15784) · Prof. Gustavo Lara Jr.
> Versión del martes 15 de diciembre de 2026.
>
> **Entrega:** domingo 20 de diciembre (link del repositorio + video).
> **Parcial 2:** jueves 17 de diciembre.
> **Defensa:** enero de 2027, virtual y con nuestras laptops (día por confirmar).

**Cómo leer esto:**
- La sección 1 es el resumen.
- En la sección 6 busca tu nombre: ahí está todo lo tuyo, paso a paso.
- Las reglas de la sección 3 valen igual para el programa y para las hojas a mano.

## Índice

1. Resumen
2. Lo que ya está decidido
3. Reglas de simulación
4. Datos de los conjuntos
5. Calendario día por día
6. Qué hace cada integrante
7. Preparar la computadora
8. Git y GitHub
9. Arquitectura: carpetas, archivos y funciones
10. Pruebas automáticas
11. Cálculo a mano: las 18 hojas
12. Manual de usuario
13. Video del 20 de diciembre
14. Defensa en enero
15. Si sobra tiempo
16. Riesgos y plan B
17. Pendiente de confirmar con el profesor

## 1. Resumen

Hacemos un simulador de planificación de CPU **en consola**, en C++17 sobre Ubuntu 24.04. Tiene FCFS, SJF, SRTF, Round Robin y Prioridades (con y sin desalojo). Muestra:
- la bitácora;
- el diagrama de Gantt con colores;
- las métricas por proceso y del sistema;
- una tabla comparativa con barras;
- la conclusión del mejor algoritmo.

| Integrante | Rol | Código | Pruebas y documentos | Algoritmo a mano y en la defensa |
|---|---|---|---|---|
| Luigi Ravelli | Director de Orquesta del CPU | Estructura, motor, algoritmos, CSV, generador y compilación | Pruebas de algoritmos, coherencia y CSV · Introducción e Instalación del manual · arma el manual · video y entrega | SRTF |
| Alfredo Gruber | Concertino de Interfaz y Métricas | Métricas, conclusión y consola (menús, tablas, Gantt y barras) | Pruebas de métricas · Guía de uso del manual · diapositivas con Luigi | Prioridades con desalojo |
| Guillermo Salas | Afinador de Algoritmos | — | Revisa las 18 hojas · resultados esperados · informe de verificación · Ejemplos prácticos del manual | Round Robin q=2 |
| Miguel Delgado | Guardián de la Partitura | CSV de prueba | Catálogo de casos · informe de robustez · valida la Instalación | FCFS y SJF |
| Andrés Rosas | Crítico de Ensayos | — | Lista de verificación · usabilidad y regresión · capturas · Solución de problemas · cronometra | Prioridades sin desalojo |

**Hitos**

| Hito | Cuándo | Qué tiene que estar listo |
|---|---|---|
| H0 | martes 15, en la noche | Plan aprobado, Ubuntu instalado e invitaciones al repo aceptadas |
| H1 | viernes 18, en la noche | Todo funciona en consola y las 18 hojas están subidas y comparadas. Versión `v1.0-rc` |
| H2 | sábado 19, en la noche | Manual en PDF, informes de pruebas y código congelado |
| H3 | domingo 20 | Video grabado, versión `v1.0` y entrega |
| H4 | enero | Diapositivas, ensayo y defensa |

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
- **Cálculo a mano:** 18 hojas repartidas entre los cinco (sección 11).
- **Manual:** de 7 a 8 páginas, con las 5 secciones del enunciado.
- **Plataforma:**
  - Ubuntu 24.04 LTS. Quien use Windows lo instala en WSL 2 (sección 7).
  - C++17, GCC 13, CMake y GoogleTest.
- **Git:** una rama por tarea. Todo entra por PR, y Luigi revisa y fusiona.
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
- **Los resultados del simulador no se comparten hasta que todos suban sus hojas**, para que la verificación valga. Por eso las maquetas de la sección 9 usan el ejemplo de clase.

## 5. Calendario día por día

### Martes 15, en la noche · H0

- **Todos:**
  - Leer este plan.
  - Instalar Ubuntu y las herramientas (sección 7).
  - Aceptar la invitación al repo y configurar el correo privado de GitHub.
  - Empezar su primera hoja.
- **Luigi:**
  - Fusionar este plan y mandarlo al grupo.
  - Invitar a los cuatro como colaboradores (Settings → Collaborators).
  - Hacerle al profe las preguntas de la sección 17.
  - Instalar Ubuntu, porque sin eso no se compila nada.
  - Empezar la rama `feat/estructura`.

### Miércoles 16 · el motor

- **Luigi:**
  - Deja lista `feat/estructura` en la mañana, para que Alfredo pueda arrancar.
  - Después hace `feat/motor-y-algoritmos` y `feat/csv-y-generador`.
- **Alfredo:** `feat/metricas`, contra los encabezados de `feat/estructura`.
- **Miguel:** `test/csv`, con los CSV y el catálogo.
- **Guillermo:** la plantilla `resultados_esperados.md`.
- **Andrés:** la lista de verificación.
- **Todos:** siguen con sus hojas, que además sirven de repaso para el parcial.

### Jueves 17 · Parcial 2

- No hay reuniones. Quien termine sus hojas, las sube.
- Luigi revisa los PR en la noche si puede.

### Viernes 18 (día libre) · H1

- **Todos:** las 18 hojas subidas. Lo ideal es antes del mediodía, para comparar en la tarde.
- **Guillermo:**
  - Compara hoja por hoja con el simulador.
  - Abre un Issue por cada diferencia.
  - Escribe el informe de verificación.
- **Luigi:** pasa los resultados ya verificados a las pruebas automáticas, corrige e integra.
- **Alfredo:** `feat/consola`, con los menús, las tablas, el Gantt con colores, las barras y la conclusión.
- **Miguel:** prueba en el programa cada caso inválido, abre los Issues y escribe el informe de robustez.
- **Andrés:** hace la primera pasada de la lista de verificación, abre los Issues y toma las primeras capturas.
- **En la noche:** si todo pasa, Luigi marca la versión `v1.0-rc`.

### Sábado 19 · H2

- **Manual:**
  - Cada dueño escribe su sección (sección 12).
  - Andrés pone las capturas.
  - Luigi lo arma y lo exporta a PDF.
- **Miguel:** sigue la sección «Instalación» al pie de la letra y anota cada tropiezo.
- **Luigi y Alfredo:** ponen los comentarios de cabecera en todos sus archivos y funciones.
- **Andrés:** hace la regresión final con la lista.
- **Luigi y Andrés:** escriben el guion del video y hacen una grabación de prueba.
- **En la noche:** se congela el código. Desde aquí solo se corrigen errores.

### Domingo 20 · H3 · entrega

- Se graba el video (sección 13).
- **Luigi:**
  - Marca la versión `v1.0`.
  - Publica el release con el ejecutable, los CSV y el manual.
  - Entrega el link y el video antes de la hora límite.

### Enero · H4 · defensa

- **Luigi y Alfredo:** las diapositivas (máximo 15).
- **Andrés:** el ensayo cronometrado.
- **Todos:** repasan su algoritmo y su parte (sección 14).

## 6. Qué hace cada integrante

### Luigi · Director de Orquesta del CPU

**Entregables:**
- `CMakeLists.txt`, `build.sh` y la revisión automática en GitHub.
- `Core/process`, `Core/scheduler` y `Core/algorithms/*`.
- `Utils/file_handler` y `Utils/process_generator`.
- `main.cpp`, junto con Alfredo.
- Las pruebas de algoritmos, de coherencia y de CSV.
- Las secciones «Introducción» e «Instalación» del manual, y el manual armado.
- El video, el release y el contacto con el profe.

**Paso a paso:**
1. Hoy: lo de H0.
2. Rama `feat/estructura`:
   - Carpetas, CMake, `build.sh`, `.gitattributes` y la revisión automática.
   - Los encabezados de la sección 9.2, con las funciones vacías pero compilando.
   - Se fusiona el miércoles en la mañana.
3. Rama `feat/motor-y-algoritmos`:
   - `process.cpp` y `scheduler.cpp`, con el motor de la sección 9.3.
   - Los 5 algoritmos de la sección 9.4.
   - `test_algoritmos` (ejemplo de clase y casos de borde) y `test_coherencia`.
4. Rama `feat/csv-y-generador`:
   - Carga, validación, guardado y exportación de CSV.
   - Conjuntos predefinidos y aleatorios.
   - `test_csv`, con los archivos de Miguel.
5. Viernes:
   - Pasa a `test_algoritmos` los valores verificados de las hojas.
   - Corrige los Issues e integra la consola.
6. Sábado: escribe «Introducción» e «Instalación», arma el manual y escribe el guion del video.
7. Domingo: video, `v1.0`, release y entrega.

**En la defensa explicas:**
- La arquitectura.
- El motor, instante por instante.
- SRTF.
- Por qué una `priority_queue` sirve aunque el restante cambie.

### Alfredo · Concertino de Interfaz y Métricas

**Entregables:**
- `Core/metrics`, con la conclusión.
- `UI/results_display` y `UI/interface`.
- `main.cpp`, junto con Luigi.
- `test_metricas`.
- La sección «Guía de uso» del manual.
- Las diapositivas, junto con Luigi.
- Además, copresenta la demo.

**Paso a paso:**
1. Hoy: instalar el entorno y empezar sus hojas de Prioridades con desalojo.
2. Miércoles, rama `feat/metricas`:
   - Las funciones de la sección 9.5.
   - `test_metricas`, con el ejemplo de clase y un empate armado a propósito.
3. Viernes, rama `feat/consola`: `results_display` (sección 9.6) e `interface` (sección 9.7).
4. Sábado: escribe la «Guía de uso» con las capturas de Andrés y pone los comentarios de cabecera.
5. Solo si H1 quedó listo el viernes: la mejora del reporte con gráficos (sección 15).

**En la defensa explicas:**
- Las fórmulas.
- La conclusión y los empates.
- La interfaz.
- Prioridades con desalojo.

### Guillermo · Afinador de Algoritmos

**Entregables:**
- Sus 3 hojas de Round Robin q=2 y la revisión de las 18.
- `docs/calculos/resultados_esperados.md`.
- `docs/informes/verificacion.md`.
- La sección «Ejemplos prácticos» del manual.

**Paso a paso:**
1. Martes y miércoles: sus hojas de RR q=2 (conjuntos 1, 2 y 3), con las cuatro reglas de RR de la sección 3.
2. Miércoles: crear `resultados_esperados.md`, con una tabla por conjunto y algoritmo como esta:

   | Proceso | 1.ª vez en la CPU | TF | TTR | TE | TR |
   |---|---|---|---|---|---|

   Debajo de cada tabla van los promedios, el throughput y el uso de CPU.
3. Jueves y viernes: revisar cada hoja que suban, con las pruebas de coherencia de la sección 11.
4. Viernes:
   - Pasar todas las hojas a `resultados_esperados.md`.
   - Compararlas con el simulador.
   - Abrir un Issue por cada diferencia, con la hoja, el proceso, el valor a mano y el del simulador.
   - Con Luigi, rehacer el tramo a mano y ver quién se equivocó.
5. Sábado:
   - El informe de verificación.
   - «Ejemplos prácticos»: los conjuntos 1 y 3, explicados y con capturas.

**En la defensa explicas:** Round Robin con sus casos de borde, y cómo verificamos los resultados.

### Miguel · Guardián de la Partitura

**Entregables:**
- Sus 6 hojas de FCFS y SJF.
- `tests/conjuntos/*.csv` y `tests/invalidos/*.csv`.
- `tests/CATALOGO_CASOS.md`.
- `docs/informes/robustez.md`.
- La validación de la sección «Instalación».

**Paso a paso:**
1. Martes y miércoles: sus hojas de FCFS y SJF.
2. Miércoles, rama `test/csv`: los CSV de la sección 9.8 y el catálogo, que dice de cada archivo qué prueba y qué debe pasar.
3. Viernes:
   - Probar en el programa cada archivo inválido.
   - Probar también los errores al escribir a mano: letras, negativos, quantum 0, Enter vacío y Ctrl+D.
   - Abrir un Issue por cada fallo y escribir el informe de robustez.
4. Sábado: seguir paso a paso la «Instalación» del manual en su Ubuntu y anotar cada tropiezo.

**En la defensa explicas:**
- FCFS y SJF.
- La validación de entradas, con la demo de un CSV malo.

### Andrés · Crítico de Ensayos

**Entregables:**
- Sus 3 hojas de Prioridades sin desalojo.
- `docs/informes/lista_de_verificacion.md` y `docs/informes/usabilidad_y_regresion.md`.
- Las capturas.
- La sección «Solución de problemas».
- Los cronometrajes.

**Paso a paso:**
1. Martes y miércoles: sus hojas.
2. Miércoles: la lista de verificación. Tiene que cubrir:
   - cada opción del menú;
   - cada algoritmo;
   - cada mensaje de error;
   - los colores encendidos y apagados;
   - una terminal angosta;
   - salir y volver a entrar.
3. Viernes: la primera pasada completa, con un Issue por cada fallo.
4. Sábado:
   - Las capturas de la sección 12.
   - «Solución de problemas».
   - La regresión final, que es repetir la lista completa después de los últimos cambios.
5. Cronometrar el video el domingo y el ensayo en enero.

**En la defensa explicas:**
- Prioridades sin desalojo.
- La inanición.
- Cómo probamos la aplicación.

## 7. Preparar la computadora

**En Windows**, abrir PowerShell y correr:

```powershell
wsl --install -d Ubuntu-24.04
```

- Pide crear un usuario y una contraseña de Linux.
  - Son nuevos y solo valen para Ubuntu; no son los de Windows.
  - La contraseña no se ve al escribirla. Es normal.
- Si pide reiniciar, se reinicia y se abre «Ubuntu 24.04» desde el menú Inicio.

**Dentro de Ubuntu:**

```bash
sudo apt update && sudo apt install -y build-essential cmake git libgtest-dev gh
gh auth login                  # GitHub.com, HTTPS y entrar con el navegador
gh repo clone ljravelli23/linuc-pajaro-amarillo
cd linuc-pajaro-amarillo
git config user.name "Tu nombre"
git config user.email "TU_DIRECCION@users.noreply.github.com"
./build.sh                     # funciona desde el miércoles, cuando esté la estructura
```

- **Correo privado:**
  - En GitHub, entrar a Settings → Emails.
  - Activar «Keep my email addresses private» y también «Block command line pushes that expose my email».
  - Copiar la dirección que termina en `@users.noreply.github.com` y usarla en el `git config` de arriba.
  - Así tu correo real no queda público en los commits.
- **Dónde trabajar:**
  - Dentro de Ubuntu (`~/linuc-pajaro-amarillo`), no en `/mnt/c/...`. Es más rápido y da menos problemas.
  - Los archivos de Windows se ven desde Ubuntu en `/mnt/c/Users/<usuario>/...`.
- Si alguien tiene Mac, que le avise a Luigi.
- Si alguien no puede instalar, igual hace sus hojas y documentos y los sube desde la web.

## 8. Git y GitHub

### Reglas

- Nadie sube directo a `main`. Todo entra por PR con la revisión automática en verde, y Luigi lo fusiona.
- Una rama por tarea, con nombre `tipo/tema`. Los tipos son `feat/`, `test/`, `docs/` y `fix/`.
- Commits pequeños, en español y en imperativo, como «Agrega SRTF» o «Corrige el empate de SJF».
- Nada de datos personales (C.I., correos, teléfonos) en archivos, fotos, capturas ni commits.

### Subir archivos sin consola (fotos, CSV o informes)

1. En GitHub, elegir la rama en el selector de ramas, o crearla escribiendo su nombre.
2. Entrar a «Add file» → «Upload files».
3. Abajo, marcar «Commit directly to the `<rama>` branch».
4. Luego, «Compare & pull request». Si la rama ya tiene un PR abierto, no hace falta otro.

### Ramas

| Rama | Dueño | Contenido | Cuándo |
|---|---|---|---|
| `docs/plan-de-accion` | Luigi | Este plan | mar 15 |
| `feat/estructura` | Luigi | Carpetas, CMake, `build.sh`, encabezados y revisión automática | mié 16, en la mañana |
| `feat/motor-y-algoritmos` | Luigi | Proceso, motor, los 5 algoritmos y sus pruebas | mié 16 |
| `feat/csv-y-generador` | Luigi | Leer, validar, guardar y exportar CSV; conjuntos y aleatorios | mié 16 a vie 18 |
| `feat/metricas` | Alfredo | Métricas, comparación, conclusión y sus pruebas | mié 16 a vie 18 |
| `feat/consola` | Alfredo | Menús, tablas, Gantt, barras y colores | vie 18 |
| `test/csv` | Miguel | CSV válidos e inválidos, y el catálogo | mié 16 a vie 18 |
| `docs/calculos-a-mano` | Cada uno sube lo suyo y Guillermo abre el PR | Las 18 hojas y `resultados_esperados.md` | hasta el vie 18 |
| `docs/informes` | Guillermo, Miguel y Andrés, cada uno con su archivo | Verificación, robustez, lista de verificación y usabilidad | vie 18 y sáb 19 |
| `docs/manual` | Luigi, que lo arma | Manual en PDF | sáb 19 |
| `fix/<tema>` | Quien corrija | El arreglo de un Issue | cuando haga falta |
| `feat/reporte-html` | Alfredo | Mejora opcional (sección 15) | solo si sobra tiempo |

### Issues

- Cada error va en un Issue.
- Prefijos del título: `[Verificación]`, `[Robustez]`, `[Usabilidad]` o `[Error]`.
- Ejemplo de título, con datos inventados: `[Verificación] C2 · RR q=2 · P3: TF a mano 21, simulador 19`.
- El PR que lo arregla dice «Cierra #N».

### Revisión automática

Cada PR se compila y se prueba solo en Ubuntu 24.04 con GitHub Actions. Si sale en rojo, no se fusiona.

### Versiones

- `v1.0-rc` el viernes, si todo funciona.
- `v1.0` el domingo: es lo que se entrega.
- Después del 20 no se toca `main` hasta la defensa, salvo que el profe diga otra cosa.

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
│   ├── test_algoritmos.cpp
│   ├── test_coherencia.cpp
│   ├── test_metricas.cpp
│   └── test_csv.cpp
├── docs/
│   ├── PLAN_DE_ACCION.md           este documento
│   ├── anteproyecto/
│   ├── calculos/                   las 18 hojas y resultados_esperados.md
│   ├── informes/                   verificación, robustez, lista de verificación y usabilidad
│   └── manual/                     Manual_de_usuario.pdf
└── .github/workflows/compilar.yml  compila y prueba cada PR en Ubuntu 24.04
```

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
| `verificarCoherencia` | Revisa que un resultado tenga sentido | Aplica las pruebas de la sección 11 y, si algo falla, dice qué |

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
| `conjuntoPredefinido(n)` | Devuelve los conjuntos 1, 2 y 3 de la sección 4. Una prueba revisa que coincidan con sus CSV |
| `ejemploDeClase()` | Devuelve el ejemplo de SJF expropiativo de clase |
| `generarAleatorios(cantidad, semilla, …)` | Genera procesos al azar con `std::mt19937`. La misma semilla da los mismos procesos, así un caso se puede repetir |

### 9.10 Arranque, compilación y revisión automática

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
- **`.github/workflows/compilar.yml`:** en cada PR y en `main`, instala lo necesario en Ubuntu 24.04, corre `./build.sh` y marca verde o rojo.
- **Comentarios de cabecera:** cada archivo empieza con uno y cada función pública lleva el suyo.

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

Se hacen con GoogleTest.

| Archivo | Qué prueba | De dónde salen los valores esperados | Quién |
|---|---|---|---|
| `test_algoritmos.cpp` | El Gantt y el TF de cada proceso en los 3 conjuntos con las 8 configuraciones, más el ejemplo de clase | De las hojas a mano verificadas por Guillermo y del ejemplo de clase | Luigi |
| `test_coherencia.cpp` | Las pruebas de la sección 11 en todos los conjuntos y en 200 conjuntos aleatorios con semillas fijas | De las propias reglas | Luigi |
| `test_metricas.cpp` | Las fórmulas, los 2 decimales, la CPU ociosa y los empates | Del ejemplo de clase y de casos pequeños hechos a mano | Alfredo |
| `test_csv.cpp` | Que cada archivo inválido dé su mensaje, que los válidos raros carguen y que guardar y volver a cargar dé lo mismo | Del catálogo de Miguel | Luigi |

Además hay tres revisiones a mano, y cada una deja su informe en `docs/informes/`:
- la de robustez, de Miguel;
- la de usabilidad y regresión, de Andrés;
- la de verificación, de Guillermo.

## 11. Cálculo a mano: las 18 hojas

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
- Se sube desde la web (sección 8) a `docs/calculos/`, en la rama `docs/calculos-a-mano`.

**Reglas de juego:**
- No compares con el simulador ni con un compañero antes de subir tu hoja. Si no, la verificación no vale.
- Las dudas sobre las reglas se resuelven con la sección 3.
- **Plazo:** viernes 18.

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

Esta es una propuesta mientras el profe confirma la duración, el contenido y dónde se sube.

1. Presentación del equipo y del proyecto (Luigi).
2. Compilar con `./build.sh` y ver las pruebas en verde (Luigi).
3. Cargar el Conjunto 1 y correr cada algoritmo. Cada quien narra el suyo:
   - Miguel: FCFS y SJF.
   - Guillermo: Round Robin.
   - Andrés: Prioridades sin desalojo.
   - Alfredo: Prioridades con desalojo.
   - Luigi: SRTF.
4. Comparar todos, con las barras y la conclusión (Alfredo).
5. Cargar un CSV con errores: el programa avisa y no se cae (Miguel).
6. Cómo verificamos: las hojas contra el simulador (Guillermo).
7. Cierre y lecciones aprendidas (Andrés).

- **Grabación:**
  - La pantalla de Luigi, con OBS Studio (gratis) o con la Barra de juegos de Windows (Win + Alt + R).
  - Las voces se graban en una videollamada, o cada uno manda su audio.
- Andrés cronometra.

## 14. Defensa en enero

- **Formato del enunciado:** demo en vivo de 15 minutos y hasta 15 diapositivas, con comparación de resultados, conclusiones y lecciones aprendidas.
- **Quién comparte pantalla:** Luigi, con Ubuntu y el programa listos.
- **Plan B:** el video del 20.

**Diapositivas propuestas:**
1. Portada.
2. Objetivo y alcance.
3. Arquitectura.
4. Reglas de simulación.
5. FCFS y SJF (Miguel).
6. SRTF (Luigi).
7. Round Robin (Guillermo).
8. Prioridades (Andrés y Alfredo).
9. Métricas y conclusión automática (Alfredo).
10. Validación de entradas (Miguel).
11. Verificación a mano (Guillermo).
12. Resultados de los 3 conjuntos.
13. Pruebas y calidad (Andrés).
14. Conclusiones.
15. Lecciones aprendidas.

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
| ¿Cómo saben que los resultados están bien? | Por las 18 hojas a mano, el ejemplo de clase, las pruebas automáticas y las pruebas de coherencia |
| ¿Qué estructura de datos usa cada algoritmo? | `deque` en FCFS y RR; `priority_queue` en SJF, SRTF y Prioridades; `sort` para ordenar por llegada |
| ¿Qué estados tiene un proceso? | Nuevo, Listo, Ejecutando y Terminado. No hay Bloqueado porque no simulamos entrada y salida |

## 15. Si sobra tiempo

Solo después de H1.

1. **Reporte con gráficos:**
   - Es un archivo HTML con el Gantt y las barras dibujados en SVG, sin librerías, que se abre en el navegador.
   - Es barato y suma en visualización.
   - Si el profe dice que las barras de la consola no cuentan como gráficos, pasa a ser obligatorio.
2. **Modo directo:** `./build/linuc --csv archivo.csv --comparar` imprime la comparación sin menús. Sirve para el video y las capturas.
3. **Interfaz Qt:** la del anteproyecto. Solo si sobra mucho tiempo, y no es probable.

## 16. Riesgos y plan B

| Riesgo | Plan B |
|---|---|
| Ubuntu no se instala en alguna PC | Esa persona hace sus hojas y documentos y los sube desde la web. Luigi compila |
| El motor no está el miércoles en la noche | Primero FCFS, SJF y RR, y el resto el viernes en la mañana |
| La consola no está el viernes en la noche | Luigi y Alfredo la terminan juntos el sábado en la mañana |
| Faltan hojas el viernes | Guillermo compara las que haya y el resto el sábado |
| Una hoja y el simulador no coinciden | Dos personas rehacen el tramo con las reglas de la sección 3 y se corrige el que esté mal |
| Se sube un dato personal por error | Avisarle a Luigi enseguida, para sacarlo también del historial |
| Falla la demo en vivo en enero | Se muestra el video |

## 17. Pendiente de confirmar con el profesor

1. **Video:** ¿cuánto dura, qué tiene que mostrar, tienen que salir los cinco y dónde se sube?
2. **Entrega del 20:** ¿qué se entrega exactamente y hasta qué hora? ¿Las diapositivas van ese día o en la defensa?
3. **Defensa:** ¿qué día de enero?
4. **Gráficos:** ¿las barras dibujadas con caracteres en la consola cuentan como «gráficos comparativos»?

**Ya está confirmado:**
- La entrega es el 20 de diciembre, con el video.
- El parcial es el 17.
- La defensa es en enero, virtual y con nuestras laptops.
- En Prioridades basta con asignar la prioridad de cada proceso y elegir con o sin desalojo.
- Con la misma prioridad no se desaloja.

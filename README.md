# LogSentinel

Analizador de logs de línea de comandos escrito en C++17. Lee archivos de log, los interpreta, los almacena en memoria y detecta comportamiento sospechoso mediante reglas (fuerza bruta, escaneos, errores repetidos), mostrando un resumen en la terminal.

> **Estado:** en planificación. Este README describe el diseño objetivo; las secciones marcadas como *planeado* aún no existen.

## Objetivos

- Proyecto personal de aprendizaje: C++ moderno, diseño por capas, CMake, pruebas y Docker.
- Dar una primera pasada de triage a logs de sistemas Linux y servidores web sin depender de herramientas pesadas.
- Mantener un diseño en el que cada etapa pueda cambiarse sin tocar las demás.

## Características (planeado)

- Lectura de archivos de log (y de la entrada estándar).
- Formatos soportados inicialmente: `auth.log` / syslog y logs de acceso de Apache/Nginx.
- Detección por reglas: intentos fallidos de autenticación repetidos, picos de errores, accesos desde un mismo origen con comportamiento anómalo.
- Reporte en terminal con resumen por severidad y por origen.
- Exportación de resultados a texto plano y JSON.

## Arquitectura

LogSentinel funciona como una tubería (pipeline) de etapas independientes:

```
 Entrada ──► Interpretación ──► Almacenamiento ──► Análisis ──► Salida
 (input)       (parser)          (storage)        (analysis)   (output)
                                                      ▲
                        Interfaz (ui) coordina y controla todas las etapas
```

| Etapa | Carpeta | Responsabilidad |
|---|---|---|
| Entrada | `input/` | Obtener las líneas crudas (archivo, stdin). No conoce el formato del log. |
| Interpretación | `parser/` | Convertir cada línea cruda en un evento estructurado. Un intérprete por formato. |
| Almacenamiento | `storage/` | Guardar y consultar los eventos (índices por origen, por tiempo, por severidad). |
| Análisis | `analysis/` | Aplicar reglas sobre los eventos y producir hallazgos. |
| Salida | `output/` | Dar formato a los hallazgos (texto, JSON). |
| Interfaz | `ui/` | Línea de comandos: argumentos, menús y presentación en terminal. |
| Núcleo | `core/` | Tipos y utilidades compartidas por todas las etapas. |

Regla de dependencias: las etapas solo dependen de `core/`; nunca dependen entre sí directamente. Quien las conecta es la interfaz.

## Estructura del repositorio

```
log-sentinel/
├── CMakeLists.txt
├── Dockerfile
├── LICENSE
├── README.md
├── include/logsentinel/     # Cabeceras públicas, espejo de src/
│   ├── core/
│   ├── input/
│   ├── parser/
│   ├── storage/
│   ├── analysis/
│   ├── output/
│   └── ui/
├── src/                     # Implementación + main.cpp
│   ├── core/ input/ parser/ storage/ analysis/ output/ ui/
│   └── main.cpp
├── tests/                   # Pruebas por etapa, con su propio CMakeLists.txt
├── data/
│   ├── samples/             # Logs de ejemplo (sintéticos, sin datos reales)
│   └── rules/               # Definición de reglas de detección
├── scripts/                 # Generador de logs falsos, ejecución de pruebas
└── docs/                    # Decisiones de diseño y notas
```

## Compilación

Requisitos: compilador con soporte C++17 (GCC 9+ o Clang 10+), CMake 3.16+.

```
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

### Con Docker (planeado)

```
docker build -t log-sentinel .
```

## Uso (planeado)

El ejecutable se llama `logsent`.

```
logsent --help
logsent analyze <archivo>
logsent analyze <archivo> --format auth --output json
```

## Hoja de ruta

- [ ] Estructura del proyecto y configuración de CMake
- [ ] Etapa de entrada: lectura de archivo
- [ ] Interpretación de `auth.log`
- [ ] Almacenamiento en memoria con índices básicos
- [ ] Primeras reglas de análisis (autenticación fallida repetida)
- [ ] Salida en terminal
- [ ] Interfaz de línea de comandos
- [ ] Pruebas por etapa
- [ ] Interpretación de logs de Apache/Nginx
- [ ] Salida JSON
- [ ] Dockerfile

## Aviso

Pensado para analizar logs propios o de laboratorios autorizados. Los archivos de `data/samples/` son sintéticos.

## Licencia

Distribuido bajo la licencia GNU General Public License v3.0. Consulta el archivo `LICENSE`.

# data/samples

Archivos **sintéticos** para probar LogSentinel. Ningún dato es real: las IP pertenecen a rangos reservados para documentación (RFC 5737) y los usuarios son inventados.

| Archivo | Para qué sirve |
|---|---|
| `vacio.log` | Archivo de 0 bytes: debe terminar sin líneas y sin error |
| `una_linea.log` | Una sola línea con salto final |
| `sin_salto_final.log` | La última línea no termina en `\n` |
| `crlf_windows.log` | Finales de línea `\r\n` (Windows) |
| `lineas_vacias.log` | Líneas vacías en medio y al final |
| `utf8.log` | Acentos, ñ y caracteres multibyte |
| `linea_larga.log` | Una línea de 100 000 caracteres |
| `binario.bin` | Contenido no textual (bytes nulos, no UTF-8) |
| `auth_ejemplo.log` | Formato `auth.log`/syslog: fuerza bruta SSH, accesos legítimos, `sudo` |
| `access_ejemplo.log` | Formato de acceso Apache/Nginx: escaneo de rutas, intentos de inyección SQL, login |

# Robot de fútbol con ESP32 y mando de PS4

Robot de dos motores controlado por Bluetooth con un mando de PS4.

- `Soccer/SoccerFix`: versión con aceleración gradual y límite de giro.
- `Soccer/SoccerJJ`: versión con otra asignación de pines.
- `get_bluettoth_adress` y `remove_paired_devices`: utilidades para leer la dirección Bluetooth y borrar emparejamientos.
- `cad/`: diseño en Fusion 360.

`SoccerJJ` está incompleto en el original: usa constantes que no define. Las direcciones Bluetooth se reemplazaron por `XX:XX:XX:XX:XX:XX`.

## English summary

Two-motor soccer robot driven by an ESP32 and a PS4 controller, with a Fusion 360 design. `SoccerFix` ramps the speed and limits turning. `SoccerJJ` is incomplete in the original (undefined constants).

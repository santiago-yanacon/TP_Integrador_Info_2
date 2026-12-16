# Trabajo Práctico Integrador
En este repositorio se desarrolla el Trabajo Práctico Integrador para la materia Informática 2 del alumno Santiago Yanacón, curso 2°11. 
## Sistema de Iluminación Adaptativo 
### Memoria Descriptiva
El sistema a modelar para este trabajo práctico integrador será un sistema de iluminación inteligente y adaptativo para una determinada zona de trabajo, donde utilizaré el ATMEGA128. 

El mismo podrá ser controlado mediante una interfaz de control remota vía Bluetooth a través del módulo HC-05. Dicha interfaz contara con una serie de modos predeterminados según el requerimiento del usuario 
(lectura, uso de PC, tareas físicas). Tales modos distinguirán de intensidad de luz y sector a iluminar; cada modo tendrá valores preestablecidos para cada parámetro a excepción de un modo manual el cual nos permitirá personalizar cada uno de estos parametros. En cualquier modo se podrá volver al modo Standby para poder seleccionar cualquier otro modo. El sistema, a su vez cuenta con un sistema de encendido y apagado mediante el sensor de movimiento HC-SR501. De aquí surgen dos estados; Estado Apagado y Estado de Standby. El Estado Standby se activará si no se detecta movimiento en una determinada cantidad de tiempo, llamado tiempo de inactividad. A su vez, luego de la misma cantidad de tiempo en el Modo Standby el sistema pasará a estado Apagado.   
### Diagrama de Máquina de Estado
![Diagaram de Estado](imgFSM/diagramaFSM.png)

Donde 
- t : tiempo transcurrido en un determinado modo. 
- t_inactividad : tiempo donde no se detectó mivimiento.
- BT_Standby: devuelve al modo Standby desde cualquier modo. 
- BT_ : modo detectado del módulo bluetooth.
- movimiento : movimiento detectado por el sensor.

### Esquemático Proteus

![Esquematico](imgFSM/esquemáticoP.png)

### Simulación del trabajo: 
https://drive.google.com/file/d/18Q-HScfoOsZA8DURiExGndyLBuSPTCpC/view?usp=drive_link

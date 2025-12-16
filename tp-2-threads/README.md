# Threads


## Compilar y correr tests

Desde la carpeta raíz del proyecto compilar con:

``` bash
make -f MakefileThreads
```

Correr los tests sin valgrind:

``` bash
chmod +x run_tests.sh
./run_tests.sh . casos/ multi-client no-valgrind 60 10 yes
```

Correr los tests con valgrind:

``` bash
chmod +x run_tests.sh
./run_tests.sh . casos/ multi-client valgrind 60 10
```

Comparar las salidas de los casos de prueba y las obtenidas:

``` bash
chmod +x compare_outputs.sh
./compare_outputs.sh casos salidas
```


## Créditos:

* Martín DI PAOLA, por facilitar su implementación de sockets en C++:

https://github.com/eldipa/hands-on-sockets-in-cpp


* Martín DI PAOLA, por facilitar su implementación de threads / queues en C++:

https://github.com/eldipa/hands-on-threads


### Justificación de la utilización de QUEUES:

* Para el broadcast se utiliza try_push (operación no bloqueante). Si suponemos que un cliente tiene la queue llena, y se utiliza un push boqueante, todo el gameloop se suspendería por un único cliente. Esto es inadmisible para nuestro servidor, el cual queremos que funcione en todo momento, sin importar si algún cliente se haya perdido de algún tipo de información.
* Por el mismo motivo, en el GameLoop también se utiliza try_pop (nuevamente, no bloqueante). Debemos procesar todos los comandos disponibles, es inadmisible que el servidor se bloquee a la espera de un comando.

* Sender: utiliza pop (operación bloqueante). El sender se bloquea a la espera de nuevos mensajes, si la operación fuese no bloqueante, estaría constantemente intentando traer elementos desde el GameLoop, lo cual, a su vez, consumiría CPU innecesariamente.
* Receiver: utiliza push (operación bloqueante). El receiver se bloquea para enviar nuevos comandos. Supongamos que la operación no fuese bloqueante. Se podría enviar un comando "nitro" y que el mismo nunca llegue al GameLoop, sería una pésima experiencia para el cliente.

* Las dos queues son bounded. La queue del GameLoop sin embargo, tiene más espacio que la de los clientes (naturalmente). Si tuviésemos una queue productora que genera cada vez más y más de lo que una consumidora puede consumir (valga la redundancia) tendríamos un problema evidente.
    - Es importante que no se pierdan comandos del usuario.
    - Algunos mensajes pueden descartarse, sin afectar gravemente la experiencia del usuario (el GameLoop es cíclico, y ya llegará otra iteración).
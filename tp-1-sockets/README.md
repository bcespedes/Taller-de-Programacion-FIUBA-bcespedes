# Sockets


## Compilar y correr tests

Desde la carpeta raíz del proyecto compilar con:

``` bash
make -f MakefileSockets
```

Correr los tests sin valgrind:

``` bash
chmod +x run_tests.sh
./run_tests.sh . casos/ single-client no-valgrind 60 10 no
```

Correr los tests con valgrind:

``` bash
chmod +x run_tests.sh
./run_tests.sh . casos/ single-client valgrind 60 10
```

Comparar las salidas de los casos de prueba y las obtenidas:

``` bash
chmod +x compare_outputs.sh
./compare_outputs.sh casos salidas
```


## Créditos:

* Martín DI PAOLA, por facilitar su implementación de sockets en C++:

https://github.com/eldipa/hands-on-sockets-in-cpp

# Simulador de asignacion de archivos

Tarea 3, Sistemas Operativos

Programa que simula la asignacion de archivos en un disco utilizando los mecanismos de asignacion contigua, enlazada e indexada. Durante la simulacion se crean y eliminan archivos de manera aleatoria, se realizan accesos a posiciones logicas y se registra el estado del disco.

## Integrante

- Daneza Parraguez

## Compilacion y uso

El programa fue desarrollado en C++17 utilizando Ubuntu en una maquina virtual VMware.

Para compilar:

```
g++ -Wall -Wextra -std=c++17 main.cpp disco.cpp -o simulador -lpthread
```

Para ejecutar:

```
./simulador
```

Al iniciar el programa se solicitan los siguientes parametros:

- tamano del disco en MB
- tamano de cada bloque en KB
- mecanismo de asignacion
- tamano minimo de los archivos en KB
- tamano maximo de los archivos en KB

Los mecanismos disponibles son:

- `1`: asignacion contigua
- `2`: asignacion enlazada
- `3`: asignacion indexada

Por ejemplo:

```
Tamano del disco (MB): 1
Tamano del bloque (KB): 4
Metodo de asignacion: 1
Tamano minimo de archivo (KB): 40
Tamano maximo de archivo (KB): 48
```

En este caso se simula un disco de 1 MB dividido en 256 bloques de 4 KB, utilizando asignacion contigua y generando archivos de entre 40 y 48 KB.

Antes de comenzar la simulacion se comprueba que:

- los parametros correspondan a numeros enteros validos
- el tamano del disco sea mayor que 0
- el tamano del bloque sea mayor que 0
- el tamano del bloque no supere el tamano del disco
- el mecanismo seleccionado corresponda a una de las tres opciones disponibles
- el tamano minimo de los archivos sea mayor que 0
- el tamano maximo sea mayor o igual que el minimo
- no existan caracteres adicionales dentro de los valores numericos
- no se supere el limite de bloques establecido

Cuando se ingresa un valor invalido, el programa solicita nuevamente el parametro correspondiente.

## Funciones implementadas

### Main

El archivo `main.cpp` se encarga de recibir y validar los parametros ingresados por el usuario, inicializar el disco y controlar los tiempos de la simulacion.

Para validar los parametros se utiliza la funcion `leerNumero()`, que comprueba mediante `istringstream` que los valores ingresados correspondan a numeros enteros dentro del rango permitido.

Los tamanos de los archivos se generan utilizando `mt19937` y `uniform_int_distribution`, considerando el rango ingresado por el usuario.

Durante la simulacion:

- cada 2 segundos se intenta crear un archivo
- desde el segundo 30 se elimina un archivo aleatorio cada 5 segundos
- desde el segundo 30 se realiza un acceso a una posicion logica aleatoria cada 5 segundos
- cuando los eventos coinciden, primero se realiza la eliminacion, luego el acceso y finalmente la creacion

Para controlar los tiempos se utiliza `chrono::steady_clock` junto con `this_thread::sleep_until()`.

La simulacion termina cuando no es posible almacenar un nuevo archivo.

### Disco

La clase `Disco` representa el almacenamiento mediante un vector de bloques.

Cada bloque contiene:

- identificador del archivo que lo ocupa
- posicion del siguiente bloque cuando corresponde
- vector de indices cuando se utiliza asignacion indexada

Los bloques libres se identifican mediante un identificador de archivo igual a `0`.

Tambien se mantiene un vector con los archivos existentes en el disco.

Cada archivo almacena:

- identificador
- tamano en bytes
- bloque inicial
- bloques de datos asignados
- bloques indice asignados cuando corresponde

La clase permite buscar bloques disponibles, crear archivos, eliminar archivos, realizar accesos y obtener estadisticas del disco.

### Asignacion contigua

Los archivos se almacenan utilizando bloques consecutivos.

Para encontrar espacio disponible se utiliza First Fit, buscando el primer conjunto de bloques libres consecutivos que tenga el tamano necesario.

La cantidad de bloques necesarios se obtiene dividiendo el tamano del archivo por el tamano del bloque y redondeando hacia arriba.

Para acceder a un bloque se utiliza el bloque inicial del archivo y el numero de bloque logico solicitado.

Cada acceso requiere una sola lectura de bloque.

Si existen suficientes bloques libres, pero estos no se encuentran de manera consecutiva, la asignacion falla por fragmentacion externa.

### Asignacion enlazada

Los archivos pueden almacenarse en bloques que no sean consecutivos.

Cada bloque contiene un puntero de 4 bytes que indica la posicion del siguiente bloque del archivo.

El espacio ocupado por el puntero se descuenta de la capacidad disponible para almacenar datos.

El ultimo bloque de cada archivo posee un puntero igual a `-1`.

Para acceder a una posicion logica se comienza desde el primer bloque y se recorren los punteros hasta encontrar el bloque solicitado.

La cantidad de accesos depende de la cantidad de bloques que deben recorrerse.

### Asignacion indexada

Cada archivo utiliza uno o mas bloques indice que contienen los punteros hacia sus bloques de datos.

Los bloques indice tambien ocupan espacio dentro del disco.

Cada puntero tiene un tamano de 4 bytes, por lo que la cantidad de punteros que pueden almacenarse depende del tamano del bloque.

Cuando un bloque indice no tiene capacidad suficiente, se utilizan bloques indice adicionales.

Estos bloques se conectan mediante un puntero que ocupa espacio dentro del bloque indice anterior.

Para acceder a una posicion logica se revisan los bloques indice hasta encontrar el puntero correspondiente al bloque de datos.

Cuando se utiliza un solo bloque indice, el acceso requiere dos lecturas: una para el bloque indice y otra para el bloque de datos.

### Creacion de archivos

La funcion `crearArchivo()` recibe el tamano del archivo que se desea almacenar.

Antes de realizar la asignacion se calcula:

- cantidad de bloques de datos necesarios
- espacio ocupado por los punteros cuando corresponde
- cantidad de bloques indice necesarios
- cantidad de bloques libres disponibles

Dependiendo del mecanismo seleccionado, se buscan bloques consecutivos o bloques libres sin importar su ubicacion.

Si la asignacion es posible, se registran los bloques utilizados y se agrega el archivo al vector de archivos existentes.

Cada archivo recibe un identificador distinto.

Si no existen suficientes bloques disponibles o no existe un espacio consecutivo suficientemente grande en la asignacion contigua, la funcion retorna `false` y la simulacion termina.

### Eliminacion de archivos

La funcion `eliminarArchivo()` selecciona aleatoriamente uno de los archivos existentes.

Se liberan todos los bloques asociados al archivo, incluyendo los bloques indice cuando se utiliza asignacion indexada.

Los bloques liberados vuelven a tener un identificador de archivo igual a `0` y quedan disponibles para futuras asignaciones.

Despues se elimina el archivo del vector y se aumenta el contador de archivos eliminados.

Si no existen archivos disponibles, no se realiza ninguna eliminacion.

### Acceso a archivos

La funcion `accederArchivo()` selecciona aleatoriamente un archivo existente y una posicion logica dentro de su tamano.

A partir de esta posicion se calcula:

- bloque logico
- desplazamiento dentro del bloque
- bloque fisico
- direccion fisica
- cantidad de accesos necesarios

El bloque logico se obtiene dividiendo la posicion logica por la capacidad de datos del bloque.

El desplazamiento se obtiene mediante el resto de esta division.

Para calcular la direccion fisica se utiliza:

```
Direccion fisica = bloque fisico * tamano del bloque + desplazamiento
```

La forma de localizar el bloque fisico depende del mecanismo de asignacion seleccionado.

Cada consulta registra la cantidad de accesos realizados para calcular posteriormente el promedio de accesos.

### Fragmentacion externa

El programa mantiene un registro de los bloques libres y de los espacios libres consecutivos existentes dentro del disco.

Las funciones utilizadas son:

- `libres()`: cuenta los bloques libres
- `mayorHueco()`: obtiene la cantidad de bloques del mayor espacio libre consecutivo
- `cantidadHuecos()`: cuenta los espacios libres separados
- `fragmentacion()`: calcula el porcentaje de fragmentacion externa

Para calcular la fragmentacion externa se utiliza:

```
Fragmentacion = (bloques libres - mayor hueco) / bloques libres * 100
```

Cuando no existen bloques libres se muestra una fragmentacion de 0%.

En la asignacion contigua, la fragmentacion externa puede impedir la creacion de un archivo aunque existan suficientes bloques libres en total.

En la asignacion enlazada e indexada no es necesario que los bloques sean consecutivos, por lo que la distribucion de los espacios libres no impide la asignacion.

### Estadisticas

Durante la simulacion se muestra el estado del disco despues de las operaciones realizadas.

Al finalizar se muestra:

- porcentaje de utilizacion del disco
- cantidad de archivos creados
- cantidad de archivos eliminados
- cantidad de archivos actuales
- cantidad de bloques de datos
- cantidad de bloques indice
- cantidad de bytes utiles almacenados
- cantidad de bloques ocupados y libres
- cantidad de huecos libres
- tamano del mayor hueco
- porcentaje de fragmentacion externa
- cantidad de consultas realizadas
- cantidad total de accesos
- promedio de accesos

El promedio de accesos se obtiene dividiendo la cantidad total de accesos por la cantidad de consultas realizadas.

Si la simulacion termina sin realizar consultas, el promedio se muestra como `N/A`.

## Decisiones de diseño

- El disco se representa mediante un vector de bloques
- Los bloques se numeran desde `0`
- Cada bloque registra el identificador del archivo que lo ocupa
- El identificador `0` representa un bloque libre
- Los archivos existentes se almacenan mediante un vector
- Se utilizan identificadores distintos para cada archivo creado
- Se considera que 1 MB equivale a 1024 KB y 1 KB equivale a 1024 bytes
- Los tamanos se convierten a bytes para realizar los calculos de asignacion y acceso
- Se utiliza First Fit para la asignacion contigua
- Se considera un tamano de 4 bytes para los punteros
- En la asignacion enlazada se descuenta el espacio del puntero de la capacidad de cada bloque
- En la asignacion indexada se reservan bloques adicionales para almacenar los punteros
- Los bloques indice adicionales se conectan mediante punteros cuando un solo bloque indice no es suficiente
- Se utiliza `mt19937` para generar los tamanos de archivos y seleccionar archivos y posiciones de manera aleatoria
- Los eventos se ejecutan de manera secuencial para mantener un orden en las operaciones sobre el disco
- Se utiliza `chrono::steady_clock` para controlar los tiempos de la simulacion
- Se utiliza `sleep_until()` para esperar hasta el siguiente segundo sin realizar espera activa
- Se mantiene separada la logica de la simulacion de las operaciones realizadas sobre el disco
- Los bloques ocupados solamente se modifican despues de comprobar que la asignacion es posible

## Pruebas

Se han realizado pruebas en Ubuntu utilizando VMware para comprobar:

- compilacion con `-Wall -Wextra -std=c++17 -lpthread`
- ingreso y validacion de parametros
- rechazo de valores iguales a 0 cuando no estan permitidos
- rechazo de mecanismos de asignacion invalidos
- rechazo de un tamano maximo menor que el minimo
- creacion de archivos de distintos tamanos
- asignacion contigua de bloques
- asignacion enlazada de bloques
- asignacion indexada de bloques
- creacion de bloques indice adicionales
- eliminacion de archivos
- registro de bloques libres y ocupados
- acceso a posiciones logicas
- calculo de la cantidad de accesos
- calculo de fragmentacion externa
- finalizacion de la simulacion
- calculo de las estadisticas finales

### Prueba de los tres mecanismos

Para probar los tres mecanismos se utilizaron los siguientes parametros:

- disco de 1 MB
- bloques de 4 KB
- tamano minimo de archivo de 40 KB
- tamano maximo de archivo de 48 KB

Los resultados obtenidos fueron:

| Indicador | Contigua | Enlazada | Indexada |
| --- | --- | --- | --- |
| Utilizacion del disco | 92.19% | 95.70% | 98.44% |
| Archivos creados | 26 | 26 | 26 |
| Archivos eliminados | 5 | 5 | 5 |
| Archivos actuales | 21 | 21 | 21 |
| Bloques de datos | 236 | 245 | 231 |
| Bloques indice | 0 | 0 | 21 |
| Bloques ocupados | 236 | 245 | 252 |
| Bloques libres | 20 | 11 | 4 |
| Fragmentacion externa | 55.00% | 0.00% | 0.00% |
| Consultas realizadas | 5 | 5 | 5 |
| Total de accesos | 5 | 33 | 10 |
| Promedio de accesos | 1.00 | 6.60 | 2.00 |

En la asignacion contigua se obtuvo un promedio de un acceso por consulta.

En la asignacion enlazada se obtuvo una mayor cantidad de accesos debido a que es necesario recorrer los bloques mediante sus punteros.

En la asignacion indexada se obtuvo un promedio de dos accesos por consulta debido al uso de un bloque indice por archivo.

Los resultados pueden variar entre distintas ejecuciones debido a la generacion aleatoria de los archivos, las eliminaciones y las posiciones solicitadas.

### Prueba con multiples bloques indice

Tambien se realizo una prueba utilizando:

- disco de 1 MB
- bloques de 1 KB
- asignacion indexada
- tamano minimo de archivo de 257 KB
- tamano maximo de archivo de 257 KB

Cada bloque indice puede almacenar hasta 256 punteros de 4 bytes.

Como cada archivo necesita 257 bloques de datos, se deben reservar dos bloques indice por archivo.

Los resultados obtenidos fueron:

```
Utilizacion del disco: 75.88%
Archivos creados: 3
Archivos eliminados: 0
Archivos actuales: 3
Bloques de datos: 771
Bloques indice: 6
Bloques ocupados: 777/1024
Bloques libres: 247
Consultas realizadas: 0
Total de accesos: 0
Promedio de accesos: N/A
```

Se comprobo que cada archivo utiliza correctamente dos bloques indice adicionales a sus bloques de datos.

La simulacion termino antes del segundo 30, por lo que no se realizaron eliminaciones ni consultas.

### Validacion de parametros

Durante la prueba de multiples bloques indice tambien se ingresaron valores invalidos para comprobar el funcionamiento de las validaciones.

Se comprobo el rechazo de:

- tamano del disco igual a 0
- tamano del bloque igual a 0
- mecanismo de asignacion igual a 4
- tamano minimo de archivo igual a 0
- tamano maximo menor que el minimo

En todos los casos el programa solicito nuevamente el parametro correspondiente y permitio continuar despues de ingresar un valor valido.


### Acceso mediante multiples bloques indice

Se realizo una prueba adicional utilizando:

- disco de 16 MB
- bloques de 1 KB
- asignacion indexada
- tamano minimo de archivo de 768 KB
- tamano maximo de archivo de 768 KB

Para ejecutar la prueba se utilizo:

```
printf '16\n1\n3\n768\n768\n' | ./simulador > /tmp/prueba_indices.txt
```

Cada archivo utiliza 768 bloques de datos y 4 bloques indice, considerando tambien el espacio ocupado por los punteros que conectan los bloques indice.

Los resultados obtenidos fueron:

```
Utilizacion del disco: 98.95%
Archivos creados: 26
Archivos eliminados: 5
Archivos actuales: 21
Bloques de datos: 16128
Bloques indice: 84
Bloques ocupados: 16212/16384
Bloques libres: 172
Fragmentacion externa: 0.00%
Consultas realizadas: 5
Total de accesos: 14
Promedio de accesos: 2.80
```

Durante la prueba se obtuvieron cuatro consultas de tres accesos y una consulta de dos accesos.

Se comprobo que el programa puede recorrer mas de un bloque indice para localizar el bloque de datos solicitado. Tambien se verificaron las direcciones fisicas, los desplazamientos y la cantidad de accesos obtenidos.

## Estado actual

Actualmente se encuentran implementados los tres mecanismos de asignacion, la representacion logica del disco, la creacion y eliminacion periodica de archivos, el acceso a posiciones logicas, el registro de fragmentacion externa y el calculo de las estadisticas finales.

El programa fue compilado y ejecutado en Ubuntu utilizando una maquina virtual VMware.

Se realizaron pruebas de los tres mecanismos de asignacion, de la reserva de multiples bloques indice y de la validacion de parametros.

La implementacion y las pruebas principales se encuentran terminadas.

## Limitaciones

- El programa simula la asignacion de archivos, por lo que no crea archivos fisicos dentro del sistema operativo
- Se establece un limite de 1000000 de bloques para evitar un consumo excesivo de memoria
- Los eventos se ejecutan de manera secuencial dentro de un mismo hilo
- El espacio sobrante que no alcanza para formar un bloque completo no se utiliza
- Los accesos representan lecturas logicas de bloques simulados y no operaciones reales sobre un dispositivo de almacenamiento
- Los resultados pueden variar entre ejecuciones debido al uso de valores aleatorios


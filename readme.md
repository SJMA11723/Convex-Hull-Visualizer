El programa fue hecho en la versión ```C++20``` con el compilador ```g++``` en su versión

    g++.exe (Rev8, Built by MSYS2 project) 15.2.0

La librería gráfica utilizada es ```SFML``` (instalada desde ```MSYS UCRT64```, al igual que g++).

Para compilar se utiliza el comando:

    g++ -std=c++20 main.cpp -o main.exe -lsfml-graphics -lsfml-window -lsfml-system

Una vez compilado el programa, se puede editar el archivo ```in.txt``` con el siguiente formato:

    C
    n
    x_1 y_1
    x_2 y_2
    ...
    x_n y_n

donde $C$ es $0$ si NO se aceptan puntos colineales en el CH o $1$ si SÍ se aceptan colineales. El entero $n$ (posiblemente $0$) es la cantidad de puntos iniciales, seguido $n$ líneas con las coordenadas de cada punto inicial. El código acepta puntos con coordenadas float.

Una vez editado ```in.txt```, podemos ejecutar ```main.exe``` (o el equivalente en tu plataforma) y seguir las instrucciones que se muestran en pantalla.

Puedes moverte por la vista gráfica con las flechas del teclado, aumentar el zoom con la tecla ```+``` y disminuir el zoom con la tecla ```-```.

Si el algoritmo seleccionado ya terminó su ejecución y se preciona ESPACIO, entonces se imprimirán los puntos del convex hull en ```out.txt``` sobreescribiendo su contenido si existía o creando el archivo si no.

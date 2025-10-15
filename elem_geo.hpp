/**
 * Aqui estan los objetos geometricos
 * y funciones geometricas que se utilizan
 * en los algoritmos de CH.
 */

#ifndef ELEM_GEO_HPP
#define ELEM_GEO_HPP

#include <bits/stdc++.h>

using namespace std;

/*
    Estructura para operar con puntos (y vectores) en K^2
    K es un campo con tipo de dato T.
*/
template<typename T> struct point{
    T x, y;

    // operaciones vectoriales
    point<T> operator-(point<T> b)const{
        return {x - b.x, y - b.y};
    }

    point<T> operator+(point<T> b)const{
        return {x + b.x, y + b.y};
    }

    // Esto puede generar errores de precision
    bool operator==(point<T> b)const{
        return make_pair(x, y) == make_pair(b.x, b.y);
    }

    // operaciones con escalares
    point<T> operator+(T d)const{
        return {x + d, y + d};
    }

    point<T> operator-(T d)const{
        return {x - d, y - d};
    }

    point<T> operator*(T d)const{
        return {x * d, y * d};
    }

    point<T> operator/(T d)const{
        return {x / d, y / d};
    }

    // Determinante de la matriz ((this) b)
    T operator*(point<T> b){
        return x * b.y - y * b.x;
    }

    // Norma del vector. norm: K^2 -> R
    long double norm(){
        return sqrt(x * x + y * y);
    }

    // Norma al cuadrado.
    T sqnorm(){
        return x * x + y * y;
    }


    bool operator<(const point<T> &b)const{
        return make_pair(x, y) < make_pair(b.x, b.y);
    }
};

template<typename T>
ostream & operator<<(ostream &out, const point<T> &p){
    return out << '(' << p.x << ", " << p.y << ')';
}

/**
    Dado el segmento dirigido ab y un punto p:
    - Devuelve -1 si p esta a la derecha de ab.
    - Devuelve 0 si p esta alineado a ab.
    - Devuelve 1 si p esta a la izquierda de ab.
    
    Usa el area signada del paralelogramo que genera ab y ap.
*/
template<typename T>
char orientacion(point<T> a, point<T> b, point<T> p){
    T det = (b - a) * (p - a);
    if(det < 0) return -1;
    if(det == 0) return 0;
    return 1;
}

template<typename T>
bool are_collinear(point<T> a, point<T> b, point<T> c){
    return orientacion(a, b, c) == 0;
}

/**
    Funcion auxiliar de ayuda semantica.
    Dados tres puntos a, b, c, devuelve:
    - true si abc esta en (CounterClockWise <=> c izq de ab) orden
    - falso en otro caso
*/
template<typename T>
bool ccw(point<T> a, point<T> b, point<T> c, bool collinear = false){
    return orientacion(a, b, c) > 0 || (are_collinear(a, b, c) && collinear);
}

/**
    Funcion auxiliar de ayuda semantica.
    Dados tres puntos a, b, c, devuelve:
    - true si abc esta en (Clockwise <=> c der de ab) orden
    - falso en otro caso
*/
template<typename T>
bool cw(point<T> a, point<T> b, point<T> c, bool collinear = false){
    return orientacion(a, b, c) < 0 || (are_collinear(a, b, c) && collinear);
}

#endif
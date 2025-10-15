#ifndef AUX_DRAW_HPP
#define AUX_DRAW_HPP

#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>
#include "elem_geo.hpp"

using namespace std;

#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()

// Funciones para dibujar

// Encapsula una línea para que sea
// solo un objeto drawable
template<typename T> class linea : public sf::Drawable {
public:
    // Constructor
    linea(const point<T> &A, const point<T> &B, const sf::Color C1, const sf::Color C2) {
        // Asigna la posición y el color a los dos vértices que forman la línea
        L[0].position = sf::Vector2f{A.x, A.y};
        L[0].color = C1;

        L[1].position = sf::Vector2f{B.x, B.y};
        L[1].color = C2;
    }

private:
    sf::Vertex L[2];

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
        target.draw(L, 2, sf::Lines, states);
    }
};

template<typename T>
sf::CircleShape* crea_punto(const point<T> &p, const sf::Color C){
    sf::CircleShape *punto = new sf::CircleShape(4.f); // Radio de 4 píxeles
    punto->setFillColor(C);
    punto->setOrigin(4.f, 4.f); // Centrar el círculo
    punto->setPosition(sf::Vector2<T>{p.x, p.y});
    return punto;
}

template<typename T>
void dibujar_punto(const point<T> &p, const sf::Color C, sf::RenderWindow &ventana){
    sf::CircleShape punto(4.f); // Radio de 4 píxeles
    punto.setFillColor(C);
    punto.setOrigin(4.f, 4.f); // Centrar el círculo
    punto.setPosition(sf::Vector2<T>{p.x, p.y});
    ventana.draw(punto);
}

// Funcion para dibujar un conjunto de puntos
template<typename T>
void dibujar_puntos(const vector<point<T>> &puntos, const sf::Color C, sf::RenderWindow &ventana){
    // Dibuja los puntos como pequeños círculos
    for(const point<T> &p : puntos) dibujar_punto(p, C, ventana);
}

template<typename T>
void dibujar_linea(const point<T> &p, const point<T> &q, const sf::Color C, sf::RenderWindow &ventana){
    linea<T> L(p, q, C, C);
    ventana.draw(L);
}

// Función para dibujar las líneas y vértices del polígono
template<typename T>
void dibujar_poligono(const vector<point<T>> &vertices, const sf::Color C, sf::RenderWindow &ventana){
    // Dibuja los vértices
    dibujar_puntos(vertices, C, ventana);

    // Dibuja las líneas que conectan los vértices
    for(int i = 0; i + 1 < sz(vertices); ++i){
        dibujar_linea(vertices[i], vertices[i + 1], C, ventana);
    }
}

#endif
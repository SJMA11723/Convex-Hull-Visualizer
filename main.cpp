/**
* Author: Jorge Raul Tzab Lopez
* Github: https://github.com/SJMA11723
*/

#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>
#include <SFML/System/Sleep.hpp>
#include <SFML/System/Time.hpp>

#include "elem_geo.hpp"
#include "aux_draw.hpp"
#include "algoritmos_ch.hpp"

using namespace std;

const float WIDTH = 1600;
const float HEIGHT = 900;

#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()

const float RESCALE = 50;

template<typename T>
void build_algo(CH<T> *&algo, vector<point<T>> &puntos, bool collinear, const int opt_CH){
    switch(opt_CH){
        case 1:
            algo = new envuelveme_ese_regalo<T>(puntos, collinear);
            break;
        case 2:
            algo = new GSCH<T>(puntos, collinear);
            break;
        case 3:
            algo = new MCCH<T>(puntos, collinear);
            break;
    }
}

int main(){
    ifstream in("in.txt");

    // Lee si acepta colineales y puntos iniciales
    bool coll; in >> coll;
    int n; in >> n;
    set<point<float>> mset;
    vector<point<float>> puntos;
    for(int i = 0; i < n; ++i){
        float x, y; in >> x >> y;
        
        // Para quitar puntos repetidos
        if(mset.count({x * RESCALE, y * RESCALE})) continue;
        
        mset.insert({x * RESCALE, y * RESCALE});
        puntos.pb({x * RESCALE, y * RESCALE});
    }

    cout << "Collinear: " << coll << '\n';


    cout << "Elige tu algoritmo de convex hull:\n";
    cout << "\t1. Jarvis March.\n";
    cout << "\t2. Graham Scan.\n";
    cout << "\t3. Monotone Chain.\n";
    int opt_CH; cin >> opt_CH;
    string title = "Convex hull - ";
    
    // base de convex hull
    CH<float> *algoritmo = nullptr;
    switch(opt_CH){
        case 1:
            title += "Jarvis March";
            break;
        case 2:
            title += "Graham Scan";
            break;
        case 3:
            title += "Monotone Chain";
            break;
    }

    cout << "Agrega puntos con click izquierdo.\n";
    cout << "Presiona ENTER para dejar de agregar puntos.\n";
    sf::sleep(sf::milliseconds(500));

    // Entorno grafico
    sf::RenderWindow ventana(sf::VideoMode(WIDTH, HEIGHT), title);
    sf::View vista(sf::FloatRect(0, 0, WIDTH, HEIGHT));
    ventana.setFramerateLimit(60);
    ventana.requestFocus();

    bool AGREGA = true;
    vector<sf::Drawable*> pasos;
    while(ventana.isOpen()){
        sf::Event evento;

        while(ventana.pollEvent(evento)){
            if(evento.type == sf::Event::Closed)
                ventana.close();

            // Logica para avanzar al siguiente paso
            if(evento.type == sf::Event::KeyPressed){
                if(evento.key.code == sf::Keyboard::Add) vista.zoom(0.9f); // Zoom in
                if(evento.key.code == sf::Keyboard::Subtract) vista.zoom(1.1f); // Zoom out
                if(evento.key.code == sf::Keyboard::Left) vista.move(-10, 0); // Mover izquierda
                if(evento.key.code == sf::Keyboard::Right) vista.move(10, 0);  // Mover derecha
                if(evento.key.code == sf::Keyboard::Up) vista.move(0, -10); // Mover arriba
                if(evento.key.code == sf::Keyboard::Down) vista.move(0, 10);
                
                if(evento.key.code == sf::Keyboard::Enter){
                    if(AGREGA){
                        cout << "Presiona ESPACIO para ver el siguiente paso del algoritmo." << endl;
                        cout << "Presiona ESC para limpiar los puntos y reiniciar el algoritmo." << endl;
                        build_algo(algoritmo, puntos, coll, opt_CH);
                    }
                    AGREGA = false;
                }
                
                
                if(evento.key.code == sf::Keyboard::Space && !AGREGA){
                    for(sf::Drawable *d : pasos) delete d;
                    pasos = algoritmo->next_step();

                    if(algoritmo->finished){
                        ofstream out("out.txt");
                        out << "Puntos del Convex Hull:\n";
                        for(point<float> &p : algoritmo->get_CH())
                            out << p << '\n';
                        out.close();
                    }
                }

                if(evento.key.code == sf::Keyboard::Escape){
                    delete algoritmo;
                    algoritmo = nullptr;
                    AGREGA = true;
                    mset.clear();
                    puntos.clear();
                    cout << "Reiniciando...\n";
                }
            }

            // Detecta si se ha presionado un botón del raton
            if(evento.type == sf::Event::MouseButtonPressed && AGREGA){
                // Posicion del raton en pixeles
                sf::Vector2i pos_pixel = sf::Mouse::getPosition(ventana);
                
                // Posicion de pixeles a las coordenadas de la escena
                // Se utiliza por los movimientos de vista
                sf::Vector2f pos_escena = ventana.mapPixelToCoords(pos_pixel);
                point<float> p{pos_escena.x, pos_escena.y};

                // Boton izquierdo presionado (agrega punto)
                if(evento.mouseButton.button == sf::Mouse::Left){
                    if(mset.count(p) == 0){
                        puntos.pb(p);
                        mset.insert(p);
                    }
                    cout << "Click en " << p << endl;
                }
                
                // Boton izquierdo presionado (elimina punto si existe)
                if(evento.mouseButton.button == sf::Mouse::Right && sz(puntos)){
                    mset.erase(puntos.back());
                    puntos.pop_back();
                }
            }
        }

        // --- Ciclo de Dibujo ---
        ventana.clear(sf::Color::Black);
        // dibuja el conjunto de puntos
        dibujar_puntos(puntos, sf::Color::White, ventana);
        
        // dibuja el CH actual
        if(algoritmo) dibujar_poligono(algoritmo->get_CH(), sf::Color::Blue, ventana);

        // dibuja los pasos actuales
        for(sf::Drawable *d : pasos) ventana.draw(*d);
        ventana.setView(vista);
        ventana.display();
    }

    in.close();
    for(sf::Drawable *d : pasos) delete d;
    delete algoritmo;
}

// g++ -std=c++20 main.cpp -o main.exe -lsfml-graphics -lsfml-window -lsfml-system
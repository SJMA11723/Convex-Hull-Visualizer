#ifndef ALGORITMOS_CH_HPP
#define ALGORITMOS_CH_HPP

#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>
#include "elem_geo.hpp"

using namespace std;

#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()

const sf::Color red = sf::Color::Red;
const sf::Color yel = sf::Color::Yellow;


/**
    - Recibe un conjunto de puntos en K^2.
    Usamos un struct para mantener el estado actual de la
    construccion del CH y dibujar cada paso
*/
template<typename T> class CH{
    public:
    bool collinear;
    bool finished;
    virtual vector<sf::Drawable*> next_step() = 0;
    virtual vector<point<T>> & get_CH() = 0;
};

/**
    Jarvis March convex hull
    - Devuelve los indices de los puntos en el convex hull
      en CCW orden
*/
template<typename T> class envuelveme_ese_regalo : public CH<T>{
    public:
    int n;
    vector<point<T>> P, convex_hull;
    vector<bool> in_CH;
    int min_x; // punto menor lexicograficamente
    int cur_p; // ultimo punto agregado al CH
    int nxt; // candidato para agregar al CH
    int idx_ccw; // indice del punto test CCW

    envuelveme_ese_regalo(const vector<point<T>> &P, bool collinear = false){
        n = sz(P);
        in_CH.resize(n);
        this->P = P;
        this->collinear = collinear;
        this->finished = false;

        // Revisa si hay puntos vacios
        if(n) min_x = min_element(all(P)) - P.begin();
        else this->finished = true;
        idx_ccw = 0;
    }

    vector<sf::Drawable*> next_step() override {
        if(this->finished) return {};
        if(n < 3){
            this->finished = true;
            return {};
        }
        if(n == 3 && are_collinear(P[0], P[1], P[2])){
            this->finished = true;
            return {};
        }

        if(!in_CH[min_x]){
            in_CH[min_x] = true;
            convex_hull.pb(P[min_x]);
            
            // actualiza datos para encontrar el
            // siguiente vertice en el CH
            cur_p = min_x;
            nxt = (cur_p + 1) % n;
            idx_ccw = 0;

            return {crea_punto(P[min_x], sf::Color::Red)};
        }

        vector<sf::Drawable*> figures;

        if(idx_ccw < n){
            while(idx_ccw < n && ((in_CH[idx_ccw] && idx_ccw != min_x) || idx_ccw == cur_p || idx_ccw == nxt)) idx_ccw++;

            if(idx_ccw < n){
                // Agrega las comparaciones para dibujar
                //figures.pb(crea_punto(P[cur_p], red));
                figures.pb(crea_punto(P[idx_ccw], yel));
                figures.pb(crea_punto(P[nxt], red));
                figures.pb(new linea<T>(P[cur_p], P[nxt], red, red));
                figures.pb(new linea<T>(P[nxt], P[idx_ccw], yel, yel));


                if(ccw(P[cur_p], P[idx_ccw], P[nxt])){
                    nxt = idx_ccw; // mejor candidato
                } else if(are_collinear(P[cur_p], P[idx_ccw], P[nxt])){
                    if(in_CH[idx_ccw] && in_CH[nxt]){
                        nxt = min_x; // cerramos el CH
                    } else {
                        // mejor candidato cuando hay colineales en P
                        if(this->collinear && (P[idx_ccw] - P[cur_p]).sqnorm() < (P[nxt] - P[cur_p]).sqnorm()){
                            // Si acepto colineales, ignoro el mas lejano
                            nxt = idx_ccw;
                        } else if(!this->collinear && (P[idx_ccw] - P[cur_p]).sqnorm() > (P[nxt] - P[cur_p]).sqnorm()){
                            // Si no acepto colineales, ignoro el mas cercano
                            nxt = idx_ccw;
                        }
                    }
                }
                idx_ccw++;
            }
        } else if(idx_ccw == n){
            // Ya tenemos al mejor candidato, ie,
            // el siguiente vertice del CH
            convex_hull.pb(P[nxt]);
            in_CH[nxt] = true;

            if(nxt == min_x){
                this->finished = true;
            }

            // Nos preparamos para encontrar el siguiente vertice
            cur_p = nxt;
            nxt = (cur_p + 1) % n;
            idx_ccw = 0;
        }

        return figures;
    }

    vector<point<T>> & get_CH() override {
        return convex_hull;
    }
};

/**
 * Algoritmo Graham Scan estructurado
 * para devolver cada comparacion paso por paso
 * y poder acceder al convex hull en cada paso
 */
template<typename T> class GSCH : public CH<T>{
public:
    int n;
    vector<point<T>> P; // Puntos ordenados
    vector<point<T>> convex_hull;
    point<T> p0; // Pivote (el de menor 'y')
    int nxt; // Indice del punto que se esta procesando
    bool giro_ccw; // si ya se encontro un giro valido para P[idx_ccw]

    GSCH(const vector<point<T>>& P, bool collinear = false) {
        this->collinear = collinear;
        this->finished = false;
        n = P.size();
        nxt = 0;

        if(n < 3){
            this->finished = true;
            return;
        }

        // Encuentra pivote
        int min_idx = 0;
        for (int i = 1; i < n; i++) {
            if (P[i].y < P[min_idx].y || (P[i].y == P[min_idx].y && P[i].x < P[min_idx].x)) {
                min_idx = i;
            }
        }
        p0 = P[min_idx];
        
        this->P = P;
        // Mueve el pivote al principio de this->P
        swap(this->P[0], this->P[min_idx]);

        // Ordenamiento polar
        sort(this->P.begin() + 1, this->P.end(), [this](const point<T>& a, const point<T>& b){
            char o = orientacion(p0, a, b);
            if (o == 0) { // Colineales
                // El más cercano al pivote va primero
                return (p0 - a).sqnorm() < (p0 - b).sqnorm();
            }
            // El que esté más a la izquierda (menor ángulo) va primero
            return o > 0;
        });

        // invierte el orden del ultimo conjunto de puntos colineales
        // para procesar primero el mas lejano y tomar todo el conjunto
        if(this->collinear){
            int idx = sz(this->P) - 1;
            while (idx >= 0 && are_collinear(p0, this->P[idx], this->P.back())) idx--;
            reverse(this->P.begin() + idx + 1, this->P.end());
        }

        // El algoritmo empieza con 
        convex_hull.pb(this->P[0]);
        convex_hull.pb(this->P[1]);
        // nxt se inicializa para el primer punto a evaluar (tercero)
        nxt = 2;
        giro_ccw = false;
    }

    vector<sf::Drawable*> next_step() override {
        if(this->finished) return {};
        // No forma un poligono
        if(n == 3 && are_collinear(P[0], P[1], P[2])){
            this->finished = true;
            return {};
        }

        // Si ya procesamos todos los puntos, el algoritmo termina
        if(nxt >= n){
            this->finished = true;
            convex_hull.pb(convex_hull[0]);
            return {};
        }

        vector<sf::Drawable*> figures;

        if(giro_ccw || sz(convex_hull) < 2){
            // Encontramos un giro valido
            // o eliminamos hasta que nos quedo 1 punto
            // y actualizamos el CH
            convex_hull.pb(P[nxt]);
            // procesamos el siguiente punto
            nxt++;
            giro_ccw = false;
        } else if(sz(convex_hull) >= 2){
            // Buscamos un giro valido (CCW (o colineal))
            // o eliminamos el ultimo vertice en caso contrario

            point<T> top = convex_hull.back();
            point<T> prv_top = convex_hull[sz(convex_hull) - 2];

            figures.pb(crea_punto(top, red));
            figures.pb(crea_punto(P[nxt], yel));
            figures.push_back(new linea<T>(prv_top, top, red, red));
            figures.push_back(new linea<T>(top, P[nxt], yel, yel));

            // Si es un giro a la izquierda (o colineal), es valido. Terminamos el bucle.
            if(ccw(prv_top, top, P[nxt], this->collinear)){
                giro_ccw = true;
            } else {
                // Si es un giro a la derecha, 'top' es un punto interior. Lo eliminamos.
                convex_hull.pop_back();
            }
        }

        return figures;
    }

    vector<point<T>>& get_CH() override {
        return convex_hull;
    }
};

/**
 * Algoritmo Monotone Chain estructurado
 * para devolver cada comparacion paso por paso
 * y poder acceder al convex hull en cada paso
 */
template<typename T> class MCCH : public CH<T>{
public:
    /**
     * 0: Construyendo lower
     * 1: Construyendo upper
     */
    bool state = 0;

    int n;
    vector<point<T>> P;
    vector<point<T>> convex_hull;
    vector<point<T>> lower_hull;
    vector<point<T>> upper_hull;
    int nxt_vertex;
    bool giro_ccw;

    MCCH(const vector<point<T>> &P, bool collinear = false){
        this->collinear = collinear;
        this->finished = false;
        n = sz(P);
        nxt_vertex = 0;
        state = 0;
        giro_ccw = false;

        if (n < 3) {
            this->finished = true;
            return;
        }
        if(n == 3 && are_collinear(P[0], P[1], P[2])){
            this->finished = true;
            return;
        }

        // Ordenar lexicograficamente
        this->P = P;
        sort(this->P.begin(), this->P.end());
    }

    vector<sf::Drawable*> next_step() override {
        if (this->finished) return {};

        vector<sf::Drawable*> figures;

        // Construir los hull inferior y superior
        if(state == 0){
            build_hull(lower_hull, nxt_vertex, 1, figures);
            if(nxt_vertex >= n){ // Terminamos el hull inferior
                state = 1;
                nxt_vertex = n - 1; // Empezamos desde el final para el superior
            }
        } else {
            build_hull(upper_hull, nxt_vertex, -1, figures);
            if(nxt_vertex < 0){ // Terminamos el hull superior
                this->finished = true;
                
                // Unimos ambos hulls
                convex_hull = lower_hull;
                // Añade el hull superior sin el primer
                // Repetimos el ultimo vertice para dibujar
                // el CH final
                for (int i = 1; i < sz(upper_hull); ++i) {
                    convex_hull.pb(upper_hull[i]);
                }
            }
        }
        return figures;
    }

    vector<point<T>>& get_CH() override {
        if(this->finished) return convex_hull;

        // Si el algoritmo no ha terminado
        // combina el lower y upper hull
        
        convex_hull = lower_hull;
        // Añade el upper_hull sin el primer punto
        for(int i = 1; i < sz(upper_hull); ++i){
            convex_hull.push_back(upper_hull[i]);
        }
        return convex_hull;
    }

private:
    /**
     * Función auxiliar para construir paso a paso cada hull
     * step = 1 para lower (izquierda a derecha)
     * step = -1 para upper (derecha a izquierda)
     */
    void build_hull(vector<point<T>>& hull, int& nxt, int step, vector<sf::Drawable*>& figures){
        if(sz(hull) < 2){
            hull.push_back(P[nxt]);
            nxt += step;
            return;
        }

        point<T> top = hull.back();
        point<T> prv_top = hull[sz(hull) - 2];

        if(giro_ccw){
            giro_ccw = false;
            // Un giro a la izquierda (ccw > 0) es incorrecto para AMBOS cascos.
            if(ccw(prv_top, top, P[nxt], !this->collinear)){ // No se permiten colineales en el chequeo
                hull.pop_back();
            } else {
                hull.pb(P[nxt]);
                nxt += step;
            }
        } else {
            giro_ccw = true;

            figures.push_back(new linea<T>(prv_top, top, red, red));
            figures.push_back(new linea<T>(top, P[nxt], yel, yel));
            figures.push_back(crea_punto(prv_top, red));
            figures.push_back(crea_punto(top, red));
            figures.push_back(crea_punto(P[nxt], yel));
        }
    }
};

#endif
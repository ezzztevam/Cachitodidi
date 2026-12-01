#include "Jugador.h"
#include <iostream>
#include <vector>

class Diddenbloden : public Jugador {
public:
    Diddenbloden(std::string nom) : Jugador(nom) {}

    int jugar(const std::map<std::string, Marcador>& /*marcadores*/,
              const std::vector<Actuacion>& actuacionesPosibles,
              const std::vector<int>& /*dados*/,
              const Anotacion& /*resultadoPrevio*/) override {
        
        // Estrategia heurística básica:
        // 1. Si existe una victoria inmediata ("dormida"), tomarla inmediatamente.
        for (size_t i = 0; i < actuacionesPosibles.size(); ++i) {
            if (actuacionesPosibles[i].accion == "dormida") {
                //std::cout << nombre << " declara DORMIDA y gana!" << std::endl;
                return i;
            }
        }
        for(size_t i=0; i<actuacionesPosibles.size(); ++i)
        {
            if(actuacionesPosibles[i].seRespeta) return i;
        }


        int max = -1;
        int indice_nigi = -1;
        int anotar = -1;
        int indice_anotar = -1;


        for(size_t i=0; i<actuacionesPosibles.size(); ++i)
        {
            if(actuacionesPosibles[i].accion == "sobre" && actuacionesPosibles[i].anotacion.puntos > max)
            {
                max = actuacionesPosibles[i].anotacion.puntos;
                indice_nigi = i;
            }
        }

        if(indice_nigi != -1)
        {
            return indice_nigi;
        }
        for(size_t i=0; i<actuacionesPosibles.size(); ++i){
            if(actuacionesPosibles[i].anotacion.puntos > anotar && actuacionesPosibles[i].accion == "anotar")
            {
                anotar = actuacionesPosibles[i].anotacion.puntos;
                indice_anotar = i;
            }
        }

        if(indice_anotar != -1)
        {
            return indice_anotar;
        }

        for(size_t i = 0; i < actuacionesPosibles.size(); ++i)
        {
            if(actuacionesPosibles[i].accion == "anotar" && actuacionesPosibles[i].anotacion.juego == "poker" && actuacionesPosibles[i].anotacion.puntos == 45)
            {
                return i;
            }else if(actuacionesPosibles[i].accion == "anotar" && actuacionesPosibles[i].anotacion.juego == "full" && actuacionesPosibles[i].anotacion.puntos == 35)
            {
                return i;
            }else if(actuacionesPosibles[i].accion == "anotar" && actuacionesPosibles[i].anotacion.juego == "escalera" && actuacionesPosibles[i].anotacion.puntos == 25)
            {
                return i;
            }
        }




        for (size_t i = 0; i < actuacionesPosibles.size(); ++i) {
            if (actuacionesPosibles[i].accion == "anotar" && 
                actuacionesPosibles[i].anotacion.puntos >= 16){
                return i;
            }
        }

        // 3. De lo contrario, por defecto volver a lanzar dados (generalmente la primera opción de lanzamiento)
        for (size_t i = 0; i < actuacionesPosibles.size(); ++i) {
            if (actuacionesPosibles[i].accion == "lanzar") {
                return 30;
            }
        }


        // 4. Retorno de emergencia (último elemento disponible)
        return actuacionesPosibles.size() - 1;

        
    }
};

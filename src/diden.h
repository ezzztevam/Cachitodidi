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


        int max = 0;
        int anotar = 0;
        int indice_nigi = -1;
        int indice_anotar = -1;
        int tachar=-1;
        int lanzar=-1;


        for(size_t i=0; i<actuacionesPosibles.size(); ++i)
        {
            if(actuacionesPosibles[i].accion == "sobre" && actuacionesPosibles[i].anotacion.puntos > max)
            {
                max = actuacionesPosibles[i].anotacion.puntos;
                indice_nigi = i;
            }else if(actuacionesPosibles[i].anotacion.puntos > anotar && actuacionesPosibles[i].accion == "anotar")
            {
                anotar = actuacionesPosibles[i].anotacion.puntos;
                indice_anotar = i;
            }else if(actuacionesPosibles[i].accion == "anotar" && actuacionesPosibles[i].anotacion.puntos == 0 && tachar = -1)
            {
                tachar = i;
            }else if(actuacionesPosibles[i] == "lanzar" && lanzar == -1)
            {
                lanzar = i;
            }
        }

        if(max >= 16 && indice_nigi != -1) return indice_nigi;
        if(anotar >= 16 && indice_anotar != -1) return indice_anotar;
        if(lanzar != -1) return lanzar;
        if(indice_nigi != -1) return indice_nigi;
        if(indice_anotar != -1) return indice_anotar;
        if(tachar != -1) return tachar;

        // 4. Retorno de emergencia (último elemento disponible)
        return actuacionesPosibles.size() - 1;
    }
};

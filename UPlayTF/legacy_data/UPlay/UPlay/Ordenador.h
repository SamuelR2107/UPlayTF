#pragma once
#include <iostream>
#include "Cancion.h"
#include "ListaSimple.h"

using namespace std;

class Ordenador
{
public:
    Ordenador();
    ~Ordenador();

    void ordenarPorReproduccionesBubble(ListaSimple<Cancion>& listaCanciones);
    void ordenarPorDuracionSeleccion(ListaSimple<Cancion>& listaCanciones);
    void mostrarRankingReproducciones(ListaSimple<Cancion>& listaCanciones);
};

Ordenador::Ordenador()
{
}

Ordenador::~Ordenador()
{
}

void Ordenador::ordenarPorReproduccionesBubble(ListaSimple<Cancion>& listaCanciones)
{
    int n = listaCanciones.contar();

    if (n <= 1)
    {
        return;
    }

    for (int i = 1; i <= n - 1; i++)
    {
        for (int j = 1; j <= n - i; j++)
        {
            Cancion* actual = listaCanciones.obtenerPorPosicion(j);
            Cancion* siguiente = listaCanciones.obtenerPorPosicion(j + 1);

            if (actual != nullptr && siguiente != nullptr)
            {
                if (actual->getReproducciones() < siguiente->getReproducciones())
                {
                    listaCanciones.intercambiarPorPosicion(j, j + 1);
                }
            }
        }
    }
}

void Ordenador::ordenarPorDuracionSeleccion(ListaSimple<Cancion>& listaCanciones)
{
    int n = listaCanciones.contar();

    if (n <= 1)
    {
        return;
    }

    for (int i = 1; i <= n - 1; i++)
    {
        int posicionMenor = i;

        for (int j = i + 1; j <= n; j++)
        {
            Cancion* cancionMenor = listaCanciones.obtenerPorPosicion(posicionMenor);
            Cancion* cancionActual = listaCanciones.obtenerPorPosicion(j);

            if (cancionMenor != nullptr && cancionActual != nullptr)
            {
                if (cancionActual->getDuracion() < cancionMenor->getDuracion())
                {
                    posicionMenor = j;
                }
            }
        }

        if (posicionMenor != i)
        {
            listaCanciones.intercambiarPorPosicion(i, posicionMenor);
        }
    }
}

void Ordenador::mostrarRankingReproducciones(ListaSimple<Cancion>& listaCanciones)
{
    ordenarPorReproduccionesBubble(listaCanciones);

    cout << "\n=== RANKING DE CANCIONES MAS REPRODUCIDAS ===" << endl;
    listaCanciones.mostrarConNumeros();
}
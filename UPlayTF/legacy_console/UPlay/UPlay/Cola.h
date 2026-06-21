#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include "Nodo.h"

using namespace std;

template <typename T>
class Cola
{
private:
    Nodo<T>* frente;
    Nodo<T>* final;
    int cantidad;

public:
    Cola()
    {
        frente = nullptr;
        final = nullptr;
        cantidad = 0;
    }

    ~Cola()
    {
        limpiar();
    }

    bool estaVacia()
    {
        return frente == nullptr;
    }

    int contar()
    {
        return cantidad;
    }

    void encolar(T dato)
    {
        Nodo<T>* nuevo = new Nodo<T>(dato);

        if (estaVacia())
        {
            frente = nuevo;
            final = nuevo;
        }
        else
        {
            final->setSiguiente(nuevo);
            final = nuevo;
        }

        cantidad++;
    }

    T desencolar()
    {
        if (estaVacia())
        {
            cout << "La cola esta vacia." << endl;
            return T();
        }

        Nodo<T>* eliminar = frente;
        T dato = frente->getDato();

        frente = frente->getSiguiente();

        if (frente == nullptr)
        {
            final = nullptr;
        }

        delete eliminar;
        cantidad--;

        return dato;
    }

    T* verFrente()
    {
        if (estaVacia())
        {
            return nullptr;
        }

        return frente->getDatoPtr();
    }

    void mostrar()
    {
        if (estaVacia())
        {
            cout << "La cola esta vacia." << endl;
            return;
        }

        Nodo<T>* actual = frente;

        while (actual != nullptr)
        {
            actual->getDato().mostrarResumen();
            actual = actual->getSiguiente();
        }
    }

    void limpiar()
    {
        Nodo<T>* actual = frente;

        while (actual != nullptr)
        {
            Nodo<T>* eliminar = actual;
            actual = actual->getSiguiente();

            delete eliminar;
        }

        frente = nullptr;
        final = nullptr;
        cantidad = 0;
    }

    void guardarEnArchivo(string nombreArchivo)
    {
        ofstream archivo(nombreArchivo);

        if (!archivo.is_open())
        {
            cout << "No se pudo abrir el archivo." << endl;
            return;
        }

        Nodo<T>* actual = frente;

        while (actual != nullptr)
        {
            archivo << actual->getDato().convertirARegistro() << endl;
            actual = actual->getSiguiente();
        }

        archivo.close();
    }

    void cargarDesdeArchivo(string nombreArchivo)
    {
        ifstream archivo(nombreArchivo);

        if (!archivo.is_open())
        {
            cout << "No se pudo abrir el archivo." << endl;
            return;
        }

        limpiar();

        string linea;

        while (getline(archivo, linea))
        {
            if (linea != "")
            {
                T objeto;
                objeto.cargarDesdeRegistro(linea);
                encolar(objeto);
            }
        }

        archivo.close();
    }
};
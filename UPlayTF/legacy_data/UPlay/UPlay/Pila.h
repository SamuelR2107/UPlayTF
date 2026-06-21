#pragma once

#include "Reproduccion.h"
#include "Album.h"
#include "Nodo.h"

using namespace std;

template <typename T>

class Pila
{
public:

    Pila()
    {
        tope = nullptr;
        cantidad = 0;
    }

    ~Pila()
    {
        limpiar();
    }


    bool estaVacia()
    {
        return tope == nullptr;
    }

    int contar()
    {
        return cantidad;
    }

    void apilar(T dato)
    {
        Nodo<T>* nuevo = new Nodo<T>(dato);

        nuevo->setSiguiente(tope);
        tope = nuevo;

        cantidad++;
    }

    T desapilar()
    {
        if (estaVacia())
        {
            cout << "La pila esta vacia." << endl;
            return T();
        }

        Nodo<T>* eliminar = tope;
        T dato = tope->getDato();

        tope = tope->getSiguiente();

        delete eliminar;
        cantidad--;

        return dato;
    }

    T* cima()
    {
        if (estaVacia())
        {
            return nullptr;
        }

        return tope->getDatoPtr();
    }


    void mostrar()
    {
        if (estaVacia())
        {
            cout << "La pila esta vacia." << endl;
            return;
        }

        Nodo<T>* actual = tope;

        while (actual != nullptr)
        {
            actual->getDato().mostrarResumen();
            actual = actual->getSiguiente();
        }
    }



    void limpiar()
    {
        Nodo<T>* actual = tope;

        while (actual != nullptr)
        {
            Nodo<T>* eliminar = actual;
            actual = actual->getSiguiente();

            delete eliminar;
        }

        tope = nullptr;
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

        Nodo<T>* actual = tope;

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
                apilar(objeto);
            }
        }

        archivo.close();
    }


private:

	Nodo<T>* tope;
	int cantidad;
};


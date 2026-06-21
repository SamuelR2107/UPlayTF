#pragma once
#include <iostream>
#include <functional>
#include <fstream>

#include <string>
#include "Nodo.h"

using namespace std;

template <typename T>
class ListaSimple
{
private:
    Nodo<T>* cabeza;
    int cantidad;

    void mostrarRecursivoAux(Nodo<T>* actual)
    {
        if (actual == nullptr)
        {
            return;
        }

        actual->getDato().mostrarResumen();
        mostrarRecursivoAux(actual->getSiguiente());
    }

public:
    ListaSimple()
    {
        cabeza = nullptr;
        cantidad = 0;
    }

    ~ListaSimple()
    {
        limpiar();
    }






    bool estaVacia()
    {
        return cabeza == nullptr;
    }

    int contar()
    {
        return cantidad;
    }



    void agregarInicio(T dato)
    {
        Nodo<T>* nuevo = new Nodo<T>(dato);

        nuevo->setSiguiente(cabeza);
        cabeza = nuevo;

        cantidad++;
    }

    void agregarFinal(T dato)
    {
        Nodo<T>* nuevo = new Nodo<T>(dato);

        if (cabeza == nullptr)
        {
            cabeza = nuevo;
        }
        else
        {
            Nodo<T>* actual = cabeza;

            while (actual->getSiguiente() != nullptr)
            {
                actual = actual->getSiguiente();
            }

            actual->setSiguiente(nuevo);
        }

        cantidad++;
    }

    void mostrar()
    {
        if (estaVacia())
        {
            cout << "La lista esta vacia." << endl;
            return;
        }

        Nodo<T>* actual = cabeza;

        while (actual != nullptr)
        {
            actual->getDato().mostrarResumen();
            actual = actual->getSiguiente();
        }
    }

    void mostrarConNumeros()
    {
        if (estaVacia())
        {
            cout << "La lista esta vacia." << endl;
            return;
        }

        Nodo<T>* actual = cabeza;
        int numero = 1;

        while (actual != nullptr)
        {
            cout << numero << ". ";
            actual->getDato().mostrarResumen();

            actual = actual->getSiguiente();
            numero++;
        }
    }

    void mostrarRecursivo()
    {
        if (estaVacia())
        {
            cout << "La lista esta vacia." << endl;
            return;
        }

        mostrarRecursivoAux(cabeza);
    }




    T* buscarPorCodigo(string codigo)
    {
        Nodo<T>* actual = cabeza;

        while (actual != nullptr)
        {
            if (actual->getDato().esIgualPorCodigo(codigo))
            {
                return actual->getDatoPtr();
            }

            actual = actual->getSiguiente();
        }

        return nullptr;
    }



    bool existeCodigo(string codigo)
    {
        return buscarPorCodigo(codigo) != nullptr;
    }



    T* obtenerPorPosicion(int posicion)
    {
        if (posicion < 1 || posicion > cantidad)
        {
            return nullptr;
        }

        Nodo<T>* actual = cabeza;
        int contador = 1;

        while (actual != nullptr)
        {
            if (contador == posicion)
            {
                return actual->getDatoPtr();
            }

            actual = actual->getSiguiente();
            contador++;
        }

        return nullptr;
    }

    bool eliminarPorCodigo(string codigo)
    {
        if (cabeza == nullptr)
        {
            return false;
        }

        if (cabeza->getDato().esIgualPorCodigo(codigo))
        {
            Nodo<T>* eliminar = cabeza;
            cabeza = cabeza->getSiguiente();

            delete eliminar;
            cantidad--;

            return true;
        }

        Nodo<T>* actual = cabeza;

        while (actual->getSiguiente() != nullptr)
        {
            if (actual->getSiguiente()->getDato().esIgualPorCodigo(codigo))
            {
                Nodo<T>* eliminar = actual->getSiguiente();
                actual->setSiguiente(eliminar->getSiguiente());

                delete eliminar;
                cantidad--;

                return true;
            }

            actual = actual->getSiguiente();
        }

        return false;
    }




    int calcularDuracionTotal()
    {
        int suma = 0;
        Nodo<T>* actual = cabeza;

        while (actual != nullptr)
        {
            suma += actual->getDato().getDuracion();
            actual = actual->getSiguiente();
        }

        return suma;
    }




    void limpiar()
    {
        Nodo<T>* actual = cabeza;

        while (actual != nullptr)
        {
            Nodo<T>* eliminar = actual;
            actual = actual->getSiguiente();

            delete eliminar;
        }

        cabeza = nullptr;
        cantidad = 0;
    }

    void mostrarSi(function<bool(T)> condicion)
    {
        if (estaVacia())
        {
            cout << "La lista esta vacia." << endl;
            return;
        }

        Nodo<T>* actual = cabeza;
        bool encontrado = false;

        while (actual != nullptr)
        {
            if (condicion(actual->getDato()))
            {
                actual->getDato().mostrarResumen();
                encontrado = true;
            }

            actual = actual->getSiguiente();
        }

        if (!encontrado)
        {
            cout << "No se encontraron coincidencias." << endl;
        }
    }


    void guardarEnArchivo(string nombreArchivo)
    {
        ofstream archivo(nombreArchivo);

        if (!archivo.is_open())
        {
            cout << "No se pudo abrir el archivo." << endl;
            return;
        }

        Nodo<T>* actual = cabeza;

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
                agregarFinal(objeto);
            }
        }

        archivo.close();
    }

    bool intercambiarPorPosicion(int pos1, int pos2)
    {
        T* dato1 = obtenerPorPosicion(pos1);
        T* dato2 = obtenerPorPosicion(pos2);

        if (dato1 == nullptr || dato2 == nullptr) {
            return false;
        }


        T temporal1 = *dato1;

        *dato1 = *dato2;
        *dato2 = temporal1;

        return true;
 
    }

    void reemplazarPorPosicion(int posicion, T dato)
    {
        T* encontrado = obtenerPorPosicion(posicion);

        if (encontrado != nullptr)
        {
            *encontrado = dato;
        }
    }


};
#pragma once
#include <iostream>
#include <functional>
#include <fstream>

#include <string>
#include "NodoDoble.h"

using namespace std;

template <typename T>
class ListaDoble
{
private:


    NodoDoble<T>* cabeza;
    NodoDoble<T>* cola;

    int cantidad;



    void copiarDesde(const ListaDoble<T>& otra)
    {
        NodoDoble<T>* actual = otra.cabeza;

        while (actual != nullptr)
        {
            agregarFinal(actual->getDato());
            actual = actual->getSiguiente();
        }
    }


public:


    ListaDoble()
    {
        cabeza = nullptr;
        cola = nullptr;
        cantidad = 0;
    }

    ~ListaDoble()
    {
        limpiar();
    }


    ListaDoble(const ListaDoble<T>& otra)
    {
        cabeza = nullptr;
        cola = nullptr;
        cantidad = 0;

        copiarDesde(otra);
    }

   /* ListaDoble<T>& operator=(const ListaDoble<T>& otra)
    {
        if (this != &otra)
        {
            limpiar();
            copiarDesde(otra);
        }

        return *this;
    }*/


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
        NodoDoble<T>* nuevo = new NodoDoble<T>(dato);

        if (estaVacia())
        {
            cabeza = nuevo;
            cola = nuevo;
        }

        else
        {
            nuevo->setSiguiente(cabeza);
            cabeza->setAnterior(nuevo);
            cabeza = nuevo;
        }

        cantidad++;

    }

    void agregarFinal(T dato)
    {
        NodoDoble<T>* nuevo = new NodoDoble<T>(dato);

        if (estaVacia())
        {
            cabeza = nuevo;
            cola = nuevo;
        }

        else
        {
            cola->setSiguiente(nuevo);
            nuevo->setAnterior(cola);
            cola = nuevo;
        }


        cantidad++;
    }

    void mostrarInicioFin()
    {
        if (estaVacia())
        {
            cout << "La lista esta vacia." << endl;
            return;
        }

        NodoDoble<T>* actual = cabeza;

        while (actual != nullptr)
        {
            actual->getDato().mostrarResumen();
            actual = actual->getSiguiente();
        }
    }

    void mostrarFinInicio()
    {
        if (estaVacia())
        {
            cout << "La lista esta vacia." << endl;
            return;
        }

        NodoDoble<T>* actual = cola;

        while (actual != nullptr)
        {
            actual->getDato().mostrarResumen();
            actual = actual->getAnterior();
        }
    }

    void mostrarConNumeros()
    {
        if (estaVacia())
        {
            cout << "La lista esta vacia." << endl;
            return;
        }

        NodoDoble<T>* actual = cabeza;
        int numero = 1;

        while (actual != nullptr)
        {
            cout << numero << ". ";
            actual->getDato().mostrarResumen();

            actual = actual->getSiguiente();
            numero++;
        }
    }



    T* buscarPorCodigo(string codigo)
    {
        NodoDoble<T>* actual = cabeza;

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

        NodoDoble<T>* actual = cabeza;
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
        if (estaVacia())
        {
            return false;
        }

        NodoDoble<T>* actual = cabeza;

        while (actual != nullptr)
        {
            if (actual->getDato().esIgualPorCodigo(codigo))
            {
                if (actual == cabeza && actual == cola)
                {
                    cabeza = nullptr;
                    cola = nullptr;
                }
                else if (actual == cabeza)
                {
                    cabeza = cabeza->getSiguiente();
                    cabeza->setAnterior(nullptr);
                }
                else if (actual == cola)
                {
                    cola = cola->getAnterior();
                    cola->setSiguiente(nullptr);
                }
                else
                {
                    actual->getAnterior()->setSiguiente(actual->getSiguiente());
                    actual->getSiguiente()->setAnterior(actual->getAnterior());
                }

                delete actual;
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
        NodoDoble<T>* actual = cabeza;

        while (actual != nullptr)
        {
            suma += actual->getDato().getDuracion();
            actual = actual->getSiguiente();
        }

        return suma;
    }


    void ordenarPorTituloInsercion()
    {
        if (cabeza == nullptr || cabeza->getSiguiente() == nullptr)
        {
            return;
        }

        NodoDoble<T>* actual = cabeza->getSiguiente();

        while (actual != nullptr)
        {
            T valorActual = actual->getDato();
            NodoDoble<T>* anterior = actual->getAnterior();

            while (anterior != nullptr && anterior->getDato().getTitulo() > valorActual.getTitulo())
            {
                anterior->getSiguiente()->setDato(anterior->getDato());
                anterior = anterior->getAnterior();
            }

            if (anterior == nullptr)
            {
                cabeza->setDato(valorActual);
            }
            else
            {
                anterior->getSiguiente()->setDato(valorActual);
            }

            actual = actual->getSiguiente();
        }
    }


    void limpiar()
    {
        NodoDoble<T>* actual = cabeza;

        while (actual != nullptr)
        {
            NodoDoble<T>* eliminar = actual;
            actual = actual->getSiguiente();

            delete eliminar;
        }

        cabeza = nullptr;
        cola = nullptr;

        cantidad = 0;
    }

    void mostrarSi(function<bool(T)> condicion)
    {
        if (estaVacia())
        {
            cout << "La lista esta vacia." << endl;
            return;
        }

        NodoDoble<T>* actual = cabeza;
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

        NodoDoble<T>* actual = cabeza;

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

    bool reemplazarPorPosicion(int pos1, int pos2)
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
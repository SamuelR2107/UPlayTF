#pragma once

template <class T>
class NodoDoble
{
public:
    T dato;
    NodoDoble<T>* siguiente;
    NodoDoble<T>* anterior;

    NodoDoble(T valor)
    {
        dato = valor;
        siguiente = nullptr;
        anterior = nullptr;
    }
    T& getDato()
    {
        return this->dato;
    }

    T* getDatoPtr()
    {
        return &dato;
    }

    NodoDoble<T>* getSiguiente()
    {
        return this->siguiente;
    }

    NodoDoble<T>* getAnterior()
    {
        return this->anterior;
    }

    void setDato(T dato)
    {
        this->dato = dato;
    }

    void setSiguiente(NodoDoble<T>* siguiente)
    {
        this->siguiente = siguiente;
    }

    void setAnterior(NodoDoble<T>* anterior)
    {
        this->anterior = anterior;
    }
};

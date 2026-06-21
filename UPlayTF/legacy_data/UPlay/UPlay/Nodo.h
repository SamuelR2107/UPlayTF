#pragma once

template <typename T>
class Nodo
{
private:
    T dato;
    Nodo<T>* siguiente;

public:
    Nodo(T dato)
    {
        this->dato = dato;
        this->siguiente = nullptr;
    }

    T& getDato()
    {
        return this->dato;
    }

    Nodo<T>* getSiguiente()
    {
        return this->siguiente;
    }

    void setDato(T dato)
    {
        this->dato = dato;
    }

    void setSiguiente(Nodo<T>* siguiente)
    {
        this->siguiente = siguiente;
    }

    T* getDatoPtr()
    {
        return &dato;
    }
};
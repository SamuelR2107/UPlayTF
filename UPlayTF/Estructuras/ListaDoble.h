#pragma once

#include <functional>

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
			agregarFinal(actual->dato);
			actual = actual->siguiente;
		}
	}

public:
	ListaDoble()
		: cabeza(nullptr), cola(nullptr), cantidad(0)
	{
	}

	ListaDoble(const ListaDoble<T>& otra)
		: cabeza(nullptr), cola(nullptr), cantidad(0)
	{
		copiarDesde(otra);
	}

	ListaDoble<T>& operator=(const ListaDoble<T>& otra)
	{
		if (this != &otra)
		{
			limpiar();
			copiarDesde(otra);
		}

		return *this;
	}

	~ListaDoble()
	{
		limpiar();
	}

	void agregarFinal(const T& dato)
	{
		NodoDoble<T>* nuevo = new NodoDoble<T>(dato);

		if (estaVacia())
		{
			cabeza = nuevo;
			cola = nuevo;
		}
		else
		{
			nuevo->anterior = cola;
			cola->siguiente = nuevo;
			cola = nuevo;
		}

		++cantidad;
	}

	bool estaVacia() const
	{
		return cabeza == nullptr;
	}

	int contar() const
	{
		return cantidad;
	}

	void limpiar()
	{
		NodoDoble<T>* actual = cabeza;

		while (actual != nullptr)
		{
			NodoDoble<T>* siguiente = actual->siguiente;
			delete actual;
			actual = siguiente;
		}

		cabeza = nullptr;
		cola = nullptr;
		cantidad = 0;
	}

	T* obtenerPorPosicion(int posicion)
	{
		if (posicion < 0 || posicion >= cantidad)
		{
			return nullptr;
		}

		NodoDoble<T>* actual = cabeza;
		int indice = 0;

		while (actual != nullptr)
		{
			if (indice == posicion)
			{
				return &actual->dato;
			}

			actual = actual->siguiente;
			++indice;
		}

		return nullptr;
	}

	const T* obtenerPorPosicion(int posicion) const
	{
		if (posicion < 0 || posicion >= cantidad)
		{
			return nullptr;
		}

		NodoDoble<T>* actual = cabeza;
		int indice = 0;

		while (actual != nullptr)
		{
			if (indice == posicion)
			{
				return &actual->dato;
			}

			actual = actual->siguiente;
			++indice;
		}

		return nullptr;
	}

	bool eliminarPorPosicion(int posicion)
	{
		if (posicion < 0 || posicion >= cantidad)
		{
			return false;
		}

		NodoDoble<T>* actual = cabeza;
		int indice = 0;

		while (actual != nullptr && indice < posicion)
		{
			actual = actual->siguiente;
			++indice;
		}

		if (actual == nullptr)
		{
			return false;
		}

		if (actual->anterior != nullptr)
		{
			actual->anterior->siguiente = actual->siguiente;
		}
		else
		{
			cabeza = actual->siguiente;
		}

		if (actual->siguiente != nullptr)
		{
			actual->siguiente->anterior = actual->anterior;
		}
		else
		{
			cola = actual->anterior;
		}

		delete actual;
		--cantidad;
		return true;
	}

	bool eliminarSi(function<bool(T&)> condicion)
	{
		NodoDoble<T>* actual = cabeza;
		int indice = 0;

		while (actual != nullptr)
		{
			if (condicion(actual->dato))
			{
				return eliminarPorPosicion(indice);
			}

			actual = actual->siguiente;
			++indice;
		}

		return false;
	}

	bool contieneSi(function<bool(T&)> condicion)
	{
		NodoDoble<T>* actual = cabeza;
		while (actual != nullptr)
		{
			if (condicion(actual->dato))
			{
				return true;
			}

			actual = actual->siguiente;
		}

		return false;
	}

	void paraCada(function<void(T&)> accion)
	{
		NodoDoble<T>* actual = cabeza;
		while (actual != nullptr)
		{
			accion(actual->dato);
			actual = actual->siguiente;
		}
	}

	ListaDoble<T> filtrar(function<bool(T&)> condicion)
	{
		ListaDoble<T> resultado;
		NodoDoble<T>* actual = cabeza;

		while (actual != nullptr)
		{
			if (condicion(actual->dato))
			{
				resultado.agregarFinal(actual->dato);
			}

			actual = actual->siguiente;
		}

		return resultado;
	}
};

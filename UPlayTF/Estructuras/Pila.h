#pragma once

#include <functional>

using namespace std;

template <typename T>
class Pila
{
private:
	struct Nodo
	{
		T dato;
		Nodo* siguiente;

		explicit Nodo(const T& datoValor)
			: dato(datoValor), siguiente(nullptr)
		{
		}
	};

	Nodo* cimaNodo;
	int cantidad;

	void copiarDesde(const Pila<T>& otra)
	{
		if (otra.cimaNodo == nullptr)
		{
			return;
		}

		T* elementos = new T[otra.cantidad];
		Nodo* actual = otra.cimaNodo;
		int indice = 0;

		while (actual != nullptr)
		{
			elementos[indice++] = actual->dato;
			actual = actual->siguiente;
		}

		for (int posicion = indice - 1; posicion >= 0; --posicion)
		{
			apilar(elementos[posicion]);
		}

		delete[] elementos;
	}

public:
	Pila()
		: cimaNodo(nullptr), cantidad(0)
	{
	}

	Pila(const Pila<T>& otra)
		: cimaNodo(nullptr), cantidad(0)
	{
		copiarDesde(otra);
	}

	Pila<T>& operator=(const Pila<T>& otra)
	{
		if (this != &otra)
		{
			limpiar();
			copiarDesde(otra);
		}

		return *this;
	}

	~Pila()
	{
		limpiar();
	}

	void apilar(const T& dato)
	{
		Nodo* nuevo = new Nodo(dato);
		nuevo->siguiente = cimaNodo;
		cimaNodo = nuevo;
		++cantidad;
	}

	bool desapilar()
	{
		if (estaVacia())
		{
			return false;
		}

		Nodo* anterior = cimaNodo;
		cimaNodo = cimaNodo->siguiente;
		delete anterior;
		--cantidad;
		return true;
	}

	T* cima()
	{
		return cimaNodo == nullptr ? nullptr : &cimaNodo->dato;
	}

	const T* cima() const
	{
		return cimaNodo == nullptr ? nullptr : &cimaNodo->dato;
	}

	bool estaVacia() const
	{
		return cimaNodo == nullptr;
	}

	int contar() const
	{
		return cantidad;
	}

	void limpiar()
	{
		while (!estaVacia())
		{
			desapilar();
		}
	}

	void paraCada(function<void(T&)> accion)
	{
		Nodo* actual = cimaNodo;
		while (actual != nullptr)
		{
			accion(actual->dato);
			actual = actual->siguiente;
		}
	}

	T* obtenerPorPosicion(int posicion)
	{
		if (posicion < 0 || posicion >= cantidad)
		{
			return nullptr;
		}

		Nodo* actual = cimaNodo;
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

		Nodo* actual = cimaNodo;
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
};

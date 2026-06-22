#pragma once

#include <functional>

using namespace std;

template <typename T>
class Cola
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

	Nodo* frenteNodo;
	Nodo* finalNodo;
	int cantidad;

	void copiarDesde(const Cola<T>& otra)
	{
		Nodo* actual = otra.frenteNodo;
		while (actual != nullptr)
		{
			encolar(actual->dato);
			actual = actual->siguiente;
		}
	}

public:
	Cola()
		: frenteNodo(nullptr), finalNodo(nullptr), cantidad(0)
	{
	}

	Cola(const Cola<T>& otra)
		: frenteNodo(nullptr), finalNodo(nullptr), cantidad(0)
	{
		copiarDesde(otra);
	}

	Cola<T>& operator=(const Cola<T>& otra)
	{
		if (this != &otra)
		{
			limpiar();
			copiarDesde(otra);
		}

		return *this;
	}

	~Cola()
	{
		limpiar();
	}

	void encolar(const T& dato)
	{
		Nodo* nuevo = new Nodo(dato);

		if (estaVacia())
		{
			frenteNodo = nuevo;
			finalNodo = nuevo;
		}
		else
		{
			finalNodo->siguiente = nuevo;
			finalNodo = nuevo;
		}

		++cantidad;
	}

	bool desencolar()
	{
		if (estaVacia())
		{
			return false;
		}

		Nodo* anterior = frenteNodo;
		frenteNodo = frenteNodo->siguiente;
		delete anterior;
		--cantidad;

		if (frenteNodo == nullptr)
		{
			finalNodo = nullptr;
		}

		return true;
	}

	T* frente()
	{
		return frenteNodo == nullptr ? nullptr : &frenteNodo->dato;
	}

	const T* frente() const
	{
		return frenteNodo == nullptr ? nullptr : &frenteNodo->dato;
	}

	bool estaVacia() const
	{
		return frenteNodo == nullptr;
	}

	int contar() const
	{
		return cantidad;
	}

	void limpiar()
	{
		while (!estaVacia())
		{
			desencolar();
		}
	}

	void paraCada(function<void(T&)> accion)
	{
		Nodo* actual = frenteNodo;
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

		Nodo* actual = frenteNodo;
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

		Nodo* actual = frenteNodo;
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

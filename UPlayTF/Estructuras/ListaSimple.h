#pragma once

#include <functional>

using namespace std;

template <typename T>
class ListaSimple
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

	Nodo* cabeza;
	Nodo* cola;
	int cantidad;

	void copiarDesde(const ListaSimple<T>& otra)
	{
		Nodo* actual = otra.cabeza;
		while (actual != nullptr)
		{
			agregarFinal(actual->dato);
			actual = actual->siguiente;
		}
	}

public:
	ListaSimple()
		: cabeza(nullptr), cola(nullptr), cantidad(0)
	{
	}

	ListaSimple(const ListaSimple<T>& otra)
		: cabeza(nullptr), cola(nullptr), cantidad(0)
	{
		copiarDesde(otra);
	}

	ListaSimple<T>& operator=(const ListaSimple<T>& otra)
	{
		if (this != &otra)
		{
			limpiar();
			copiarDesde(otra);
		}
		return *this;
	}

	~ListaSimple()
	{
		limpiar();
	}

	void agregarFinal(const T& dato)
	{
		Nodo* nuevo = new Nodo(dato);

		if (estaVacia())
		{
			cabeza = nuevo;
			cola = nuevo;
		}
		else
		{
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
		Nodo* actual = cabeza;

		while (actual != nullptr)
		{
			Nodo* siguiente = actual->siguiente;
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

		Nodo* actual = cabeza;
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

		Nodo* actual = cabeza;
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

	void paraCada(function<void(T&)> accion)
	{
		Nodo* actual = cabeza;
		while (actual != nullptr)
		{
			accion(actual->dato);
			actual = actual->siguiente;
		}
	}

	ListaSimple<T> filtrar(function<bool(T&)> condicion)
	{
		ListaSimple<T> resultado;
		Nodo* actual = cabeza;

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

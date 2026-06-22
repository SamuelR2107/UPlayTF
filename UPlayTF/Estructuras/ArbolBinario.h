#pragma once

#include <algorithm>
#include <functional>

#include "ListaSimple.h"

using namespace std;

template <typename T>
class ArbolBinario
{
private:
	struct Nodo
	{
		T dato;
		Nodo* izquierdo;
		Nodo* derecho;

		explicit Nodo(const T& datoValor)
			: dato(datoValor), izquierdo(nullptr), derecho(nullptr)
		{
		}
	};

	Nodo* raiz;
	int cantidad;
	function<bool(const T&, const T&)> comparador;

	bool sonEquivalentes(const T& datoA, const T& datoB) const
	{
		return !comparador(datoA, datoB) && !comparador(datoB, datoA);
	}

	Nodo* insertarRecursivo(Nodo* nodo, const T& dato)
	{
		if (nodo == nullptr)
		{
			++cantidad;
			return new Nodo(dato);
		}

		if (comparador(dato, nodo->dato))
		{
			nodo->izquierdo = insertarRecursivo(nodo->izquierdo, dato);
		}
		else
		{
			nodo->derecho = insertarRecursivo(nodo->derecho, dato);
		}

		return nodo;
	}

	Nodo* buscarRecursivo(Nodo* nodo, const T& dato) const
	{
		if (nodo == nullptr)
		{
			return nullptr;
		}

		if (sonEquivalentes(dato, nodo->dato))
		{
			return nodo;
		}

		if (comparador(dato, nodo->dato))
		{
			return buscarRecursivo(nodo->izquierdo, dato);
		}

		return buscarRecursivo(nodo->derecho, dato);
	}

	void recorridoInOrdenRecursivo(Nodo* nodo, ListaSimple<T>& resultado) const
	{
		if (nodo == nullptr)
		{
			return;
		}

		recorridoInOrdenRecursivo(nodo->izquierdo, resultado);
		resultado.agregarFinal(nodo->dato);
		recorridoInOrdenRecursivo(nodo->derecho, resultado);
	}

	void recorridoPreOrdenRecursivo(Nodo* nodo, ListaSimple<T>& resultado) const
	{
		if (nodo == nullptr)
		{
			return;
		}

		resultado.agregarFinal(nodo->dato);
		recorridoPreOrdenRecursivo(nodo->izquierdo, resultado);
		recorridoPreOrdenRecursivo(nodo->derecho, resultado);
	}

	void recorridoPostOrdenRecursivo(Nodo* nodo, ListaSimple<T>& resultado) const
	{
		if (nodo == nullptr)
		{
			return;
		}

		recorridoPostOrdenRecursivo(nodo->izquierdo, resultado);
		recorridoPostOrdenRecursivo(nodo->derecho, resultado);
		resultado.agregarFinal(nodo->dato);
	}

	void limpiarRecursivo(Nodo* nodo)
	{
		if (nodo == nullptr)
		{
			return;
		}

		limpiarRecursivo(nodo->izquierdo);
		limpiarRecursivo(nodo->derecho);
		delete nodo;
	}

	int alturaRecursiva(Nodo* nodo) const
	{
		if (nodo == nullptr)
		{
			return 0;
		}

		return 1 + max(alturaRecursiva(nodo->izquierdo), alturaRecursiva(nodo->derecho));
	}

public:
	// ArbolBinario<T> es una estructura propia generica que usa recursion para insertar y recorrer.
	// El recorrido InOrden permite obtener datos ordenados. Promedio O(log n), peor caso O(n).
	explicit ArbolBinario(function<bool(const T&, const T&)> comparadorValor)
		: raiz(nullptr), cantidad(0), comparador(comparadorValor)
	{
	}

	~ArbolBinario()
	{
		limpiar();
	}

	void insertar(const T& dato)
	{
		if (!comparador)
		{
			return;
		}

		raiz = insertarRecursivo(raiz, dato);
	}

	bool estaVacio() const
	{
		return raiz == nullptr;
	}

	void limpiar()
	{
		limpiarRecursivo(raiz);
		raiz = nullptr;
		cantidad = 0;
	}

	int contar() const
	{
		return cantidad;
	}

	ListaSimple<T> recorridoInOrden() const
	{
		ListaSimple<T> resultado;
		recorridoInOrdenRecursivo(raiz, resultado);
		return resultado;
	}

	ListaSimple<T> recorridoPreOrden() const
	{
		ListaSimple<T> resultado;
		recorridoPreOrdenRecursivo(raiz, resultado);
		return resultado;
	}

	ListaSimple<T> recorridoPostOrden() const
	{
		ListaSimple<T> resultado;
		recorridoPostOrdenRecursivo(raiz, resultado);
		return resultado;
	}

	bool buscar(const T& dato) const
	{
		return buscarRecursivo(raiz, dato) != nullptr;
	}

	int altura() const
	{
		return alturaRecursiva(raiz);
	}
};

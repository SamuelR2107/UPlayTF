#pragma once

#include <algorithm>
#include <cctype>
#include <functional>
#include <string>

#include "ListaSimple.h"

using namespace std;

template <typename T>
class AVL
{
private:
	struct Nodo
	{
		string clave;
		ListaSimple<T> datos;
		Nodo* izquierdo;
		Nodo* derecho;
		int alturaNodo;

		Nodo(const string& claveValor, const T& datoValor)
			: clave(claveValor), izquierdo(nullptr), derecho(nullptr), alturaNodo(1)
		{
			datos.agregarFinal(datoValor);
		}
	};

	Nodo* raiz;
	int cantidad;
	function<string(const T&)> obtenerClave;
	function<string(const T&)> obtenerCodigo;

	string normalizarClave(string texto) const
	{
		string resultado;
		resultado.reserve(texto.size());
		bool espacioPendiente = false;

		for (size_t indice = 0; indice < texto.size(); ++indice)
		{
			unsigned char caracter = static_cast<unsigned char>(texto[indice]);

			if (isspace(caracter))
			{
				if (!resultado.empty())
				{
					espacioPendiente = true;
				}
				continue;
			}

			if (espacioPendiente)
			{
				resultado.push_back(' ');
				espacioPendiente = false;
			}

			resultado.push_back(static_cast<char>(tolower(caracter)));
		}

		return resultado;
	}

	int alturaNodoActual(Nodo* nodo) const
	{
		return nodo == nullptr ? 0 : nodo->alturaNodo;
	}

	void actualizarAltura(Nodo* nodo)
	{
		if (nodo != nullptr)
		{
			nodo->alturaNodo = 1 + max(alturaNodoActual(nodo->izquierdo), alturaNodoActual(nodo->derecho));
		}
	}

	int obtenerBalance(Nodo* nodo) const
	{
		return nodo == nullptr ? 0 : alturaNodoActual(nodo->izquierdo) - alturaNodoActual(nodo->derecho);
	}

	bool existeCodigoEnNodo(Nodo* nodo, const T& dato) const
	{
		if (nodo == nullptr || !obtenerCodigo)
		{
			return false;
		}

		const string codigoBuscado = obtenerCodigo(dato);
		for (int indice = 0; indice < nodo->datos.contar(); ++indice)
		{
			T* actual = nodo->datos.obtenerPorPosicion(indice);
			if (actual != nullptr && obtenerCodigo(*actual) == codigoBuscado)
			{
				return true;
			}
		}

		return false;
	}

	Nodo* rotacionDerecha(Nodo* nodo)
	{
		Nodo* nuevaRaiz = nodo->izquierdo;
		Nodo* subArbol = nuevaRaiz->derecho;
		nuevaRaiz->derecho = nodo;
		nodo->izquierdo = subArbol;
		actualizarAltura(nodo);
		actualizarAltura(nuevaRaiz);
		return nuevaRaiz;
	}

	Nodo* rotacionIzquierda(Nodo* nodo)
	{
		Nodo* nuevaRaiz = nodo->derecho;
		Nodo* subArbol = nuevaRaiz->izquierdo;
		nuevaRaiz->izquierdo = nodo;
		nodo->derecho = subArbol;
		actualizarAltura(nodo);
		actualizarAltura(nuevaRaiz);
		return nuevaRaiz;
	}

	Nodo* insertarRecursivo(Nodo* nodo, const T& dato)
	{
		const string claveDato = normalizarClave(obtenerClave(dato));

		if (nodo == nullptr)
		{
			++cantidad;
			return new Nodo(claveDato, dato);
		}

		if (claveDato < nodo->clave)
		{
			nodo->izquierdo = insertarRecursivo(nodo->izquierdo, dato);
		}
		else if (claveDato > nodo->clave)
		{
			nodo->derecho = insertarRecursivo(nodo->derecho, dato);
		}
		else
		{
			if (!existeCodigoEnNodo(nodo, dato))
			{
				nodo->datos.agregarFinal(dato);
				++cantidad;
			}

			return nodo;
		}

		actualizarAltura(nodo);
		const int balance = obtenerBalance(nodo);

		if (balance > 1 && claveDato < nodo->izquierdo->clave)
		{
			return rotacionDerecha(nodo);
		}

		if (balance < -1 && claveDato > nodo->derecho->clave)
		{
			return rotacionIzquierda(nodo);
		}

		if (balance > 1 && claveDato > nodo->izquierdo->clave)
		{
			nodo->izquierdo = rotacionIzquierda(nodo->izquierdo);
			return rotacionDerecha(nodo);
		}

		if (balance < -1 && claveDato < nodo->derecho->clave)
		{
			nodo->derecho = rotacionDerecha(nodo->derecho);
			return rotacionIzquierda(nodo);
		}

		return nodo;
	}

	Nodo* buscarNodoPorClave(Nodo* nodo, const string& claveBuscada) const
	{
		if (nodo == nullptr)
		{
			return nullptr;
		}

		if (claveBuscada == nodo->clave)
		{
			return nodo;
		}

		if (claveBuscada < nodo->clave)
		{
			return buscarNodoPorClave(nodo->izquierdo, claveBuscada);
		}

		return buscarNodoPorClave(nodo->derecho, claveBuscada);
	}

	void recorridoInOrdenRecursivo(Nodo* nodo, ListaSimple<T>& resultado) const
	{
		if (nodo == nullptr)
		{
			return;
		}

		recorridoInOrdenRecursivo(nodo->izquierdo, resultado);
		for (int indice = 0; indice < nodo->datos.contar(); ++indice)
		{
			T* actual = nodo->datos.obtenerPorPosicion(indice);
			if (actual != nullptr)
			{
				resultado.agregarFinal(*actual);
			}
		}
		recorridoInOrdenRecursivo(nodo->derecho, resultado);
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

public:
	// AVL<T> es una estructura propia generica con recursion, balanceo y rotaciones.
	// Insercion y busqueda mantienen O(log n) al balancearse, e InOrden devuelve datos ordenados.
	AVL(function<string(const T&)> obtenerClaveValor, function<string(const T&)> obtenerCodigoValor = function<string(const T&)>())
		: raiz(nullptr), cantidad(0), obtenerClave(obtenerClaveValor), obtenerCodigo(obtenerCodigoValor)
	{
	}

	~AVL()
	{
		limpiar();
	}

	void insertar(const T& dato)
	{
		if (!obtenerClave)
		{
			return;
		}

		raiz = insertarRecursivo(raiz, dato);
	}

	ListaSimple<T> buscarPorClave(string clave) const
	{
		ListaSimple<T> resultado;
		if (!obtenerClave)
		{
			return resultado;
		}

		Nodo* nodo = buscarNodoPorClave(raiz, normalizarClave(clave));
		if (nodo != nullptr)
		{
			return nodo->datos;
		}

		return resultado;
	}

	ListaSimple<T> recorridoInOrden() const
	{
		ListaSimple<T> resultado;
		recorridoInOrdenRecursivo(raiz, resultado);
		return resultado;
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

	int altura() const
	{
		return alturaNodoActual(raiz);
	}

	bool estaVacio() const
	{
		return raiz == nullptr;
	}
};

#pragma once

#include <cctype>
#include <string>

#include "ListaSimple.h"

using namespace std;

template <typename T>
class HashTable
{
private:
	struct NodoClave
	{
		string clave;
		ListaSimple<T> valores;
		NodoClave* siguiente;

		explicit NodoClave(const string& claveValor)
			: clave(claveValor), siguiente(nullptr)
		{
		}
	};

	NodoClave** buckets;
	int capacidad;
	int cantidadClaves;
	int cantidadElementos;

	void inicializarBuckets()
	{
		buckets = new NodoClave * [capacidad];
		for (int indice = 0; indice < capacidad; ++indice)
		{
			buckets[indice] = nullptr;
		}
	}

	void liberarBucket(NodoClave* nodo)
	{
		while (nodo != nullptr)
		{
			NodoClave* siguiente = nodo->siguiente;
			delete nodo;
			nodo = siguiente;
		}
	}

public:
	explicit HashTable(int capacidadInicial = 101)
		: buckets(nullptr),
		capacidad(capacidadInicial > 0 ? capacidadInicial : 101),
		cantidadClaves(0),
		cantidadElementos(0)
	{
		inicializarBuckets();
	}

	~HashTable()
	{
		limpiar();
		delete[] buckets;
		buckets = nullptr;
	}

	bool estaVacia() const
	{
		return cantidadClaves == 0;
	}

	int contarClaves() const
	{
		return cantidadClaves;
	}

	int contarElementos() const
	{
		return cantidadElementos;
	}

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

	unsigned int funcionHash(const string& clave) const
	{
		// Funcion hash propia tipo polinomial: mezcla cada caracter con el primo 31
		// para lograr busqueda promedio cercana a O(1) y luego limita al arreglo interno.
		const string claveNormalizada = normalizarClave(clave);
		unsigned long long acumulado = 0;

		for (size_t indice = 0; indice < claveNormalizada.size(); ++indice)
		{
			acumulado = (acumulado * 31ULL) + static_cast<unsigned char>(claveNormalizada[indice]);
		}

		return static_cast<unsigned int>(acumulado % static_cast<unsigned long long>(capacidad));
	}

	int obtenerIndice(const string& clave) const
	{
		return static_cast<int>(funcionHash(clave));
	}

	void insertar(string clave, const T& dato)
	{
		const string claveNormalizada = normalizarClave(clave);
		if (claveNormalizada.empty())
		{
			return;
		}

		const int indice = obtenerIndice(claveNormalizada);
		NodoClave* actual = buckets[indice];

		while (actual != nullptr)
		{
			if (actual->clave == claveNormalizada)
			{
				actual->valores.agregarFinal(dato);
				++cantidadElementos;
				return;
			}

			actual = actual->siguiente;
		}

		NodoClave* nuevo = new NodoClave(claveNormalizada);
		nuevo->valores.agregarFinal(dato);
		nuevo->siguiente = buckets[indice];
		buckets[indice] = nuevo;
		++cantidadClaves;
		++cantidadElementos;
	}

	ListaSimple<T> buscar(string clave) const
	{
		ListaSimple<T> resultados;
		const string claveNormalizada = normalizarClave(clave);
		if (claveNormalizada.empty())
		{
			return resultados;
		}

		const int indice = obtenerIndice(claveNormalizada);
		NodoClave* actual = buckets[indice];

		while (actual != nullptr)
		{
			if (actual->clave == claveNormalizada)
			{
				return actual->valores;
			}

			actual = actual->siguiente;
		}

		return resultados;
	}

	bool contieneClave(string clave) const
	{
		const string claveNormalizada = normalizarClave(clave);
		if (claveNormalizada.empty())
		{
			return false;
		}

		const int indice = obtenerIndice(claveNormalizada);
		NodoClave* actual = buckets[indice];

		while (actual != nullptr)
		{
			if (actual->clave == claveNormalizada)
			{
				return true;
			}

			actual = actual->siguiente;
		}

		return false;
	}

	bool eliminarClave(string clave)
	{
		const string claveNormalizada = normalizarClave(clave);
		if (claveNormalizada.empty())
		{
			return false;
		}

		const int indice = obtenerIndice(claveNormalizada);
		NodoClave* actual = buckets[indice];
		NodoClave* anterior = nullptr;

		while (actual != nullptr)
		{
			if (actual->clave == claveNormalizada)
			{
				if (anterior == nullptr)
				{
					buckets[indice] = actual->siguiente;
				}
				else
				{
					anterior->siguiente = actual->siguiente;
				}

				cantidadElementos -= actual->valores.contar();
				--cantidadClaves;
				delete actual;
				return true;
			}

			anterior = actual;
			actual = actual->siguiente;
		}

		return false;
	}

	void limpiar()
	{
		if (buckets == nullptr)
		{
			return;
		}

		for (int indice = 0; indice < capacidad; ++indice)
		{
			liberarBucket(buckets[indice]);
			buckets[indice] = nullptr;
		}

		cantidadClaves = 0;
		cantidadElementos = 0;
	}
};

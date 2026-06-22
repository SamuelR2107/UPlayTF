#pragma once

#include <functional>

using namespace std;

template <typename T>
class ListaSimple;

template <typename T>
class Heap
{
private:
	T* elementos;
	int cantidad;
	int capacidad;
	function<bool(const T&, const T&)> comparador;

	void asegurarCapacidad(int capacidadMinima)
	{
		if (capacidad >= capacidadMinima)
		{
			return;
		}

		int nuevaCapacidad = capacidad <= 0 ? 8 : capacidad;
		while (nuevaCapacidad < capacidadMinima)
		{
			nuevaCapacidad *= 2;
		}

		T* nuevosElementos = new T[nuevaCapacidad];
		for (int indice = 0; indice < cantidad; ++indice)
		{
			nuevosElementos[indice] = elementos[indice];
		}

		delete[] elementos;
		elementos = nuevosElementos;
		capacidad = nuevaCapacidad;
	}

	void copiarDesde(const Heap<T>& otro)
	{
		comparador = otro.comparador;
		asegurarCapacidad(otro.cantidad);
		cantidad = otro.cantidad;
		for (int indice = 0; indice < cantidad; ++indice)
		{
			elementos[indice] = otro.elementos[indice];
		}
	}

	void intercambiar(int indiceA, int indiceB)
	{
		T temporal = elementos[indiceA];
		elementos[indiceA] = elementos[indiceB];
		elementos[indiceB] = temporal;
	}

public:
	Heap(function<bool(const T&, const T&)> comparadorPrioridad = function<bool(const T&, const T&)>())
		: elementos(nullptr), cantidad(0), capacidad(0), comparador(comparadorPrioridad)
	{
	}

	Heap(const Heap<T>& otro)
		: elementos(nullptr), cantidad(0), capacidad(0), comparador(otro.comparador)
	{
		copiarDesde(otro);
	}

	Heap<T>& operator=(const Heap<T>& otro)
	{
		if (this != &otro)
		{
			limpiar();
			comparador = otro.comparador;
			copiarDesde(otro);
		}

		return *this;
	}

	~Heap()
	{
		delete[] elementos;
		elementos = nullptr;
		cantidad = 0;
		capacidad = 0;
	}

	void insertar(const T& dato)
	{
		asegurarCapacidad(cantidad + 1);
		elementos[cantidad] = dato;
		heapifyUp(cantidad);
		++cantidad;
	}

	T extraerMax()
	{
		if (estaVacio())
		{
			return T();
		}

		T maximo = elementos[0];
		elementos[0] = elementos[cantidad - 1];
		--cantidad;

		if (cantidad > 0)
		{
			heapifyDown(0);
		}

		return maximo;
	}

	T* obtenerMax()
	{
		return estaVacio() ? nullptr : &elementos[0];
	}

	const T* obtenerMax() const
	{
		return estaVacio() ? nullptr : &elementos[0];
	}

	bool estaVacio() const
	{
		return cantidad == 0;
	}

	int contar() const
	{
		return cantidad;
	}

	void limpiar()
	{
		cantidad = 0;
	}

	void heapifyUp(int indice)
	{
		if (comparador == nullptr)
		{
			return;
		}

		int indiceActual = indice;
		while (indiceActual > 0)
		{
			int indicePadre = (indiceActual - 1) / 2;
			if (!comparador(elementos[indiceActual], elementos[indicePadre]))
			{
				break;
			}

			intercambiar(indiceActual, indicePadre);
			indiceActual = indicePadre;
		}
	}

	void heapifyDown(int indice)
	{
		if (comparador == nullptr)
		{
			return;
		}

		int indiceActual = indice;
		while (true)
		{
			int hijoIzquierdo = (indiceActual * 2) + 1;
			int hijoDerecho = hijoIzquierdo + 1;
			int indiceMayor = indiceActual;

			if (hijoIzquierdo < cantidad && comparador(elementos[hijoIzquierdo], elementos[indiceMayor]))
			{
				indiceMayor = hijoIzquierdo;
			}

			if (hijoDerecho < cantidad && comparador(elementos[hijoDerecho], elementos[indiceMayor]))
			{
				indiceMayor = hijoDerecho;
			}

			if (indiceMayor == indiceActual)
			{
				break;
			}

			intercambiar(indiceActual, indiceMayor);
			indiceActual = indiceMayor;
		}
	}

	void construirDesdeLista(const ListaSimple<T>& lista)
	{
		limpiar();
		asegurarCapacidad(lista.contar());

		for (int indice = 0; indice < lista.contar(); ++indice)
		{
			const T* dato = lista.obtenerPorPosicion(indice);
			if (dato != nullptr)
			{
				elementos[cantidad++] = *dato;
			}
		}

		for (int indice = (cantidad / 2) - 1; indice >= 0; --indice)
		{
			heapifyDown(indice);
		}
	}

	void paraCada(function<void(T&)> accion)
	{
		for (int indice = 0; indice < cantidad; ++indice)
		{
			accion(elementos[indice]);
		}
	}

	// Heap propio generico usado como MaxHeap para priorizar canciones por reproducciones.
	// El ranking se obtiene extrayendo repetidamente el maximo, equivalente al enfoque de HeapSort.
	ListaSimple<T> heapSort()
	{
		ListaSimple<T> resultado;
		Heap<T> copia(*this);

		while (!copia.estaVacio())
		{
			resultado.agregarFinal(copia.extraerMax());
		}

		return resultado;
	}
};

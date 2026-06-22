#pragma once

#include <functional>
#include <vector>

using namespace std;

template <typename T>
class Ordenamientos
{
private:
	static int particion(vector<T>& datos, int inicio, int fin, function<bool(const T&, const T&)> comparador)
	{
		const T pivote = datos[fin];
		int indiceMenor = inicio - 1;

		for (int indice = inicio; indice < fin; ++indice)
		{
			if (comparador(datos[indice], pivote))
			{
				++indiceMenor;
				T temporal = datos[indiceMenor];
				datos[indiceMenor] = datos[indice];
				datos[indice] = temporal;
			}
		}

		T temporal = datos[indiceMenor + 1];
		datos[indiceMenor + 1] = datos[fin];
		datos[fin] = temporal;
		return indiceMenor + 1;
	}

	static void quickSortRecursivo(vector<T>& datos, int inicio, int fin, function<bool(const T&, const T&)> comparador)
	{
		if (inicio >= fin)
		{
			return;
		}

		const int pivote = particion(datos, inicio, fin, comparador);
		quickSortRecursivo(datos, inicio, pivote - 1, comparador);
		quickSortRecursivo(datos, pivote + 1, fin, comparador);
	}

	static void merge(vector<T>& datos, int izquierda, int medio, int derecha, function<bool(const T&, const T&)> comparador)
	{
		const int tamIzquierda = medio - izquierda + 1;
		const int tamDerecha = derecha - medio;

		vector<T> parteIzquierda;
		vector<T> parteDerecha;
		parteIzquierda.reserve(tamIzquierda);
		parteDerecha.reserve(tamDerecha);

		for (int indice = 0; indice < tamIzquierda; ++indice)
		{
			parteIzquierda.push_back(datos[izquierda + indice]);
		}

		for (int indice = 0; indice < tamDerecha; ++indice)
		{
			parteDerecha.push_back(datos[medio + 1 + indice]);
		}

		int indiceIzquierda = 0;
		int indiceDerecha = 0;
		int indiceDatos = izquierda;

		while (indiceIzquierda < tamIzquierda && indiceDerecha < tamDerecha)
		{
			if (comparador(parteIzquierda[indiceIzquierda], parteDerecha[indiceDerecha]))
			{
				datos[indiceDatos++] = parteIzquierda[indiceIzquierda++];
			}
			else
			{
				datos[indiceDatos++] = parteDerecha[indiceDerecha++];
			}
		}

		while (indiceIzquierda < tamIzquierda)
		{
			datos[indiceDatos++] = parteIzquierda[indiceIzquierda++];
		}

		while (indiceDerecha < tamDerecha)
		{
			datos[indiceDatos++] = parteDerecha[indiceDerecha++];
		}
	}

	static void mergeSortRecursivo(vector<T>& datos, int izquierda, int derecha, function<bool(const T&, const T&)> comparador)
	{
		if (izquierda >= derecha)
		{
			return;
		}

		const int medio = izquierda + (derecha - izquierda) / 2;
		mergeSortRecursivo(datos, izquierda, medio, comparador);
		mergeSortRecursivo(datos, medio + 1, derecha, comparador);
		merge(datos, izquierda, medio, derecha, comparador);
	}

public:
	// Ordenamientos.h implementa QuickSort, MergeSort y ShellSort propios.
	// QuickSort y MergeSort usan recursion; no se usa std::sort ni algoritmos de libreria.
	// QuickSort promedio O(n log n), peor caso O(n^2). MergeSort O(n log n). ShellSort mejora insercion con gaps.
	static void quickSort(vector<T>& datos, function<bool(const T&, const T&)> comparador)
	{
		if (datos.size() < 2 || !comparador)
		{
			return;
		}

		quickSortRecursivo(datos, 0, static_cast<int>(datos.size()) - 1, comparador);
	}

	static void mergeSort(vector<T>& datos, function<bool(const T&, const T&)> comparador)
	{
		if (datos.size() < 2 || !comparador)
		{
			return;
		}

		mergeSortRecursivo(datos, 0, static_cast<int>(datos.size()) - 1, comparador);
	}

	static void shellSort(vector<T>& datos, function<bool(const T&, const T&)> comparador)
	{
		if (datos.size() < 2 || !comparador)
		{
			return;
		}

		for (int salto = static_cast<int>(datos.size()) / 2; salto > 0; salto /= 2)
		{
			for (int indice = salto; indice < static_cast<int>(datos.size()); ++indice)
			{
				T temporal = datos[indice];
				int posicion = indice;

				while (posicion >= salto && comparador(temporal, datos[posicion - salto]))
				{
					datos[posicion] = datos[posicion - salto];
					posicion -= salto;
				}

				datos[posicion] = temporal;
			}
		}
	}
};

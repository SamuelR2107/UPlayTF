#pragma once

using namespace std;

template <typename T>
struct NodoDoble
{
	T dato;
	NodoDoble<T>* anterior;
	NodoDoble<T>* siguiente;

	explicit NodoDoble(const T& datoValor)
		: dato(datoValor), anterior(nullptr), siguiente(nullptr)
	{
	}
};

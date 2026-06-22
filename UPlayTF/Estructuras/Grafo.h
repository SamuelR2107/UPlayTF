#pragma once

#include <functional>
#include <string>

#include "ListaSimple.h"

using namespace std;

template <typename T>
struct RelacionGrafo
{
	T dato;
	string motivo;
	int profundidad;

	RelacionGrafo()
		: profundidad(0)
	{
	}

	RelacionGrafo(const T& datoValor, const string& motivoValor, int profundidadValor)
		: dato(datoValor), motivo(motivoValor), profundidad(profundidadValor)
	{
	}
};

template <typename T>
class Grafo
{
private:
	struct Arista
	{
		string destinoCodigo;
		string motivo;

		Arista()
		{
		}

		Arista(const string& destinoCodigoValor, const string& motivoValor)
			: destinoCodigo(destinoCodigoValor), motivo(motivoValor)
		{
		}
	};

	struct Vertice
	{
		T dato;
		string codigo;
		ListaSimple<Arista> aristas;

		Vertice()
		{
		}

		explicit Vertice(const T& datoValor, const string& codigoValor)
			: dato(datoValor), codigo(codigoValor)
		{
		}
	};

	ListaSimple<Vertice> vertices;
	int cantidadAristas;
	function<string(const T&)> obtenerCodigo;

	static bool contieneFragmentoMotivo(const string& motivosActuales, const string& motivoBuscado)
	{
		return motivosActuales.find(motivoBuscado) != string::npos;
	}

	Vertice* buscarVerticeInterno(const string& codigo)
	{
		for (int indice = 0; indice < vertices.contar(); ++indice)
		{
			Vertice* vertice = vertices.obtenerPorPosicion(indice);
			if (vertice != nullptr && vertice->codigo == codigo)
			{
				return vertice;
			}
		}

		return nullptr;
	}

	const Vertice* buscarVerticeInterno(const string& codigo) const
	{
		for (int indice = 0; indice < vertices.contar(); ++indice)
		{
			const Vertice* vertice = vertices.obtenerPorPosicion(indice);
			if (vertice != nullptr && vertice->codigo == codigo)
			{
				return vertice;
			}
		}

		return nullptr;
	}

	bool contieneCodigo(const ListaSimple<string>& codigos, const string& codigo) const
	{
		for (int indice = 0; indice < codigos.contar(); ++indice)
		{
			const string* codigoActual = codigos.obtenerPorPosicion(indice);
			if (codigoActual != nullptr && *codigoActual == codigo)
			{
				return true;
			}
		}

		return false;
	}

	void agregarResultado(ListaSimple<RelacionGrafo<T>>& resultados, const T& dato, const string& motivo, int profundidad)
	{
		const string codigoDato = obtenerCodigo != nullptr ? obtenerCodigo(dato) : string();
		for (int indice = 0; indice < resultados.contar(); ++indice)
		{
			RelacionGrafo<T>* resultado = resultados.obtenerPorPosicion(indice);
			if (resultado != nullptr && obtenerCodigo != nullptr && obtenerCodigo(resultado->dato) == codigoDato)
			{
				if (!contieneFragmentoMotivo(resultado->motivo, motivo))
				{
					if (!resultado->motivo.empty())
					{
						resultado->motivo += " | ";
					}

					resultado->motivo += motivo;
				}

				return;
			}
		}

		resultados.agregarFinal(RelacionGrafo<T>(dato, motivo, profundidad));
	}

	// DFS recursivo para evidenciar recursividad en el recorrido del grafo de recomendaciones.
	void dfsRecursivo(const string& codigoOrigen, int profundidadActual, int limite, ListaSimple<string>& visitados, ListaSimple<RelacionGrafo<T>>& resultados)
	{
		if (profundidadActual >= limite)
		{
			return;
		}

		Vertice* verticeOrigen = buscarVerticeInterno(codigoOrigen);
		if (verticeOrigen == nullptr)
		{
			return;
		}

		for (int indiceArista = 0; indiceArista < verticeOrigen->aristas.contar(); ++indiceArista)
		{
			Arista* arista = verticeOrigen->aristas.obtenerPorPosicion(indiceArista);
			if (arista == nullptr || contieneCodigo(visitados, arista->destinoCodigo))
			{
				continue;
			}

			Vertice* vecino = buscarVerticeInterno(arista->destinoCodigo);
			if (vecino == nullptr)
			{
				continue;
			}

			visitados.agregarFinal(arista->destinoCodigo);
			agregarResultado(resultados, vecino->dato, arista->motivo, profundidadActual + 1);
			dfsRecursivo(arista->destinoCodigo, profundidadActual + 1, limite, visitados, resultados);
		}
	}

public:
	// Grafo propio generico usado para modelar relaciones musicales entre canciones.
	explicit Grafo(function<string(const T&)> extractorCodigo = function<string(const T&)>())
		: cantidadAristas(0), obtenerCodigo(extractorCodigo)
	{
	}

	void agregarVertice(const T& dato)
	{
		if (obtenerCodigo == nullptr)
		{
			return;
		}

		const string codigo = obtenerCodigo(dato);
		if (codigo.empty() || existeVertice(codigo))
		{
			return;
		}

		vertices.agregarFinal(Vertice(dato, codigo));
	}

	void agregarArista(const string& codigoOrigen, const string& codigoDestino, const string& motivo)
	{
		if (codigoOrigen.empty() || codigoDestino.empty() || codigoOrigen == codigoDestino)
		{
			return;
		}

		Vertice* origen = buscarVerticeInterno(codigoOrigen);
		Vertice* destino = buscarVerticeInterno(codigoDestino);
		if (origen == nullptr || destino == nullptr)
		{
			return;
		}

		for (int indice = 0; indice < origen->aristas.contar(); ++indice)
		{
			Arista* arista = origen->aristas.obtenerPorPosicion(indice);
			if (arista != nullptr && arista->destinoCodigo == codigoDestino)
			{
				if (!contieneFragmentoMotivo(arista->motivo, motivo))
				{
					if (!arista->motivo.empty())
					{
						arista->motivo += " | ";
					}

					arista->motivo += motivo;
				}

				return;
			}
		}

		origen->aristas.agregarFinal(Arista(codigoDestino, motivo));
		++cantidadAristas;
	}

	bool existeVertice(const string& codigo) const
	{
		return buscarVerticeInterno(codigo) != nullptr;
	}

	ListaSimple<RelacionGrafo<T>> obtenerRelacionados(const string& codigoOrigen)
	{
		ListaSimple<RelacionGrafo<T>> relacionados;
		Vertice* origen = buscarVerticeInterno(codigoOrigen);
		if (origen == nullptr)
		{
			return relacionados;
		}

		for (int indice = 0; indice < origen->aristas.contar(); ++indice)
		{
			Arista* arista = origen->aristas.obtenerPorPosicion(indice);
			if (arista == nullptr)
			{
				continue;
			}

			Vertice* vecino = buscarVerticeInterno(arista->destinoCodigo);
			if (vecino != nullptr)
			{
				relacionados.agregarFinal(RelacionGrafo<T>(vecino->dato, arista->motivo, 1));
			}
		}

		return relacionados;
	}

	// BFS permite obtener canciones cercanas en el grafo segun artista, genero, album o playlist.
	ListaSimple<RelacionGrafo<T>> bfs(const string& codigoOrigen, int limite)
	{
		ListaSimple<RelacionGrafo<T>> resultados;
		if (limite <= 0)
		{
			return resultados;
		}

		Vertice* origen = buscarVerticeInterno(codigoOrigen);
		if (origen == nullptr)
		{
			return resultados;
		}

		ListaSimple<string> visitados;
		ListaSimple<string> colaCodigos;
		ListaSimple<int> colaProfundidades;
		visitados.agregarFinal(codigoOrigen);
		colaCodigos.agregarFinal(codigoOrigen);
		colaProfundidades.agregarFinal(0);

		for (int indiceCola = 0; indiceCola < colaCodigos.contar(); ++indiceCola)
		{
			string* codigoActual = colaCodigos.obtenerPorPosicion(indiceCola);
			int* profundidadActual = colaProfundidades.obtenerPorPosicion(indiceCola);
			if (codigoActual == nullptr || profundidadActual == nullptr || *profundidadActual >= limite)
			{
				continue;
			}

			Vertice* verticeActual = buscarVerticeInterno(*codigoActual);
			if (verticeActual == nullptr)
			{
				continue;
			}

			for (int indiceArista = 0; indiceArista < verticeActual->aristas.contar(); ++indiceArista)
			{
				Arista* arista = verticeActual->aristas.obtenerPorPosicion(indiceArista);
				if (arista == nullptr || contieneCodigo(visitados, arista->destinoCodigo))
				{
					continue;
				}

				Vertice* vecino = buscarVerticeInterno(arista->destinoCodigo);
				if (vecino == nullptr)
				{
					continue;
				}

				visitados.agregarFinal(arista->destinoCodigo);
				colaCodigos.agregarFinal(arista->destinoCodigo);
				colaProfundidades.agregarFinal(*profundidadActual + 1);
				agregarResultado(resultados, vecino->dato, arista->motivo, *profundidadActual + 1);
			}
		}

		return resultados;
	}

	ListaSimple<RelacionGrafo<T>> dfs(const string& codigoOrigen, int limite)
	{
		ListaSimple<RelacionGrafo<T>> resultados;
		if (limite <= 0 || !existeVertice(codigoOrigen))
		{
			return resultados;
		}

		ListaSimple<string> visitados;
		visitados.agregarFinal(codigoOrigen);
		dfsRecursivo(codigoOrigen, 0, limite, visitados, resultados);
		return resultados;
	}

	void limpiar()
	{
		vertices.limpiar();
		cantidadAristas = 0;
	}

	int contarVertices() const
	{
		return vertices.contar();
	}

	int contarAristas() const
	{
		return cantidadAristas;
	}
};

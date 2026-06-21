#pragma once

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Cancion
{
private:
	string codigo;
	string titulo;
	string artista;
	string album;
	string genero;
	int duracionSegundos;
	int anio;
	int reproducciones;
	string rutaPortada;
	string rutaAudio;
	bool esFavorita;

	static string convertirMinusculas(const string& texto)
	{
		string resultado = texto;
		transform(resultado.begin(), resultado.end(), resultado.begin(),
			[](unsigned char caracter) { return static_cast<char>(tolower(caracter)); });
		return resultado;
	}

public:
	Cancion()
		: duracionSegundos(0), anio(0), reproducciones(0), esFavorita(false)
	{
	}

	Cancion(
		const string& codigoValor,
		const string& tituloValor,
		const string& artistaValor,
		const string& albumValor,
		const string& generoValor,
		int duracionSegundosValor,
		int anioValor,
		int reproduccionesValor,
		const string& rutaPortadaValor,
		const string& rutaAudioValor,
		bool esFavoritaValor = false)
		: codigo(codigoValor),
		titulo(tituloValor),
		artista(artistaValor),
		album(albumValor),
		genero(generoValor),
		duracionSegundos(duracionSegundosValor),
		anio(anioValor),
		reproducciones(reproduccionesValor),
		rutaPortada(rutaPortadaValor),
		rutaAudio(rutaAudioValor),
		esFavorita(esFavoritaValor)
	{
	}

	const string& getCodigo() const { return codigo; }
	const string& getTitulo() const { return titulo; }
	const string& getArtista() const { return artista; }
	const string& getAlbum() const { return album; }
	const string& getGenero() const { return genero; }
	int getDuracionSegundos() const { return duracionSegundos; }
	int getAnio() const { return anio; }
	int getReproducciones() const { return reproducciones; }
	const string& getRutaPortada() const { return rutaPortada; }
	const string& getRutaAudio() const { return rutaAudio; }
	bool getEsFavorita() const { return esFavorita; }

	void setCodigo(const string& valor) { codigo = valor; }
	void setTitulo(const string& valor) { titulo = valor; }
	void setArtista(const string& valor) { artista = valor; }
	void setAlbum(const string& valor) { album = valor; }
	void setGenero(const string& valor) { genero = valor; }
	void setDuracionSegundos(int valor) { duracionSegundos = valor; }
	void setAnio(int valor) { anio = valor; }
	void setReproducciones(int valor) { reproducciones = valor; }
	void setRutaPortada(const string& valor) { rutaPortada = valor; }
	void setRutaAudio(const string& valor) { rutaAudio = valor; }
	void setEsFavorita(bool valor) { esFavorita = valor; }

	void aumentarReproduccion()
	{
		++reproducciones;
	}

	void alternarFavorito()
	{
		esFavorita = !esFavorita;
	}

	string convertirDuracionTexto() const
	{
		const int minutos = duracionSegundos / 60;
		const int segundos = duracionSegundos % 60;

		ostringstream salida;
		salida << setw(2) << setfill('0') << minutos
			<< ":"
			<< setw(2) << setfill('0') << segundos;
		return salida.str();
	}

	bool coincideConTexto(string texto) const
	{
		if (texto.empty())
		{
			return true;
		}

		const string consulta = convertirMinusculas(texto);
		const string tituloNormalizado = convertirMinusculas(titulo);
		const string artistaNormalizado = convertirMinusculas(artista);
		const string albumNormalizado = convertirMinusculas(album);
		const string generoNormalizado = convertirMinusculas(genero);

		return tituloNormalizado.find(consulta) != string::npos
			|| artistaNormalizado.find(consulta) != string::npos
			|| albumNormalizado.find(consulta) != string::npos
			|| generoNormalizado.find(consulta) != string::npos;
	}

	string convertirARegistro() const
	{
		ostringstream salida;
		salida
			<< codigo << "|"
			<< titulo << "|"
			<< artista << "|"
			<< album << "|"
			<< genero << "|"
			<< duracionSegundos << "|"
			<< anio << "|"
			<< reproducciones << "|"
			<< rutaPortada << "|"
			<< rutaAudio << "|"
			<< (esFavorita ? "1" : "0");
		return salida.str();
	}

	void cargarDesdeRegistro(const string& registro)
	{
		stringstream origen(registro);
		string campo;
		vector<string> campos;

		while (getline(origen, campo, '|'))
		{
			campos.push_back(campo);
		}

		if (campos.size() < 11)
		{
			return;
		}

		codigo = campos[0];
		titulo = campos[1];
		artista = campos[2];
		album = campos[3];
		genero = campos[4];
		duracionSegundos = stoi(campos[5]);
		anio = stoi(campos[6]);
		reproducciones = stoi(campos[7]);
		rutaPortada = campos[8];
		rutaAudio = campos[9];
		esFavorita = campos[10] == "1";
	}
};

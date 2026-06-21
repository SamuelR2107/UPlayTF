#pragma once

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

class Cancion
{
private:
	std::string codigo;
	std::string titulo;
	std::string artista;
	std::string album;
	std::string genero;
	int duracionSegundos;
	int anio;
	int reproducciones;
	std::string rutaPortada;
	std::string rutaAudio;
	bool esFavorita;

	static std::string convertirMinusculas(const std::string& texto)
	{
		std::string resultado = texto;
		std::transform(resultado.begin(), resultado.end(), resultado.begin(),
			[](unsigned char caracter) { return static_cast<char>(std::tolower(caracter)); });
		return resultado;
	}

public:
	Cancion()
		: duracionSegundos(0), anio(0), reproducciones(0), esFavorita(false)
	{
	}

	Cancion(
		const std::string& codigoValor,
		const std::string& tituloValor,
		const std::string& artistaValor,
		const std::string& albumValor,
		const std::string& generoValor,
		int duracionSegundosValor,
		int anioValor,
		int reproduccionesValor,
		const std::string& rutaPortadaValor,
		const std::string& rutaAudioValor,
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

	const std::string& getCodigo() const { return codigo; }
	const std::string& getTitulo() const { return titulo; }
	const std::string& getArtista() const { return artista; }
	const std::string& getAlbum() const { return album; }
	const std::string& getGenero() const { return genero; }
	int getDuracionSegundos() const { return duracionSegundos; }
	int getAnio() const { return anio; }
	int getReproducciones() const { return reproducciones; }
	const std::string& getRutaPortada() const { return rutaPortada; }
	const std::string& getRutaAudio() const { return rutaAudio; }
	bool getEsFavorita() const { return esFavorita; }

	void setCodigo(const std::string& valor) { codigo = valor; }
	void setTitulo(const std::string& valor) { titulo = valor; }
	void setArtista(const std::string& valor) { artista = valor; }
	void setAlbum(const std::string& valor) { album = valor; }
	void setGenero(const std::string& valor) { genero = valor; }
	void setDuracionSegundos(int valor) { duracionSegundos = valor; }
	void setAnio(int valor) { anio = valor; }
	void setReproducciones(int valor) { reproducciones = valor; }
	void setRutaPortada(const std::string& valor) { rutaPortada = valor; }
	void setRutaAudio(const std::string& valor) { rutaAudio = valor; }
	void setEsFavorita(bool valor) { esFavorita = valor; }

	void aumentarReproduccion()
	{
		++reproducciones;
	}

	void alternarFavorito()
	{
		esFavorita = !esFavorita;
	}

	std::string convertirDuracionTexto() const
	{
		const int minutos = duracionSegundos / 60;
		const int segundos = duracionSegundos % 60;

		std::ostringstream salida;
		salida << std::setw(2) << std::setfill('0') << minutos
			<< ":"
			<< std::setw(2) << std::setfill('0') << segundos;
		return salida.str();
	}

	bool coincideConTexto(std::string texto) const
	{
		if (texto.empty())
		{
			return true;
		}

		const std::string consulta = convertirMinusculas(texto);
		const std::string tituloNormalizado = convertirMinusculas(titulo);
		const std::string artistaNormalizado = convertirMinusculas(artista);
		const std::string albumNormalizado = convertirMinusculas(album);
		const std::string generoNormalizado = convertirMinusculas(genero);

		return tituloNormalizado.find(consulta) != std::string::npos
			|| artistaNormalizado.find(consulta) != std::string::npos
			|| albumNormalizado.find(consulta) != std::string::npos
			|| generoNormalizado.find(consulta) != std::string::npos;
	}

	std::string convertirARegistro() const
	{
		std::ostringstream salida;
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

	void cargarDesdeRegistro(const std::string& registro)
	{
		std::stringstream origen(registro);
		std::string campo;
		std::vector<std::string> campos;

		while (std::getline(origen, campo, '|'))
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
		duracionSegundos = std::stoi(campos[5]);
		anio = std::stoi(campos[6]);
		reproducciones = std::stoi(campos[7]);
		rutaPortada = campos[8];
		rutaAudio = campos[9];
		esFavorita = campos[10] == "1";
	}
};

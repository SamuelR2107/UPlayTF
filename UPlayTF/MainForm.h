#pragma once

#include "Gestores/GestorMusical.h"

namespace UPlayTF {

	using namespace System;
	using namespace System::Collections::Generic;
	using namespace System::ComponentModel;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Text;
	using namespace System::Windows::Forms;

	/// <summary>
	/// Summary for MainForm
	/// </summary>
	public ref class MainForm : public System::Windows::Forms::Form
	{
	public:
		MainForm(void)
		{
			this->gestor = nullptr;
			this->botonesSidebar = gcnew List<Button^>();
			this->textBoxBusquedaCatalogo = nullptr;
			this->buttonBuscarCatalogo = nullptr;
			this->buttonLimpiarCatalogo = nullptr;
			this->buttonReproducirCatalogo = nullptr;
			this->buttonAgregarColaCatalogo = nullptr;
			this->buttonFavoritoCatalogo = nullptr;
			this->labelOrdenCatalogo = nullptr;
			this->buttonOrdenTituloCatalogo = nullptr;
			this->buttonOrdenArtistaCatalogo = nullptr;
			this->buttonOrdenReproduccionesCatalogo = nullptr;
			this->buttonRestaurarCatalogo = nullptr;
			this->dataGridViewCatalogo = nullptr;
			this->textBoxBusquedaGeneral = nullptr;
			this->buttonBuscarGeneral = nullptr;
			this->buttonLimpiarGeneral = nullptr;
			this->buttonReproducirBusqueda = nullptr;
			this->buttonAgregarColaBusqueda = nullptr;
			this->labelEstadoBusqueda = nullptr;
			this->dataGridViewBuscar = nullptr;
			this->timerBusquedaAutomatica = nullptr;
			this->timerBusquedaPlaylistAutomatica = nullptr;
			this->panelToast = nullptr;
			this->labelToast = nullptr;
			this->buttonCerrarToast = nullptr;
			this->timerToast = nullptr;
			this->labelResumenBibliotecaCompacto = nullptr;
			this->buttonReproducirSiguienteBiblioteca = nullptr;
			this->buttonLimpiarColaBiblioteca = nullptr;
			this->buttonLimpiarHistorialBiblioteca = nullptr;
			this->labelEstadoHistorialBiblioteca = nullptr;
			this->labelEstadoColaBiblioteca = nullptr;
			this->dataGridViewHistorialBiblioteca = nullptr;
			this->dataGridViewColaBiblioteca = nullptr;
			this->textBoxNombrePlaylist = nullptr;
			this->textBoxDescripcionPlaylist = nullptr;
			this->buttonCrearPlaylist = nullptr;
			this->dataGridViewPlaylists = nullptr;
			this->labelEstadoPlaylists = nullptr;
			this->labelPlaylistSeleccionada = nullptr;
			this->labelDetallePlaylistSeleccionada = nullptr;
			this->labelEstadoCancionesPlaylist = nullptr;
			this->buttonReproducirCancionPlaylist = nullptr;
			this->buttonQuitarCancionPlaylist = nullptr;
			this->buttonEliminarPlaylist = nullptr;
			this->buttonAgregarColaPlaylist = nullptr;
			this->buttonAbrirAgregarCancionesPlaylist = nullptr;
			this->comboBoxOrdenPlaylist = nullptr;
			this->dataGridViewCancionesPlaylist = nullptr;
			this->textBoxFiltroCancionesPlaylist = nullptr;
			this->buttonFiltrarCancionesPlaylist = nullptr;
			this->buttonLimpiarCancionesPlaylist = nullptr;
			this->buttonVolverPlaylists = nullptr;
			this->buttonAgregarCancionPlaylist = nullptr;
			this->labelEstadoAgregarCancionesPlaylist = nullptr;
			this->dataGridViewCancionesDisponiblesPlaylist = nullptr;
			this->buttonReproducirFavorito = nullptr;
			this->buttonAgregarColaFavorito = nullptr;
			this->dataGridViewFavoritos = nullptr;
			this->buttonActualizarRanking = nullptr;
			this->buttonReproducirRanking = nullptr;
			this->buttonAgregarColaRanking = nullptr;
			this->dataGridViewRanking = nullptr;
			this->comboBoxCancionBaseRecomendaciones = nullptr;
			this->buttonBuscarSimilares = nullptr;
			this->buttonRecomendadasParaMi = nullptr;
			this->buttonBasadasHistorial = nullptr;
			this->buttonBasadasFavoritos = nullptr;
			this->buttonDescubrimientoRecomendacion = nullptr;
			this->buttonActualizarRecomendaciones = nullptr;
			this->buttonReproducirRecomendacion = nullptr;
			this->buttonAgregarColaRecomendacion = nullptr;
			this->buttonFavoritoRecomendacion = nullptr;
			this->labelEstadoRecomendaciones = nullptr;
			this->dataGridViewRecomendaciones = nullptr;
			this->codigosCancionBaseRecomendaciones = gcnew List<String^>();
			this->recomendacionesParaTiCache = gcnew List<RecomendacionCacheItem^>();
			this->recomendacionesDescubrimientoCache = gcnew List<RecomendacionCacheItem^>();
			this->codigosSugeridosRecientes = gcnew List<String^>();
			this->randomSiguienteInterno = gcnew Random();
			this->codigoCancionBaseRecomendaciones = String::Empty;
			this->ultimoArtistaSugeridoInterno = String::Empty;
			this->historialNavegacionSesion = gcnew List<String^>();
			this->modoRecomendacionesActual = 0;
			this->codigoPlaylistActiva = String::Empty;
			this->progresoActual = 0;
			this->duracionActual = 0;
			this->reproduciendo = false;
			this->reproduccionRealActiva = false;
			this->procesandoFinCancionReal = false;
			this->actualizandoPlaylistUI = false;
			this->volumenActual = 80;
			this->modoOrdenCatalogoActual = 0;
			this->modoOrdenPlaylistActual = 0;
			this->rachaArtistaSugeridoInterno = 0;
			this->indiceHistorialNavegacionSesion = -1;
			this->cacheRecomendacionesParaTiValida = false;
			this->cacheRecomendacionesDescubrimientoValida = false;

			InitializeComponent();
			this->trackBarVolumenReproductor->Value = this->volumenActual;
			inicializarGestor();
			configurarEstiloBase();
			actualizarEstadoReproductor();
			mostrarInicio();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MainForm()
		{
			this->!MainForm();

			if (components)
			{
				delete components;
			}
		}

		!MainForm()
		{
			detenerAudioReal();

			if (this->gestor != nullptr)
			{
				delete this->gestor;
				this->gestor = nullptr;
			}
		}

	private:
		ref struct EstadoVistaTabla
		{
			int primeraFilaVisible;
			int filaActual;
			int desplazamientoHorizontal;
			System::String^ codigoSeleccionado;

			EstadoVistaTabla()
			{
				primeraFilaVisible = -1;
				filaActual = -1;
				desplazamientoHorizontal = 0;
				codigoSeleccionado = System::String::Empty;
			}
		};

		ref struct RecomendacionCacheItem
		{
			System::String^ codigo;
			System::String^ motivo;

			RecomendacionCacheItem()
			{
				codigo = System::String::Empty;
				motivo = System::String::Empty;
			}

			RecomendacionCacheItem(System::String^ codigoValor, System::String^ motivoValor)
			{
				codigo = codigoValor == nullptr ? System::String::Empty : codigoValor;
				motivo = motivoValor == nullptr ? System::String::Empty : motivoValor;
			}
		};

		System::ComponentModel::Container^ components;
		System::Windows::Forms::Panel^ panelSidebar;
		System::Windows::Forms::Panel^ panelContenido;
		System::Windows::Forms::Panel^ panelReproductor;
		System::Windows::Forms::Panel^ panelDivisionSidebar;
		System::Windows::Forms::Panel^ panelSeparadorConfiguracion;
		System::Windows::Forms::PictureBox^ pictureBoxMarca;
		System::Windows::Forms::PictureBox^ pictureBoxPortadaReproductor;
		System::Windows::Forms::Label^ labelMarca;
		System::Windows::Forms::Label^ labelUsuario;
		System::Windows::Forms::Button^ buttonInicio;
		System::Windows::Forms::Button^ buttonBuscar;
		System::Windows::Forms::Button^ buttonCatalogo;
		System::Windows::Forms::Button^ buttonBiblioteca;
		System::Windows::Forms::Button^ buttonPlaylists;
		System::Windows::Forms::Button^ buttonFavoritos;
		System::Windows::Forms::Button^ buttonRanking;
		System::Windows::Forms::Button^ buttonRecomendaciones;
		System::Windows::Forms::Button^ buttonConfiguracion;
		System::Windows::Forms::Label^ labelEstadoReproductor;
		System::Windows::Forms::Label^ labelDetalleReproductor;
		System::Windows::Forms::Label^ labelTiempoActualReproductor;
		System::Windows::Forms::Label^ labelDuracionTotalReproductor;
		System::Windows::Forms::Label^ labelVolumenReproductor;
		System::Windows::Forms::Label^ labelColaReproductor;
		System::Windows::Forms::Button^ buttonAnterior;
		System::Windows::Forms::Button^ buttonPlayPause;
		System::Windows::Forms::Button^ buttonSiguiente;
		System::Windows::Forms::Button^ buttonFavoritoReproductor;
		System::Windows::Forms::ProgressBar^ progressBarReproduccion;
		System::Windows::Forms::TrackBar^ trackBarVolumenReproductor;
		System::Windows::Forms::Timer^ timerReproduccion;
		System::Windows::Forms::Panel^ panelToast;
		System::Windows::Forms::Label^ labelToast;
		System::Windows::Forms::Button^ buttonCerrarToast;
		System::Windows::Forms::Timer^ timerToast;
		System::Collections::Generic::List<System::Windows::Forms::Button^>^ botonesSidebar;
		System::Windows::Forms::Button^ botonSidebarActivo;
		System::Collections::Generic::List<System::String^>^ historialNavegacionSesion;
		int indiceHistorialNavegacionSesion;

		System::Windows::Forms::TextBox^ textBoxBusquedaCatalogo;
		System::Windows::Forms::Button^ buttonBuscarCatalogo;
		System::Windows::Forms::Button^ buttonLimpiarCatalogo;
		System::Windows::Forms::Button^ buttonReproducirCatalogo;
		System::Windows::Forms::Button^ buttonAgregarColaCatalogo;
		System::Windows::Forms::Button^ buttonFavoritoCatalogo;
		System::Windows::Forms::Label^ labelOrdenCatalogo;
		System::Windows::Forms::Button^ buttonOrdenTituloCatalogo;
		System::Windows::Forms::Button^ buttonOrdenArtistaCatalogo;
		System::Windows::Forms::Button^ buttonOrdenReproduccionesCatalogo;
		System::Windows::Forms::Button^ buttonRestaurarCatalogo;
		System::Windows::Forms::DataGridView^ dataGridViewCatalogo;

		System::Windows::Forms::TextBox^ textBoxBusquedaGeneral;
		System::Windows::Forms::Button^ buttonBuscarGeneral;
		System::Windows::Forms::Button^ buttonLimpiarGeneral;
		System::Windows::Forms::Button^ buttonReproducirBusqueda;
		System::Windows::Forms::Button^ buttonAgregarColaBusqueda;
		System::Windows::Forms::Label^ labelEstadoBusqueda;
		System::Windows::Forms::DataGridView^ dataGridViewBuscar;
		System::Windows::Forms::Timer^ timerBusquedaAutomatica;
		System::Windows::Forms::Timer^ timerBusquedaPlaylistAutomatica;

		System::Windows::Forms::Label^ labelResumenBibliotecaCompacto;
		System::Windows::Forms::Button^ buttonReproducirSiguienteBiblioteca;
		System::Windows::Forms::Button^ buttonLimpiarColaBiblioteca;
		System::Windows::Forms::Button^ buttonLimpiarHistorialBiblioteca;
		System::Windows::Forms::Label^ labelEstadoHistorialBiblioteca;
		System::Windows::Forms::Label^ labelEstadoColaBiblioteca;
		System::Windows::Forms::DataGridView^ dataGridViewHistorialBiblioteca;
		System::Windows::Forms::DataGridView^ dataGridViewColaBiblioteca;

		System::Windows::Forms::Panel^ panelCrearPlaylistFormulario;
		System::Windows::Forms::Panel^ panelCampoNombrePlaylist;
		System::Windows::Forms::TextBox^ textBoxNombrePlaylist;
		System::Windows::Forms::TextBox^ textBoxDescripcionPlaylist;
		System::Windows::Forms::Button^ buttonCrearPlaylist;
		System::Windows::Forms::FlowLayoutPanel^ flowLayoutPanelPlaylists;
		System::Windows::Forms::Panel^ panelTarjetasPlaylists;
		System::Windows::Forms::DataGridView^ dataGridViewPlaylists;
		System::Windows::Forms::Label^ labelEstadoPlaylists;
		System::Windows::Forms::Button^ buttonVolverDetallePlaylist;
		System::Windows::Forms::Label^ labelPlaylistSeleccionada;
		System::Windows::Forms::Label^ labelDetallePlaylistSeleccionada;
		System::Windows::Forms::Label^ labelEstadoCancionesPlaylist;
		System::Windows::Forms::Button^ buttonReproducirCancionPlaylist;
		System::Windows::Forms::Button^ buttonQuitarCancionPlaylist;
		System::Windows::Forms::Button^ buttonEliminarPlaylist;
		System::Windows::Forms::Button^ buttonAgregarColaPlaylist;
		System::Windows::Forms::Button^ buttonAbrirAgregarCancionesPlaylist;
		System::Windows::Forms::ComboBox^ comboBoxOrdenPlaylist;
		System::Windows::Forms::DataGridView^ dataGridViewCancionesPlaylist;
		System::Windows::Forms::TextBox^ textBoxFiltroCancionesPlaylist;
		System::Windows::Forms::Button^ buttonFiltrarCancionesPlaylist;
		System::Windows::Forms::Button^ buttonLimpiarCancionesPlaylist;
		System::Windows::Forms::Button^ buttonVolverPlaylists;
		System::Windows::Forms::Button^ buttonAgregarCancionPlaylist;
		System::Windows::Forms::Label^ labelEstadoAgregarCancionesPlaylist;
		System::Windows::Forms::DataGridView^ dataGridViewCancionesDisponiblesPlaylist;

		System::Windows::Forms::Button^ buttonReproducirFavorito;
		System::Windows::Forms::Button^ buttonAgregarColaFavorito;
		System::Windows::Forms::DataGridView^ dataGridViewFavoritos;
		System::Windows::Forms::Button^ buttonActualizarRanking;
		System::Windows::Forms::Button^ buttonReproducirRanking;
		System::Windows::Forms::Button^ buttonAgregarColaRanking;
		System::Windows::Forms::Label^ labelMetricasRanking;
		System::Windows::Forms::Label^ labelEstadoRanking;
		System::Windows::Forms::TableLayoutPanel^ layoutPodioRanking;
		System::Windows::Forms::DataGridView^ dataGridViewRanking;
		System::Windows::Forms::ComboBox^ comboBoxCancionBaseRecomendaciones;
		System::Windows::Forms::Button^ buttonBuscarSimilares;
		System::Windows::Forms::Button^ buttonRecomendadasParaMi;
		System::Windows::Forms::Button^ buttonBasadasHistorial;
		System::Windows::Forms::Button^ buttonBasadasFavoritos;
		System::Windows::Forms::Button^ buttonDescubrimientoRecomendacion;
		System::Windows::Forms::Button^ buttonActualizarRecomendaciones;
		System::Windows::Forms::Button^ buttonReproducirRecomendacion;
		System::Windows::Forms::Button^ buttonAgregarColaRecomendacion;
		System::Windows::Forms::Button^ buttonFavoritoRecomendacion;
		System::Windows::Forms::Label^ labelEstadoRecomendaciones;
		System::Windows::Forms::DataGridView^ dataGridViewRecomendaciones;
		System::Collections::Generic::List<System::String^>^ codigosCancionBaseRecomendaciones;
		System::Collections::Generic::List<RecomendacionCacheItem^>^ recomendacionesParaTiCache;
		System::Collections::Generic::List<RecomendacionCacheItem^>^ recomendacionesDescubrimientoCache;
		System::Collections::Generic::List<System::String^>^ codigosSugeridosRecientes;
		System::Random^ randomSiguienteInterno;

		GestorMusical* gestor;
		System::String^ codigoPlaylistActiva;
		System::String^ codigoCancionBaseRecomendaciones;
		System::String^ ultimoArtistaSugeridoInterno;
		int modoRecomendacionesActual;
		int progresoActual;
		int duracionActual;
		int volumenActual;
		bool reproduciendo;
		bool reproduccionRealActiva;
		bool procesandoFinCancionReal;
		bool actualizandoPlaylistUI;
		int modoOrdenCatalogoActual;
		int modoOrdenPlaylistActual;
		int rachaArtistaSugeridoInterno;
		bool cacheRecomendacionesParaTiValida;
		bool cacheRecomendacionesDescubrimientoValida;

		void inicializarGestor();
		void configurarEstiloBase();
		void configurarMarcaSidebar();
		void aplicarEstiloSidebar(System::Windows::Forms::Button^ boton, bool esActivo, bool esHover);
		void aplicarHoverBoton(System::Windows::Forms::Button^ boton, System::Drawing::Color colorNormal, System::Drawing::Color colorHover);
		void estilizarBotonPrincipal(System::Windows::Forms::Button^ boton);
		void estilizarBotonSecundario(System::Windows::Forms::Button^ boton);
		void estilizarBotonCuidado(System::Windows::Forms::Button^ boton);
		System::String^ obtenerRutaPortada(System::String^ album, System::String^ titulo, System::String^ artista);
		System::Drawing::Image^ cargarImagenSegura(System::String^ ruta);
		System::String^ convertirSegundosATexto(int segundos);
		System::String^ obtenerTextoAnterior();
		System::String^ obtenerTextoPlayPausa(bool estaReproduciendo);
		System::String^ obtenerTextoSiguiente();
		System::String^ obtenerTextoFavorito(bool esFavorita);
		System::String^ obtenerRutaAudioCancion(const ::Cancion& cancion);
		int obtenerDuracionMp3Segundos(System::String^ rutaAudio);
		void sincronizarDuracionesConMP3();
		void aplicarVolumenAudioReal();
		void sincronizarDuracionCancionEnColecciones(const ::Cancion& cancionActualizada);
		bool reproducirAudioReal(System::String^ rutaAudio, const ::Cancion& cancion);
		void detenerAudioReal();
		void actualizarProgresoAudioReal();
		int obtenerDuracionAudioRealSegundos();
		int obtenerPosicionAudioRealSegundos();
		System::String^ consultarEstadoAudioReal();
		bool ejecutarComandoMci(System::String^ comando, System::Text::StringBuilder^ respuesta);
		void actualizarTiempoReproductor();
		void actualizarBotonActivo(System::Windows::Forms::Button^ botonActivo);
		void actualizarEstadoReproductor();
		void actualizarPantallasCanciones();
		void reiniciarContextoSiguienteInterno();
		void registrarCancionSugeridaInterna(const ::Cancion& cancion);
		bool codigoFueSugeridoRecientemente(const std::string& codigo);
		void agregarCodigoCandidatoUnico(System::Collections::Generic::List<System::String^>^ lista, const std::string& codigo);
		std::string elegirCodigoAleatorio(System::Collections::Generic::List<System::String^>^ lista);
		bool codigoFueReproducidoRecientemente(const std::string& codigo, int limite);
		std::string obtenerCodigoSiguienteSugerido();
		void registrarCancionEnHistorialNavegacion(const std::string& codigo);
		bool finalizarReproduccionActual(bool registrarEnHistorialNavegacion, bool reiniciarContextoSiguiente, bool registrarComoSugerida);
		bool reproducirAnteriorDisponible(bool mostrarMensajeSiNoHay);
		bool reproducirSiguienteDisponible(bool mostrarMensajeSiNoHay);
		void reiniciarControlesDinamicos();
		void iniciarReproduccionActual();
		void pausarReproduccion();
		void reanudarReproduccion();
		void detenerReproduccion();
		void mostrarToast(System::String^ mensaje);
		void ocultarToast();
		void actualizarPosicionToast();
		void actualizarEstadoBusqueda(System::String^ mensaje);
		void actualizarEstadoAgregarCancionesPlaylist(System::String^ mensaje, bool esExito);

		System::String^ convertirAStringClr(const std::string& texto);
		std::string convertirAStdString(System::String^ texto);
		std::string obtenerTextoSeguro(System::Windows::Forms::TextBox^ cuadroTexto);
		std::string obtenerCodigoSeleccionado(System::Windows::Forms::DataGridView^ tabla);
		std::string obtenerCodigoPlaylistSeleccionada();
		System::String^ obtenerNombrePlaylistActiva();
		EstadoVistaTabla^ capturarEstadoTabla(System::Windows::Forms::DataGridView^ tabla);
		void restaurarEstadoTabla(System::Windows::Forms::DataGridView^ tabla, EstadoVistaTabla^ estado);

		void estilizarTabla(System::Windows::Forms::DataGridView^ tabla);
		void configurarTablaCanciones(System::Windows::Forms::DataGridView^ tabla);
		void configurarTablaPlaylists(System::Windows::Forms::DataGridView^ tabla);
		void configurarTablaHistorial(System::Windows::Forms::DataGridView^ tabla);
		void configurarTablaCola(System::Windows::Forms::DataGridView^ tabla);
		void configurarTablaRanking(System::Windows::Forms::DataGridView^ tabla);
		void configurarTablaRecomendaciones(System::Windows::Forms::DataGridView^ tabla);
		void agregarCancionATabla(System::Windows::Forms::DataGridView^ tabla, const ::Cancion& cancion);
		void agregarReproduccionATabla(System::Windows::Forms::DataGridView^ tabla, const ::Reproduccion& reproduccion);
		void agregarCancionColaATabla(System::Windows::Forms::DataGridView^ tabla, const ::Cancion& cancion);
		void agregarCancionRankingATabla(System::Windows::Forms::DataGridView^ tabla, int puesto, const ::Cancion& cancion);
		void agregarRecomendacionATabla(System::Windows::Forms::DataGridView^ tabla, const ::RecomendacionCancion& recomendacion);
		void poblarTablaCanciones(System::Windows::Forms::DataGridView^ tabla, ListaSimple<::Cancion>& lista);
		void poblarTablaCanciones(System::Windows::Forms::DataGridView^ tabla, ListaDoble<::Cancion>& lista);
		ListaSimple<::Cancion> obtenerCancionesCatalogoSegunOrdenActual();
		void cargarCatalogoEnTabla(const std::string& filtro);
		void cargarBusquedaEnTabla(const std::string& filtro);
		void cargarRankingEnTabla();
		void cargarVistaRanking();
		void actualizarMetricasRanking(ListaSimple<::Cancion>& ranking, ListaSimple<::Cancion>& cancionesCatalogo);
		void cargarPodioRanking(ListaSimple<::Cancion>& ranking);
		System::Windows::Forms::Panel^ crearTarjetaPodioRanking(int puesto, ::Cancion* cancion);
		void cargarCancionesBaseRecomendaciones();
		void cargarRecomendacionesEnTabla(ListaSimple<::RecomendacionCancion> recomendaciones, System::String^ mensaje);
		void guardarCacheRecomendaciones(System::Collections::Generic::List<RecomendacionCacheItem^>^ destino, ListaSimple<::RecomendacionCancion>& recomendaciones);
		void mostrarRecomendacionesDesdeCache(System::Collections::Generic::List<RecomendacionCacheItem^>^ cache, System::String^ mensaje);
		void invalidarCacheRecomendaciones();
		void recargarRecomendacionesActuales();
		void actualizarFiltroRecomendacionesVisual();
		System::String^ obtenerMotivoRecomendacionVisible(const ::RecomendacionCancion& recomendacion);
		void cargarPlaylistsEnTabla();
		void cargarCardsPlaylists();
		void actualizarLayoutCardsPlaylists();
		void cargarCancionesPlaylistEnTabla(const std::string& codigoPlaylist);
		void cargarCancionesDisponiblesPlaylistEnTabla(const std::string& filtro);
		void ejecutarBusquedaCancionesPlaylist(const std::string& filtro);
		System::Windows::Forms::Panel^ crearTarjetaPlaylist(::Playlist* playlist);
		System::String^ construirResumenPlaylist(::Playlist* playlist);
		System::String^ obtenerRutaPortadaPlaylist(::Playlist* playlist);
		void mostrarDetallePlaylist();
		void cargarFavoritosEnTabla();
		void cargarHistorialEnTabla();
		void cargarColaEnTabla();
		void actualizarResumenBiblioteca();
		void actualizarOrdenCatalogoVisual();
		void actualizarLayoutCrearPlaylist();
		void reproducirCancionSeleccionada(System::Windows::Forms::DataGridView^ tabla);
		void reproducirPlaylistSeleccionada();
		void reproducirCancionPlaylistSeleccionada();
		void reproducirListaRecomendacionesActual();
		bool actualizarFavoritoEnTablaPorCodigo(System::Windows::Forms::DataGridView^ tabla, const std::string& codigo, bool esFavorita, bool seleccionarFila);
		void sincronizarFavoritoVisualPorCodigo(const std::string& codigo);
		bool alternarFavoritoDesdeCelda(System::Windows::Forms::DataGridView^ tabla, int indiceFila, int indiceColumna);
		void alternarFavoritoSeleccionado(System::Windows::Forms::DataGridView^ tabla);
		void agregarCancionAPlaylistSeleccionada();
		void quitarCancionDePlaylistSeleccionada();
		void agregarCancionSeleccionadaACola(System::Windows::Forms::DataGridView^ tabla);
		void reproducirSiguienteDesdeCola();

		void limpiarPanelContenido();
		void mostrarPantallaSimple(String^ titulo, String^ descripcion, String^ textoPlaceholder);
		System::Windows::Forms::Button^ crearBotonSidebar(String^ texto, System::EventHandler^ controlador);
		System::Windows::Forms::Button^ crearBotonAccion(String^ texto, System::EventHandler^ controlador, bool usarAcento);
		System::Windows::Forms::Panel^ crearEncabezadoPantalla(String^ titulo, String^ descripcion);
		System::Windows::Forms::Panel^ crearTarjetaPlaceholder(String^ titulo, String^ descripcion);
		System::Windows::Forms::Panel^ crearTarjetaDashboard(
			String^ titulo,
			cli::array<String^>^ lineas,
			String^ mensajeVacio,
			String^ textoBoton,
			System::EventHandler^ controlador);
		System::Windows::Forms::Panel^ crearTarjetaCategoriaBusqueda(String^ titulo, String^ descripcion, bool activa);
		System::Windows::Forms::TextBox^ crearCajaTextoBase();

		void mostrarInicio();
		void mostrarBuscar();
		void mostrarCatalogo();
		void mostrarBiblioteca();
		void mostrarPlaylists();
		void mostrarPlaylistsAgregarCanciones();
		void mostrarFavoritos();
		void mostrarRanking();
		void mostrarRecomendaciones();
		void mostrarConfiguracion();

		System::Void buttonInicio_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonBuscar_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonBiblioteca_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonPlaylists_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonFavoritos_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonRanking_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonRecomendaciones_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonConfiguracion_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAnterior_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonPlayPause_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonSiguiente_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonFavoritoReproductor_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void trackBarVolumenReproductor_Scroll(System::Object^ sender, System::EventArgs^ e);

		System::Void buttonBuscarCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonLimpiarCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonOrdenTituloCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonOrdenArtistaCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonOrdenReproduccionesCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonRestaurarCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonReproducirCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAgregarColaCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonFavoritoCatalogo_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonBuscarGeneral_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonLimpiarGeneral_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonReproducirBusqueda_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAgregarColaBusqueda_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void textBoxBusquedaGeneral_TextChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void timerBusquedaAutomatica_Tick(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonReproducirSiguienteBiblioteca_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonLimpiarColaBiblioteca_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonLimpiarHistorialBiblioteca_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonCrearPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonFiltrarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonLimpiarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void textBoxFiltroCancionesPlaylist_TextChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void timerBusquedaPlaylistAutomatica_Tick(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAbrirAgregarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void comboBoxOrdenPlaylist_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonVolverPlaylists_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAgregarCancionPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonReproducirCancionPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonQuitarCancionPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonEliminarPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void panelCrearPlaylistFormulario_Resize(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonReproducirFavorito_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAgregarColaFavorito_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAgregarColaPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonActualizarRanking_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonReproducirRanking_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAgregarColaRanking_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonBuscarSimilares_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonRecomendadasParaMi_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonBasadasHistorial_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonBasadasFavoritos_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonDescubrimientoRecomendacion_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonActualizarRecomendaciones_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonReproducirRecomendacion_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAgregarColaRecomendacion_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonFavoritoRecomendacion_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonCerrarToast_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void timerToast_Tick(System::Object^ sender, System::EventArgs^ e);
		System::Void timerReproduccion_Tick(System::Object^ sender, System::EventArgs^ e);
		System::Void MainForm_Resize(System::Object^ sender, System::EventArgs^ e);
		System::Void MainForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e);
		System::Void dataGridViewPlaylists_SelectionChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void playlistCard_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void playlistCard_MouseEnter(System::Object^ sender, System::EventArgs^ e);
		System::Void playlistCard_MouseLeave(System::Object^ sender, System::EventArgs^ e);
		System::Void flowLayoutPanelPlaylists_Resize(System::Object^ sender, System::EventArgs^ e);
		System::Void dataGridViewCanciones_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e);
		System::Void dataGridViewCanciones_CellFormatting(System::Object^ sender, System::Windows::Forms::DataGridViewCellFormattingEventArgs^ e);
		System::Void dataGridViewCanciones_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e);
		System::Void dataGridViewCancionesPlaylist_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e);
		System::Void dataGridViewCancionesDisponiblesPlaylist_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e);
		System::Void buttonSidebar_MouseEnter(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonSidebar_MouseLeave(System::Object^ sender, System::EventArgs^ e);

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->panelSidebar = (gcnew System::Windows::Forms::Panel());
			this->panelDivisionSidebar = (gcnew System::Windows::Forms::Panel());
			this->panelSeparadorConfiguracion = (gcnew System::Windows::Forms::Panel());
			this->pictureBoxMarca = (gcnew System::Windows::Forms::PictureBox());
			this->labelUsuario = (gcnew System::Windows::Forms::Label());
			this->labelMarca = (gcnew System::Windows::Forms::Label());
			this->buttonInicio = this->crearBotonSidebar(L"Inicio", gcnew System::EventHandler(this, &MainForm::buttonInicio_Click));
			this->buttonBuscar = this->crearBotonSidebar(L"Buscar", gcnew System::EventHandler(this, &MainForm::buttonBuscar_Click));
			this->buttonCatalogo = this->crearBotonSidebar(L"Catalogo", gcnew System::EventHandler(this, &MainForm::buttonCatalogo_Click));
			this->buttonBiblioteca = this->crearBotonSidebar(L"Tu Biblioteca", gcnew System::EventHandler(this, &MainForm::buttonBiblioteca_Click));
			this->buttonPlaylists = this->crearBotonSidebar(L"Playlists", gcnew System::EventHandler(this, &MainForm::buttonPlaylists_Click));
			this->buttonFavoritos = this->crearBotonSidebar(L"Favoritos", gcnew System::EventHandler(this, &MainForm::buttonFavoritos_Click));
			this->buttonRanking = this->crearBotonSidebar(L"Ranking", gcnew System::EventHandler(this, &MainForm::buttonRanking_Click));
			this->buttonRecomendaciones = this->crearBotonSidebar(L"Recomendaciones", gcnew System::EventHandler(this, &MainForm::buttonRecomendaciones_Click));
			this->buttonConfiguracion = this->crearBotonSidebar(L"Configuracion", gcnew System::EventHandler(this, &MainForm::buttonConfiguracion_Click));
			this->panelContenido = (gcnew System::Windows::Forms::Panel());
			this->panelReproductor = (gcnew System::Windows::Forms::Panel());
			this->pictureBoxPortadaReproductor = (gcnew System::Windows::Forms::PictureBox());
			this->labelColaReproductor = (gcnew System::Windows::Forms::Label());
			this->buttonFavoritoReproductor = (gcnew System::Windows::Forms::Button());
			this->labelDuracionTotalReproductor = (gcnew System::Windows::Forms::Label());
			this->labelVolumenReproductor = (gcnew System::Windows::Forms::Label());
			this->labelTiempoActualReproductor = (gcnew System::Windows::Forms::Label());
			this->progressBarReproduccion = (gcnew System::Windows::Forms::ProgressBar());
			this->trackBarVolumenReproductor = (gcnew System::Windows::Forms::TrackBar());
			this->buttonSiguiente = (gcnew System::Windows::Forms::Button());
			this->buttonPlayPause = (gcnew System::Windows::Forms::Button());
			this->buttonAnterior = (gcnew System::Windows::Forms::Button());
			this->labelEstadoReproductor = (gcnew System::Windows::Forms::Label());
			this->labelDetalleReproductor = (gcnew System::Windows::Forms::Label());
			this->timerReproduccion = (gcnew System::Windows::Forms::Timer(this->components));
			this->timerBusquedaAutomatica = (gcnew System::Windows::Forms::Timer(this->components));
			this->timerBusquedaPlaylistAutomatica = (gcnew System::Windows::Forms::Timer(this->components));
			this->panelToast = (gcnew System::Windows::Forms::Panel());
			this->labelToast = (gcnew System::Windows::Forms::Label());
			this->buttonCerrarToast = (gcnew System::Windows::Forms::Button());
			this->timerToast = (gcnew System::Windows::Forms::Timer(this->components));
			this->panelSidebar->SuspendLayout();
			this->panelReproductor->SuspendLayout();
			this->panelToast->SuspendLayout();
			this->SuspendLayout();
			// 
			// panelSidebar
			// 
			this->panelSidebar->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(6)),
				static_cast<System::Int32>(static_cast<System::Byte>(10)),
				static_cast<System::Int32>(static_cast<System::Byte>(10)));
			this->panelSidebar->Controls->Add(this->panelDivisionSidebar);
			this->panelSidebar->Controls->Add(this->labelUsuario);
			this->panelSidebar->Controls->Add(this->panelSeparadorConfiguracion);
			this->panelSidebar->Controls->Add(this->pictureBoxMarca);
			this->panelSidebar->Controls->Add(this->labelMarca);
			this->panelSidebar->Controls->Add(this->buttonConfiguracion);
			this->panelSidebar->Controls->Add(this->buttonRecomendaciones);
			this->panelSidebar->Controls->Add(this->buttonRanking);
			this->panelSidebar->Controls->Add(this->buttonFavoritos);
			this->panelSidebar->Controls->Add(this->buttonPlaylists);
			this->panelSidebar->Controls->Add(this->buttonBiblioteca);
			this->panelSidebar->Controls->Add(this->buttonCatalogo);
			this->panelSidebar->Controls->Add(this->buttonBuscar);
			this->panelSidebar->Controls->Add(this->buttonInicio);
			this->panelSidebar->Dock = System::Windows::Forms::DockStyle::Left;
			this->panelSidebar->Location = System::Drawing::Point(0, 0);
			this->panelSidebar->Name = L"panelSidebar";
			this->panelSidebar->Padding = System::Windows::Forms::Padding(0, 12, 0, 12);
			this->panelSidebar->Size = System::Drawing::Size(240, 800);
			this->panelSidebar->TabIndex = 0;
			// 
			// panelDivisionSidebar
			// 
			this->panelDivisionSidebar->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(18)),
				static_cast<System::Int32>(static_cast<System::Byte>(28)),
				static_cast<System::Int32>(static_cast<System::Byte>(28)));
			this->panelDivisionSidebar->Dock = System::Windows::Forms::DockStyle::Right;
			this->panelDivisionSidebar->Location = System::Drawing::Point(239, 12);
			this->panelDivisionSidebar->Name = L"panelDivisionSidebar";
			this->panelDivisionSidebar->Size = System::Drawing::Size(1, 776);
			this->panelDivisionSidebar->TabIndex = 12;
			// 
			// panelSeparadorConfiguracion
			// 
			this->panelSeparadorConfiguracion->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right);
			this->panelSeparadorConfiguracion->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(18)),
				static_cast<System::Int32>(static_cast<System::Byte>(28)),
				static_cast<System::Int32>(static_cast<System::Byte>(28)));
			this->panelSeparadorConfiguracion->Location = System::Drawing::Point(24, 664);
			this->panelSeparadorConfiguracion->Name = L"panelSeparadorConfiguracion";
			this->panelSeparadorConfiguracion->Size = System::Drawing::Size(192, 1);
			this->panelSeparadorConfiguracion->TabIndex = 11;
			// 
			// pictureBoxMarca
			// 
			this->pictureBoxMarca->BackColor = System::Drawing::Color::Transparent;
			this->pictureBoxMarca->Location = System::Drawing::Point(34, 14);
			this->pictureBoxMarca->Name = L"pictureBoxMarca";
			this->pictureBoxMarca->Size = System::Drawing::Size(172, 86);
			this->pictureBoxMarca->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBoxMarca->TabIndex = 11;
			this->pictureBoxMarca->TabStop = false;
			this->pictureBoxMarca->Visible = false;
			// 
			// labelUsuario
			// 
			this->labelUsuario->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left);
			this->labelUsuario->AutoSize = true;
			this->labelUsuario->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(180)),
				static_cast<System::Int32>(static_cast<System::Byte>(188)),
				static_cast<System::Int32>(static_cast<System::Byte>(188)));
			this->labelUsuario->Location = System::Drawing::Point(24, 748);
			this->labelUsuario->Name = L"labelUsuario";
			this->labelUsuario->Size = System::Drawing::Size(110, 20);
			this->labelUsuario->TabIndex = 10;
			this->labelUsuario->Text = L"Edson Mendiolaza";
			// 
			// labelMarca
			// 
			this->labelMarca->AutoSize = false;
			this->labelMarca->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 18));
			this->labelMarca->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(0)),
				static_cast<System::Int32>(static_cast<System::Byte>(245)),
				static_cast<System::Int32>(static_cast<System::Byte>(200)));
			this->labelMarca->Location = System::Drawing::Point(30, 38);
			this->labelMarca->Name = L"labelMarca";
			this->labelMarca->Size = System::Drawing::Size(180, 32);
			this->labelMarca->TabIndex = 9;
			this->labelMarca->Text = L"UPlay";
			this->labelMarca->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// buttonInicio
			// 
			this->buttonInicio->Location = System::Drawing::Point(16, 126);
			// 
			// buttonBuscar
			// 
			this->buttonBuscar->Location = System::Drawing::Point(16, 178);
			// 
			// buttonCatalogo
			// 
			this->buttonCatalogo->Location = System::Drawing::Point(16, 230);
			// 
			// buttonBiblioteca
			// 
			this->buttonBiblioteca->Location = System::Drawing::Point(16, 282);
			// 
			// buttonPlaylists
			// 
			this->buttonPlaylists->Location = System::Drawing::Point(16, 334);
			// 
			// buttonFavoritos
			// 
			this->buttonFavoritos->Location = System::Drawing::Point(16, 386);
			// 
			// buttonRanking
			// 
			this->buttonRanking->Location = System::Drawing::Point(16, 438);
			// 
			// buttonRecomendaciones
			// 
			this->buttonRecomendaciones->Location = System::Drawing::Point(16, 490);
			// 
			// buttonConfiguracion
			// 
			this->buttonConfiguracion->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right);
			this->buttonConfiguracion->Location = System::Drawing::Point(16, 682);
			// 
			// panelContenido
			// 
			this->panelContenido->AutoScroll = false;
			this->panelContenido->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->panelContenido->Dock = System::Windows::Forms::DockStyle::Fill;
			this->panelContenido->Location = System::Drawing::Point(240, 0);
			this->panelContenido->Name = L"panelContenido";
			this->panelContenido->Padding = System::Windows::Forms::Padding(32, 28, 32, 24);
			this->panelContenido->Size = System::Drawing::Size(1160, 708);
			this->panelContenido->TabIndex = 1;
			// 
			// panelReproductor
			// 
			this->panelReproductor->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)),
				static_cast<System::Int32>(static_cast<System::Byte>(32)),
				static_cast<System::Int32>(static_cast<System::Byte>(32)));
			this->panelReproductor->Controls->Add(this->pictureBoxPortadaReproductor);
			this->panelReproductor->Controls->Add(this->labelColaReproductor);
			this->panelReproductor->Controls->Add(this->buttonFavoritoReproductor);
			this->panelReproductor->Controls->Add(this->labelDuracionTotalReproductor);
			this->panelReproductor->Controls->Add(this->labelVolumenReproductor);
			this->panelReproductor->Controls->Add(this->labelTiempoActualReproductor);
			this->panelReproductor->Controls->Add(this->trackBarVolumenReproductor);
			this->panelReproductor->Controls->Add(this->progressBarReproduccion);
			this->panelReproductor->Controls->Add(this->buttonSiguiente);
			this->panelReproductor->Controls->Add(this->buttonPlayPause);
			this->panelReproductor->Controls->Add(this->buttonAnterior);
			this->panelReproductor->Controls->Add(this->labelDetalleReproductor);
			this->panelReproductor->Controls->Add(this->labelEstadoReproductor);
			this->panelReproductor->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panelReproductor->Location = System::Drawing::Point(240, 708);
			this->panelReproductor->Name = L"panelReproductor";
			this->panelReproductor->Size = System::Drawing::Size(1160, 108);
			this->panelReproductor->TabIndex = 2;
			// 
			// pictureBoxPortadaReproductor
			// 
			this->pictureBoxPortadaReproductor->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->pictureBoxPortadaReproductor->Location = System::Drawing::Point(18, 13);
			this->pictureBoxPortadaReproductor->Name = L"pictureBoxPortadaReproductor";
			this->pictureBoxPortadaReproductor->Size = System::Drawing::Size(68, 68);
			this->pictureBoxPortadaReproductor->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBoxPortadaReproductor->TabIndex = 4;
			this->pictureBoxPortadaReproductor->TabStop = false;
			// 
			// labelColaReproductor
			// 
			this->labelColaReproductor->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top
				| System::Windows::Forms::AnchorStyles::Right));
			this->labelColaReproductor->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			this->labelColaReproductor->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(182)),
				static_cast<System::Int32>(static_cast<System::Byte>(190)),
				static_cast<System::Int32>(static_cast<System::Byte>(190)));
			this->labelColaReproductor->Location = System::Drawing::Point(878, 61);
			this->labelColaReproductor->Name = L"labelColaReproductor";
			this->labelColaReproductor->Size = System::Drawing::Size(262, 18);
			this->labelColaReproductor->TabIndex = 9;
			this->labelColaReproductor->Text = L"Cola: 0";
			this->labelColaReproductor->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->labelColaReproductor->Visible = false;
			// 
			// buttonFavoritoReproductor
			// 
			this->buttonFavoritoReproductor->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top
				| System::Windows::Forms::AnchorStyles::Right));
			this->buttonFavoritoReproductor->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->buttonFavoritoReproductor->Enabled = false;
			this->buttonFavoritoReproductor->FlatAppearance->BorderSize = 0;
			this->buttonFavoritoReproductor->Font = (gcnew System::Drawing::Font(L"Segoe UI Symbol", 14.25F));
			this->buttonFavoritoReproductor->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->buttonFavoritoReproductor->ForeColor = System::Drawing::Color::White;
			this->buttonFavoritoReproductor->Location = System::Drawing::Point(1018, 14);
			this->buttonFavoritoReproductor->Margin = System::Windows::Forms::Padding(0);
			this->buttonFavoritoReproductor->Name = L"buttonFavoritoReproductor";
			this->buttonFavoritoReproductor->Padding = System::Windows::Forms::Padding(0);
			this->buttonFavoritoReproductor->Size = System::Drawing::Size(46, 40);
			this->buttonFavoritoReproductor->TabIndex = 8;
			this->buttonFavoritoReproductor->Text = L"\u2661";
			this->buttonFavoritoReproductor->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->buttonFavoritoReproductor->UseVisualStyleBackColor = false;
			this->buttonFavoritoReproductor->Click += gcnew System::EventHandler(this, &MainForm::buttonFavoritoReproductor_Click);
			// 
			// labelDuracionTotalReproductor
			// 
			this->labelDuracionTotalReproductor->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			this->labelDuracionTotalReproductor->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(214)),
				static_cast<System::Int32>(static_cast<System::Byte>(222)),
				static_cast<System::Int32>(static_cast<System::Byte>(222)));
			this->labelDuracionTotalReproductor->Location = System::Drawing::Point(768, 18);
			this->labelDuracionTotalReproductor->Name = L"labelDuracionTotalReproductor";
			this->labelDuracionTotalReproductor->Size = System::Drawing::Size(56, 18);
			this->labelDuracionTotalReproductor->TabIndex = 7;
			this->labelDuracionTotalReproductor->Text = L"00:00";
			this->labelDuracionTotalReproductor->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// labelVolumenReproductor
			// 
			this->labelVolumenReproductor->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.0F, System::Drawing::FontStyle::Bold));
			this->labelVolumenReproductor->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(182)),
				static_cast<System::Int32>(static_cast<System::Byte>(190)),
				static_cast<System::Int32>(static_cast<System::Byte>(190)));
			this->labelVolumenReproductor->Location = System::Drawing::Point(390, 49);
			this->labelVolumenReproductor->Name = L"labelVolumenReproductor";
			this->labelVolumenReproductor->Size = System::Drawing::Size(48, 20);
			this->labelVolumenReproductor->TabIndex = 10;
			this->labelVolumenReproductor->Text = L"Vol";
			this->labelVolumenReproductor->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			// 
			// labelTiempoActualReproductor
			// 
			this->labelTiempoActualReproductor->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			this->labelTiempoActualReproductor->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(214)),
				static_cast<System::Int32>(static_cast<System::Byte>(222)),
				static_cast<System::Int32>(static_cast<System::Byte>(222)));
			this->labelTiempoActualReproductor->Location = System::Drawing::Point(388, 18);
			this->labelTiempoActualReproductor->Name = L"labelTiempoActualReproductor";
			this->labelTiempoActualReproductor->Size = System::Drawing::Size(54, 18);
			this->labelTiempoActualReproductor->TabIndex = 6;
			this->labelTiempoActualReproductor->Text = L"00:00";
			this->labelTiempoActualReproductor->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			// 
			// progressBarReproduccion
			// 
			this->progressBarReproduccion->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(0)),
				static_cast<System::Int32>(static_cast<System::Byte>(245)),
				static_cast<System::Int32>(static_cast<System::Byte>(200)));
			this->progressBarReproduccion->Location = System::Drawing::Point(452, 21);
			this->progressBarReproduccion->Maximum = 100;
			this->progressBarReproduccion->Name = L"progressBarReproduccion";
			this->progressBarReproduccion->Size = System::Drawing::Size(302, 14);
			this->progressBarReproduccion->Style = System::Windows::Forms::ProgressBarStyle::Continuous;
			this->progressBarReproduccion->TabIndex = 3;
			this->progressBarReproduccion->Value = 0;
			// 
			// trackBarVolumenReproductor
			// 
			this->trackBarVolumenReproductor->AutoSize = false;
			this->trackBarVolumenReproductor->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)),
				static_cast<System::Int32>(static_cast<System::Byte>(32)),
				static_cast<System::Int32>(static_cast<System::Byte>(32)));
			this->trackBarVolumenReproductor->LargeChange = 10;
			this->trackBarVolumenReproductor->Location = System::Drawing::Point(452, 46);
			this->trackBarVolumenReproductor->Maximum = 100;
			this->trackBarVolumenReproductor->Name = L"trackBarVolumenReproductor";
			this->trackBarVolumenReproductor->Size = System::Drawing::Size(188, 26);
			this->trackBarVolumenReproductor->TabIndex = 4;
			this->trackBarVolumenReproductor->TickStyle = System::Windows::Forms::TickStyle::None;
			this->trackBarVolumenReproductor->Value = 80;
			this->trackBarVolumenReproductor->Scroll += gcnew System::EventHandler(this, &MainForm::trackBarVolumenReproductor_Scroll);
			// 
			// buttonSiguiente
			// 
			this->buttonSiguiente->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->buttonSiguiente->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top
				| System::Windows::Forms::AnchorStyles::Right));
			this->buttonSiguiente->FlatAppearance->BorderSize = 0;
			this->buttonSiguiente->Font = (gcnew System::Drawing::Font(L"Segoe UI Symbol", 14.25F));
			this->buttonSiguiente->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->buttonSiguiente->ForeColor = System::Drawing::Color::White;
			this->buttonSiguiente->Location = System::Drawing::Point(966, 14);
			this->buttonSiguiente->Margin = System::Windows::Forms::Padding(0);
			this->buttonSiguiente->Name = L"buttonSiguiente";
			this->buttonSiguiente->Padding = System::Windows::Forms::Padding(0);
			this->buttonSiguiente->Size = System::Drawing::Size(46, 40);
			this->buttonSiguiente->TabIndex = 2;
			this->buttonSiguiente->Text = L"\u23ED";
			this->buttonSiguiente->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->buttonSiguiente->UseVisualStyleBackColor = false;
			this->buttonSiguiente->Click += gcnew System::EventHandler(this, &MainForm::buttonSiguiente_Click);
			// 
			// buttonAnterior
			// 
			this->buttonAnterior->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->buttonAnterior->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top
				| System::Windows::Forms::AnchorStyles::Right));
			this->buttonAnterior->FlatAppearance->BorderSize = 0;
			this->buttonAnterior->Font = (gcnew System::Drawing::Font(L"Segoe UI Symbol", 14.25F));
			this->buttonAnterior->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->buttonAnterior->ForeColor = System::Drawing::Color::White;
			this->buttonAnterior->Location = System::Drawing::Point(862, 14);
			this->buttonAnterior->Margin = System::Windows::Forms::Padding(0);
			this->buttonAnterior->Name = L"buttonAnterior";
			this->buttonAnterior->Padding = System::Windows::Forms::Padding(0);
			this->buttonAnterior->Size = System::Drawing::Size(46, 40);
			this->buttonAnterior->TabIndex = 1;
			this->buttonAnterior->Text = L"\u23EE";
			this->buttonAnterior->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->buttonAnterior->UseVisualStyleBackColor = false;
			this->buttonAnterior->Click += gcnew System::EventHandler(this, &MainForm::buttonAnterior_Click);
			// 
			// buttonPlayPause
			// 
			this->buttonPlayPause->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(0)),
				static_cast<System::Int32>(static_cast<System::Byte>(245)),
				static_cast<System::Int32>(static_cast<System::Byte>(200)));
			this->buttonPlayPause->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top
				| System::Windows::Forms::AnchorStyles::Right));
			this->buttonPlayPause->FlatAppearance->BorderSize = 0;
			this->buttonPlayPause->Font = (gcnew System::Drawing::Font(L"Segoe UI Symbol", 14.25F));
			this->buttonPlayPause->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->buttonPlayPause->ForeColor = System::Drawing::Color::Black;
			this->buttonPlayPause->Location = System::Drawing::Point(914, 14);
			this->buttonPlayPause->Margin = System::Windows::Forms::Padding(0);
			this->buttonPlayPause->Name = L"buttonPlayPause";
			this->buttonPlayPause->Padding = System::Windows::Forms::Padding(0);
			this->buttonPlayPause->Size = System::Drawing::Size(46, 40);
			this->buttonPlayPause->TabIndex = 2;
			this->buttonPlayPause->Text = L"\u25B6";
			this->buttonPlayPause->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->buttonPlayPause->UseVisualStyleBackColor = false;
			this->buttonPlayPause->Click += gcnew System::EventHandler(this, &MainForm::buttonPlayPause_Click);
			// 
			// labelEstadoReproductor
			// 
			this->labelEstadoReproductor->AutoEllipsis = true;
			this->labelEstadoReproductor->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 11));
			this->labelEstadoReproductor->ForeColor = System::Drawing::Color::White;
			this->labelEstadoReproductor->Location = System::Drawing::Point(100, 14);
			this->labelEstadoReproductor->Name = L"labelEstadoReproductor";
			this->labelEstadoReproductor->Size = System::Drawing::Size(272, 22);
			this->labelEstadoReproductor->TabIndex = 0;
			this->labelEstadoReproductor->Text = L"No hay cancion reproduciendose";
			// 
			// labelDetalleReproductor
			// 
			this->labelDetalleReproductor->AutoEllipsis = true;
			this->labelDetalleReproductor->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			this->labelDetalleReproductor->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(182)),
				static_cast<System::Int32>(static_cast<System::Byte>(190)),
				static_cast<System::Int32>(static_cast<System::Byte>(190)));
			this->labelDetalleReproductor->Location = System::Drawing::Point(100, 40);
			this->labelDetalleReproductor->Name = L"labelDetalleReproductor";
			this->labelDetalleReproductor->Size = System::Drawing::Size(272, 20);
			this->labelDetalleReproductor->TabIndex = 5;
			this->labelDetalleReproductor->Text = L"Selecciona una cancion para comenzar";
			// 
			// timerReproduccion
			// 
			this->timerReproduccion->Interval = 1000;
			this->timerReproduccion->Tick += gcnew System::EventHandler(this, &MainForm::timerReproduccion_Tick);
			// 
			// timerBusquedaAutomatica
			// 
			this->timerBusquedaAutomatica->Interval = 300;
			this->timerBusquedaAutomatica->Tick += gcnew System::EventHandler(this, &MainForm::timerBusquedaAutomatica_Tick);
			this->timerBusquedaPlaylistAutomatica->Interval = 300;
			this->timerBusquedaPlaylistAutomatica->Tick += gcnew System::EventHandler(this, &MainForm::timerBusquedaPlaylistAutomatica_Tick);
			// 
			// panelToast
			// 
			this->panelToast->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(22)),
				static_cast<System::Int32>(static_cast<System::Byte>(30)),
				static_cast<System::Int32>(static_cast<System::Byte>(30)));
			this->panelToast->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panelToast->Controls->Add(this->buttonCerrarToast);
			this->panelToast->Controls->Add(this->labelToast);
			this->panelToast->Location = System::Drawing::Point(1016, 640);
			this->panelToast->Name = L"panelToast";
			this->panelToast->Size = System::Drawing::Size(332, 52);
			this->panelToast->TabIndex = 3;
			this->panelToast->Visible = false;
			// 
			// labelToast
			// 
			this->labelToast->AutoEllipsis = true;
			this->labelToast->ForeColor = System::Drawing::Color::White;
			this->labelToast->Location = System::Drawing::Point(16, 0);
			this->labelToast->Name = L"labelToast";
			this->labelToast->Size = System::Drawing::Size(274, 50);
			this->labelToast->TabIndex = 0;
			this->labelToast->Text = L"+ Notificacion";
			this->labelToast->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// buttonCerrarToast
			// 
			this->buttonCerrarToast->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(22)),
				static_cast<System::Int32>(static_cast<System::Byte>(30)),
				static_cast<System::Int32>(static_cast<System::Byte>(30)));
			this->buttonCerrarToast->Cursor = System::Windows::Forms::Cursors::Hand;
			this->buttonCerrarToast->FlatAppearance->BorderSize = 0;
			this->buttonCerrarToast->FlatAppearance->MouseDownBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(30)),
				static_cast<System::Int32>(static_cast<System::Byte>(40)),
				static_cast<System::Int32>(static_cast<System::Byte>(40)));
			this->buttonCerrarToast->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(34)),
				static_cast<System::Int32>(static_cast<System::Byte>(46)),
				static_cast<System::Int32>(static_cast<System::Byte>(46)));
			this->buttonCerrarToast->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->buttonCerrarToast->ForeColor = System::Drawing::Color::White;
			this->buttonCerrarToast->Location = System::Drawing::Point(294, 10);
			this->buttonCerrarToast->Name = L"buttonCerrarToast";
			this->buttonCerrarToast->Size = System::Drawing::Size(26, 26);
			this->buttonCerrarToast->TabIndex = 1;
			this->buttonCerrarToast->TabStop = false;
			this->buttonCerrarToast->Text = L"X";
			this->buttonCerrarToast->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->buttonCerrarToast->UseVisualStyleBackColor = false;
			this->buttonCerrarToast->Click += gcnew System::EventHandler(this, &MainForm::buttonCerrarToast_Click);
			// 
			// timerToast
			// 
			this->timerToast->Interval = 2800;
			this->timerToast->Tick += gcnew System::EventHandler(this, &MainForm::timerToast_Tick);
			// 
			// MainForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->ClientSize = System::Drawing::Size(1400, 800);
			this->Controls->Add(this->panelToast);
			this->Controls->Add(this->panelContenido);
			this->Controls->Add(this->panelReproductor);
			this->Controls->Add(this->panelSidebar);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			this->MinimumSize = System::Drawing::Size(1200, 720);
			this->Name = L"MainForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UPlay";
			this->Resize += gcnew System::EventHandler(this, &MainForm::MainForm_Resize);
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &MainForm::MainForm_FormClosing);
			this->panelSidebar->ResumeLayout(false);
			this->panelSidebar->PerformLayout();
			this->panelReproductor->ResumeLayout(false);
			this->panelReproductor->PerformLayout();
			this->panelToast->ResumeLayout(false);
			this->ResumeLayout(false);
		}
#pragma endregion
	};
}

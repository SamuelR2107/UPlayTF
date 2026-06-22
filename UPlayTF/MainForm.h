#pragma once

#include "Gestores/GestorMusical.h"

namespace UPlayTF {

	using namespace System;
	using namespace System::Collections::Generic;
	using namespace System::ComponentModel;
	using namespace System::Data;
	using namespace System::Drawing;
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
			this->labelPlaylistSeleccionada = nullptr;
			this->buttonReproducirCancionPlaylist = nullptr;
			this->buttonQuitarCancionPlaylist = nullptr;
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
			this->codigoCancionBaseRecomendaciones = String::Empty;
			this->modoRecomendacionesActual = 0;
			this->codigoPlaylistActiva = String::Empty;
			this->progresoActual = 0;
			this->duracionActual = 0;
			this->reproduciendo = false;
			this->actualizandoPlaylistUI = false;
			this->modoOrdenCatalogoActual = 0;
			this->modoOrdenPlaylistActual = 0;

			InitializeComponent();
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
			if (this->gestor != nullptr)
			{
				delete this->gestor;
				this->gestor = nullptr;
			}
		}

	private:
		System::ComponentModel::Container^ components;
		System::Windows::Forms::Panel^ panelSidebar;
		System::Windows::Forms::Panel^ panelContenido;
		System::Windows::Forms::Panel^ panelReproductor;
		System::Windows::Forms::PictureBox^ pictureBoxMarca;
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
		System::Windows::Forms::Button^ buttonPlayPause;
		System::Windows::Forms::Button^ buttonSiguiente;
		System::Windows::Forms::ProgressBar^ progressBarReproduccion;
		System::Windows::Forms::Timer^ timerReproduccion;
		System::Collections::Generic::List<System::Windows::Forms::Button^>^ botonesSidebar;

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

		System::Windows::Forms::Label^ labelResumenBibliotecaCompacto;
		System::Windows::Forms::Button^ buttonReproducirSiguienteBiblioteca;
		System::Windows::Forms::Button^ buttonLimpiarColaBiblioteca;
		System::Windows::Forms::Button^ buttonLimpiarHistorialBiblioteca;
		System::Windows::Forms::Label^ labelEstadoHistorialBiblioteca;
		System::Windows::Forms::Label^ labelEstadoColaBiblioteca;
		System::Windows::Forms::DataGridView^ dataGridViewHistorialBiblioteca;
		System::Windows::Forms::DataGridView^ dataGridViewColaBiblioteca;

		System::Windows::Forms::TextBox^ textBoxNombrePlaylist;
		System::Windows::Forms::TextBox^ textBoxDescripcionPlaylist;
		System::Windows::Forms::Button^ buttonCrearPlaylist;
		System::Windows::Forms::DataGridView^ dataGridViewPlaylists;
		System::Windows::Forms::Label^ labelPlaylistSeleccionada;
		System::Windows::Forms::Button^ buttonReproducirCancionPlaylist;
		System::Windows::Forms::Button^ buttonQuitarCancionPlaylist;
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

		GestorMusical* gestor;
		System::String^ codigoPlaylistActiva;
		System::String^ codigoCancionBaseRecomendaciones;
		int modoRecomendacionesActual;
		int progresoActual;
		int duracionActual;
		bool reproduciendo;
		bool actualizandoPlaylistUI;
		int modoOrdenCatalogoActual;
		int modoOrdenPlaylistActual;

		void inicializarGestor();
		void configurarEstiloBase();
		void configurarMarcaSidebar();
		void actualizarBotonActivo(System::Windows::Forms::Button^ botonActivo);
		void actualizarEstadoReproductor();
		void actualizarPantallasCanciones();
		void reiniciarControlesDinamicos();
		void iniciarReproduccionActual();
		void pausarReproduccion();
		void reanudarReproduccion();
		void detenerReproduccion();
		void actualizarEstadoBusqueda(System::String^ mensaje);
		void actualizarEstadoAgregarCancionesPlaylist(System::String^ mensaje, bool esExito);

		System::String^ convertirAStringClr(const std::string& texto);
		std::string convertirAStdString(System::String^ texto);
		std::string obtenerTextoSeguro(System::Windows::Forms::TextBox^ cuadroTexto);
		std::string obtenerCodigoSeleccionado(System::Windows::Forms::DataGridView^ tabla);
		std::string obtenerCodigoPlaylistSeleccionada();
		System::String^ obtenerNombrePlaylistActiva();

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
		void cargarCancionesBaseRecomendaciones();
		void cargarRecomendacionesEnTabla(ListaSimple<::RecomendacionCancion> recomendaciones, System::String^ mensaje);
		void recargarRecomendacionesActuales();
		void actualizarFiltroRecomendacionesVisual();
		System::String^ obtenerMotivoRecomendacionVisible(const ::RecomendacionCancion& recomendacion);
		void cargarPlaylistsEnTabla();
		void cargarCancionesPlaylistEnTabla(const std::string& codigoPlaylist);
		void cargarCancionesDisponiblesPlaylistEnTabla(const std::string& filtro);
		void cargarFavoritosEnTabla();
		void cargarHistorialEnTabla();
		void cargarColaEnTabla();
		void actualizarResumenBiblioteca();
		void actualizarOrdenCatalogoVisual();
		void reproducirCancionSeleccionada(System::Windows::Forms::DataGridView^ tabla);
		void reproducirPlaylistSeleccionada();
		void reproducirCancionPlaylistSeleccionada();
		void reproducirListaRecomendacionesActual();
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
		System::Void buttonPlayPause_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonSiguiente_Click(System::Object^ sender, System::EventArgs^ e);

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
		System::Void buttonReproducirSiguienteBiblioteca_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonLimpiarColaBiblioteca_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonLimpiarHistorialBiblioteca_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonCrearPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonFiltrarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonLimpiarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAbrirAgregarCancionesPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void comboBoxOrdenPlaylist_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonVolverPlaylists_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonAgregarCancionPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonReproducirCancionPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonQuitarCancionPlaylist_Click(System::Object^ sender, System::EventArgs^ e);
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
		System::Void timerReproduccion_Tick(System::Object^ sender, System::EventArgs^ e);
		System::Void MainForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e);
		System::Void dataGridViewPlaylists_SelectionChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void dataGridViewCanciones_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e);
		System::Void dataGridViewCancionesPlaylist_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e);
		System::Void dataGridViewCancionesDisponiblesPlaylist_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e);

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->panelSidebar = (gcnew System::Windows::Forms::Panel());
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
			this->progressBarReproduccion = (gcnew System::Windows::Forms::ProgressBar());
			this->buttonSiguiente = (gcnew System::Windows::Forms::Button());
			this->buttonPlayPause = (gcnew System::Windows::Forms::Button());
			this->labelEstadoReproductor = (gcnew System::Windows::Forms::Label());
			this->timerReproduccion = (gcnew System::Windows::Forms::Timer(this->components));
			this->panelSidebar->SuspendLayout();
			this->panelReproductor->SuspendLayout();
			this->SuspendLayout();
			// 
			// panelSidebar
			// 
			this->panelSidebar->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(6)),
				static_cast<System::Int32>(static_cast<System::Byte>(10)),
				static_cast<System::Int32>(static_cast<System::Byte>(10)));
			this->panelSidebar->Controls->Add(this->labelUsuario);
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
			this->panelSidebar->Size = System::Drawing::Size(240, 720);
			this->panelSidebar->TabIndex = 0;
			// 
			// pictureBoxMarca
			// 
			this->pictureBoxMarca->BackColor = System::Drawing::Color::Transparent;
			this->pictureBoxMarca->Location = System::Drawing::Point(36, 12);
			this->pictureBoxMarca->Name = L"pictureBoxMarca";
			this->pictureBoxMarca->Size = System::Drawing::Size(168, 90);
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
			this->labelUsuario->Location = System::Drawing::Point(24, 640);
			this->labelUsuario->Name = L"labelUsuario";
			this->labelUsuario->Size = System::Drawing::Size(110, 20);
			this->labelUsuario->TabIndex = 10;
			this->labelUsuario->Text = L"Samuel Rodriguez";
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
			this->labelMarca->Text = L"UPlay TF";
			this->labelMarca->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// buttonInicio
			// 
			this->buttonInicio->Location = System::Drawing::Point(16, 116);
			// 
			// buttonBuscar
			// 
			this->buttonBuscar->Location = System::Drawing::Point(16, 166);
			// 
			// buttonCatalogo
			// 
			this->buttonCatalogo->Location = System::Drawing::Point(16, 216);
			// 
			// buttonBiblioteca
			// 
			this->buttonBiblioteca->Location = System::Drawing::Point(16, 266);
			// 
			// buttonPlaylists
			// 
			this->buttonPlaylists->Location = System::Drawing::Point(16, 316);
			// 
			// buttonFavoritos
			// 
			this->buttonFavoritos->Location = System::Drawing::Point(16, 366);
			// 
			// buttonRanking
			// 
			this->buttonRanking->Location = System::Drawing::Point(16, 416);
			// 
			// buttonRecomendaciones
			// 
			this->buttonRecomendaciones->Location = System::Drawing::Point(16, 466);
			// 
			// buttonConfiguracion
			// 
			this->buttonConfiguracion->Location = System::Drawing::Point(16, 516);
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
			this->panelContenido->Size = System::Drawing::Size(1040, 628);
			this->panelContenido->TabIndex = 1;
			// 
			// panelReproductor
			// 
			this->panelReproductor->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)),
				static_cast<System::Int32>(static_cast<System::Byte>(32)),
				static_cast<System::Int32>(static_cast<System::Byte>(32)));
			this->panelReproductor->Controls->Add(this->progressBarReproduccion);
			this->panelReproductor->Controls->Add(this->buttonSiguiente);
			this->panelReproductor->Controls->Add(this->buttonPlayPause);
			this->panelReproductor->Controls->Add(this->labelEstadoReproductor);
			this->panelReproductor->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panelReproductor->Location = System::Drawing::Point(240, 628);
			this->panelReproductor->Name = L"panelReproductor";
			this->panelReproductor->Size = System::Drawing::Size(1040, 92);
			this->panelReproductor->TabIndex = 2;
			// 
			// progressBarReproduccion
			// 
			this->progressBarReproduccion->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(0)),
				static_cast<System::Int32>(static_cast<System::Byte>(245)),
				static_cast<System::Int32>(static_cast<System::Byte>(200)));
			this->progressBarReproduccion->Location = System::Drawing::Point(32, 53);
			this->progressBarReproduccion->Maximum = 100;
			this->progressBarReproduccion->Name = L"progressBarReproduccion";
			this->progressBarReproduccion->Size = System::Drawing::Size(698, 12);
			this->progressBarReproduccion->Style = System::Windows::Forms::ProgressBarStyle::Continuous;
			this->progressBarReproduccion->TabIndex = 3;
			this->progressBarReproduccion->Value = 0;
			// 
			// buttonSiguiente
			// 
			this->buttonSiguiente->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->buttonSiguiente->FlatAppearance->BorderSize = 0;
			this->buttonSiguiente->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->buttonSiguiente->ForeColor = System::Drawing::Color::White;
			this->buttonSiguiente->Location = System::Drawing::Point(874, 25);
			this->buttonSiguiente->Name = L"buttonSiguiente";
			this->buttonSiguiente->Size = System::Drawing::Size(128, 40);
			this->buttonSiguiente->TabIndex = 2;
			this->buttonSiguiente->Text = L"Siguiente";
			this->buttonSiguiente->UseVisualStyleBackColor = false;
			this->buttonSiguiente->Click += gcnew System::EventHandler(this, &MainForm::buttonSiguiente_Click);
			// 
			// buttonPlayPause
			// 
			this->buttonPlayPause->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(0)),
				static_cast<System::Int32>(static_cast<System::Byte>(245)),
				static_cast<System::Int32>(static_cast<System::Byte>(200)));
			this->buttonPlayPause->FlatAppearance->BorderSize = 0;
			this->buttonPlayPause->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->buttonPlayPause->ForeColor = System::Drawing::Color::Black;
			this->buttonPlayPause->Location = System::Drawing::Point(744, 25);
			this->buttonPlayPause->Name = L"buttonPlayPause";
			this->buttonPlayPause->Size = System::Drawing::Size(116, 40);
			this->buttonPlayPause->TabIndex = 1;
			this->buttonPlayPause->Text = L"Play";
			this->buttonPlayPause->UseVisualStyleBackColor = false;
			this->buttonPlayPause->Click += gcnew System::EventHandler(this, &MainForm::buttonPlayPause_Click);
			// 
			// labelEstadoReproductor
			// 
			this->labelEstadoReproductor->AutoSize = true;
			this->labelEstadoReproductor->ForeColor = System::Drawing::Color::White;
			this->labelEstadoReproductor->Location = System::Drawing::Point(28, 22);
			this->labelEstadoReproductor->Name = L"labelEstadoReproductor";
			this->labelEstadoReproductor->Size = System::Drawing::Size(199, 20);
			this->labelEstadoReproductor->TabIndex = 0;
			this->labelEstadoReproductor->Text = L"No hay cancion reproduciendose";
			// 
			// timerReproduccion
			// 
			this->timerReproduccion->Interval = 1000;
			this->timerReproduccion->Tick += gcnew System::EventHandler(this, &MainForm::timerReproduccion_Tick);
			// 
			// MainForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->ClientSize = System::Drawing::Size(1280, 720);
			this->Controls->Add(this->panelContenido);
			this->Controls->Add(this->panelReproductor);
			this->Controls->Add(this->panelSidebar);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			this->MinimumSize = System::Drawing::Size(1180, 720);
			this->Name = L"MainForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UPlay";
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &MainForm::MainForm_FormClosing);
			this->panelSidebar->ResumeLayout(false);
			this->panelSidebar->PerformLayout();
			this->panelReproductor->ResumeLayout(false);
			this->panelReproductor->PerformLayout();
			this->ResumeLayout(false);
		}
#pragma endregion
	};
}

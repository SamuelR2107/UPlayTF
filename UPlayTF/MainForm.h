#pragma once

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
			this->reproduccionActiva = false;
			this->botonesSidebar = gcnew List<Button^>();
			InitializeComponent();
			configurarEstiloBase();
			mostrarInicio();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MainForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::ComponentModel::Container^ components;
		System::Windows::Forms::Panel^ panelSidebar;
		System::Windows::Forms::Panel^ panelContenido;
		System::Windows::Forms::Panel^ panelReproductor;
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
		System::Collections::Generic::List<System::Windows::Forms::Button^>^ botonesSidebar;
		bool reproduccionActiva;

		void configurarEstiloBase();
		void actualizarBotonActivo(System::Windows::Forms::Button^ botonActivo);
		void mostrarPantallaSimple(String^ titulo, String^ descripcion, String^ textoPlaceholder);
		System::Windows::Forms::Button^ crearBotonSidebar(String^ texto, System::EventHandler^ controlador);
		System::Windows::Forms::Panel^ crearEncabezadoPantalla(String^ titulo, String^ descripcion);
		System::Windows::Forms::Panel^ crearTarjetaPlaceholder(String^ titulo, String^ descripcion);

		void limpiarPanelContenido();
		void mostrarInicio();
		void mostrarBuscar();
		void mostrarCatalogo();
		void mostrarBiblioteca();
		void mostrarPlaylists();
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

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->panelSidebar = (gcnew System::Windows::Forms::Panel());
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
			// labelUsuario
			// 
			this->labelUsuario->AutoSize = true;
			this->labelUsuario->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left);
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
			this->labelMarca->AutoSize = true;
			this->labelMarca->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 18));
			this->labelMarca->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(0)),
				static_cast<System::Int32>(static_cast<System::Byte>(245)),
				static_cast<System::Int32>(static_cast<System::Byte>(200)));
			this->labelMarca->Location = System::Drawing::Point(24, 28);
			this->labelMarca->Name = L"labelMarca";
			this->labelMarca->Size = System::Drawing::Size(103, 32);
			this->labelMarca->TabIndex = 9;
			this->labelMarca->Text = L"UPlay TF";
			// 
			// buttonInicio
			// 
			this->buttonInicio->Location = System::Drawing::Point(16, 92);
			// 
			// buttonBuscar
			// 
			this->buttonBuscar->Location = System::Drawing::Point(16, 142);
			// 
			// buttonCatalogo
			// 
			this->buttonCatalogo->Location = System::Drawing::Point(16, 192);
			// 
			// buttonBiblioteca
			// 
			this->buttonBiblioteca->Location = System::Drawing::Point(16, 242);
			// 
			// buttonPlaylists
			// 
			this->buttonPlaylists->Location = System::Drawing::Point(16, 292);
			// 
			// buttonFavoritos
			// 
			this->buttonFavoritos->Location = System::Drawing::Point(16, 342);
			// 
			// buttonRanking
			// 
			this->buttonRanking->Location = System::Drawing::Point(16, 392);
			// 
			// buttonRecomendaciones
			// 
			this->buttonRecomendaciones->Location = System::Drawing::Point(16, 442);
			// 
			// buttonConfiguracion
			// 
			this->buttonConfiguracion->Location = System::Drawing::Point(16, 492);
			// 
			// panelContenido
			// 
			this->panelContenido->AutoScroll = true;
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
			this->progressBarReproduccion->Value = 18;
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
			this->panelSidebar->ResumeLayout(false);
			this->panelSidebar->PerformLayout();
			this->panelReproductor->ResumeLayout(false);
			this->panelReproductor->PerformLayout();
			this->ResumeLayout(false);

		}
#pragma endregion
	};
}

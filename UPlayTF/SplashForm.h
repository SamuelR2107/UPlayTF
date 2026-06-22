#pragma once

#include "MainForm.h"

namespace UPlayTF {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;

	public ref class SplashForm : public System::Windows::Forms::Form
	{
	public:
		SplashForm(void)
		{
			InitializeComponent();
			this->pasoAnimacion = 0;
			this->usandoImagenFondo = false;
			this->ultimaRutaIntentada = String::Empty;
			configurarBranding();
		}

	protected:
		~SplashForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::PictureBox^ pictureBoxFondo;
		System::Windows::Forms::PictureBox^ pictureBoxLogo;
		System::Windows::Forms::Button^ buttonContinuar;
		System::Windows::Forms::Timer^ timerAnimacion;
		System::ComponentModel::Container^ components;
		int pasoAnimacion;
		bool usandoImagenFondo;
		System::String^ ultimaRutaIntentada;

		System::String^ resolverRutaAsset(System::String^ nombreArchivo)
		{
			System::String^ ultimaIntentadaLocal = String::Empty;

			try
			{
				cli::array<System::String^>^ directoriosBase = gcnew cli::array<System::String^>
				{
					Application::StartupPath,
					Environment::CurrentDirectory
				};
				cli::array<System::String^>^ rutasRelativas = gcnew cli::array<System::String^>
				{
					Path::Combine(L"Assets", nombreArchivo),
					Path::Combine(L"UPlayTF", L"Assets", nombreArchivo)
				};

				for each (System::String ^ directorioBase in directoriosBase)
				{
					System::String^ directorioActual = directorioBase;

					for (int nivel = 0; nivel < 7 && !String::IsNullOrWhiteSpace(directorioActual); ++nivel)
					{
						for each (System::String ^ rutaRelativa in rutasRelativas)
						{
							System::String^ candidata = Path::Combine(directorioActual, rutaRelativa);
							ultimaIntentadaLocal = candidata;
							if (File::Exists(candidata))
							{
								this->ultimaRutaIntentada = candidata;
								return candidata;
							}
						}

						DirectoryInfo^ padre = Directory::GetParent(directorioActual);
						if (padre == nullptr)
						{
							break;
						}

						directorioActual = padre->FullName;
					}
				}
			}
			catch (Exception^)
			{
			}

			this->ultimaRutaIntentada = ultimaIntentadaLocal;
			return nullptr;
		}

		System::Drawing::Image^ cargarImagenAsset(System::String^ nombreArchivo)
		{
			System::String^ ruta = resolverRutaAsset(nombreArchivo);
			if (System::String::IsNullOrWhiteSpace(ruta))
			{
				return nullptr;
			}

			try
			{
				cli::array<System::Byte>^ contenido = File::ReadAllBytes(ruta);
				MemoryStream^ flujo = gcnew MemoryStream(contenido);
				Image^ temporal = Image::FromStream(flujo);
				Bitmap^ copia = gcnew Bitmap(temporal);
				delete temporal;
				delete flujo;
				return copia;
			}
			catch (Exception^)
			{
				return nullptr;
			}
		}

		void actualizarLayoutBranding()
		{
			int anchoBoton = 330;
			int altoBoton = 46;
			int yBotonObjetivo = this->ClientSize.Height - 92;
			int xBoton = (this->ClientSize.Width - anchoBoton) / 2;
			this->buttonContinuar->Size = System::Drawing::Size(anchoBoton, altoBoton);
			this->buttonContinuar->Location = System::Drawing::Point(xBoton, yBotonObjetivo);

			if (this->usandoImagenFondo)
			{
				this->pictureBoxLogo->Visible = false;
				return;
			}

			this->pictureBoxLogo->Size = System::Drawing::Size(206, 132);
			this->pictureBoxLogo->Location = System::Drawing::Point((this->ClientSize.Width - this->pictureBoxLogo->Width) / 2, 110);
		}

		void configurarBranding()
		{
			this->BackColor = Color::FromArgb(11, 15, 16);
			this->usandoImagenFondo = false;

			Image^ fondo = cargarImagenAsset(L"fondo_uplay.png");
			if (fondo != nullptr)
			{
				this->pictureBoxFondo->Image = fondo;
				this->usandoImagenFondo = true;
			}
			else
			{
				MessageBox::Show(
					L"No se encontro la imagen de splash. Ultima ruta intentada: " + this->ultimaRutaIntentada,
					L"Assets no encontrados",
					MessageBoxButtons::OK,
					MessageBoxIcon::Information
				);
			}

			Image^ logo = cargarImagenAsset(L"uplay_logo.png");
			if (logo != nullptr)
			{
				this->pictureBoxLogo->Image = logo;
			}

			this->pictureBoxLogo->Visible = !this->usandoImagenFondo && logo != nullptr;
			this->buttonContinuar->Visible = false;
			actualizarLayoutBranding();
		}

		void actualizarAnimacion()
		{
			int yBotonObjetivo = this->ClientSize.Height - 92;

			if (this->pasoAnimacion >= 10)
			{
				this->buttonContinuar->Visible = true;
				int desplazamientoBoton = this->pasoAnimacion < 16 ? (16 - this->pasoAnimacion) * 5 : 0;
				this->buttonContinuar->Location = System::Drawing::Point(this->buttonContinuar->Left, yBotonObjetivo + desplazamientoBoton);
			}

			if (!this->usandoImagenFondo && this->pictureBoxLogo->Visible)
			{
				int anchoInicial = 186;
				int anchoFinal = 206;
				int altoInicial = 118;
				int altoFinal = 132;
				int pasoNormalizado = this->pasoAnimacion > 12 ? 12 : this->pasoAnimacion;
				int anchoLogo = anchoInicial + ((anchoFinal - anchoInicial) * pasoNormalizado / 12);
				int altoLogo = altoInicial + ((altoFinal - altoInicial) * pasoNormalizado / 12);
				this->pictureBoxLogo->Size = System::Drawing::Size(anchoLogo, altoLogo);
				this->pictureBoxLogo->Location = System::Drawing::Point((this->ClientSize.Width - anchoLogo) / 2, 84);
			}

			if (this->pasoAnimacion >= 18)
			{
				this->timerAnimacion->Stop();
			}
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->pictureBoxFondo = (gcnew System::Windows::Forms::PictureBox());
			this->pictureBoxLogo = (gcnew System::Windows::Forms::PictureBox());
			this->buttonContinuar = (gcnew System::Windows::Forms::Button());
			this->timerAnimacion = (gcnew System::Windows::Forms::Timer(this->components));
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBoxFondo))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBoxLogo))->BeginInit();
			this->SuspendLayout();
			// 
			// pictureBoxFondo
			// 
			this->pictureBoxFondo->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->pictureBoxFondo->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pictureBoxFondo->Location = System::Drawing::Point(0, 0);
			this->pictureBoxFondo->Name = L"pictureBoxFondo";
			this->pictureBoxFondo->Size = System::Drawing::Size(1000, 580);
			this->pictureBoxFondo->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pictureBoxFondo->TabIndex = 0;
			this->pictureBoxFondo->TabStop = false;
			// 
			// pictureBoxLogo
			// 
			this->pictureBoxLogo->BackColor = System::Drawing::Color::Transparent;
			this->pictureBoxLogo->Location = System::Drawing::Point(347, 84);
			this->pictureBoxLogo->Name = L"pictureBoxLogo";
			this->pictureBoxLogo->Size = System::Drawing::Size(206, 132);
			this->pictureBoxLogo->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBoxLogo->TabIndex = 0;
			this->pictureBoxLogo->TabStop = false;
			// 
			// buttonContinuar
			// 
			this->buttonContinuar->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(0)),
				static_cast<System::Int32>(static_cast<System::Byte>(245)),
				static_cast<System::Int32>(static_cast<System::Byte>(200)));
			this->buttonContinuar->FlatAppearance->BorderSize = 0;
			this->buttonContinuar->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->buttonContinuar->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 11));
			this->buttonContinuar->ForeColor = System::Drawing::Color::Black;
			this->buttonContinuar->Location = System::Drawing::Point(335, 468);
			this->buttonContinuar->Name = L"buttonContinuar";
			this->buttonContinuar->Size = System::Drawing::Size(330, 46);
			this->buttonContinuar->TabIndex = 3;
			this->buttonContinuar->Text = L"Continuar como Samuel Rodriguez";
			this->buttonContinuar->UseVisualStyleBackColor = false;
			this->buttonContinuar->Visible = false;
			this->buttonContinuar->Click += gcnew System::EventHandler(this, &SplashForm::buttonContinuar_Click);
			// 
			// timerAnimacion
			// 
			this->timerAnimacion->Interval = 50;
			this->timerAnimacion->Tick += gcnew System::EventHandler(this, &SplashForm::timerAnimacion_Tick);
			// 
			// SplashForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(15)),
				static_cast<System::Int32>(static_cast<System::Byte>(16)));
			this->ClientSize = System::Drawing::Size(1000, 580);
			this->Controls->Add(this->buttonContinuar);
			this->Controls->Add(this->pictureBoxLogo);
			this->Controls->Add(this->pictureBoxFondo);
			this->DoubleBuffered = true;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"SplashForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UPlay";
			this->Shown += gcnew System::EventHandler(this, &SplashForm::SplashForm_Shown);
			this->Resize += gcnew System::EventHandler(this, &SplashForm::SplashForm_Resize);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBoxFondo))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBoxLogo))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion

	private: System::Void cerrarAplicacion(System::Object^ sender, System::Windows::Forms::FormClosedEventArgs^ e)
	{
		this->Close();
	}

	private: System::Void SplashForm_Shown(System::Object^ sender, System::EventArgs^ e)
	{
		this->pasoAnimacion = 0;
		this->buttonContinuar->Visible = false;
		actualizarLayoutBranding();
		this->timerAnimacion->Start();
	}

	private: System::Void SplashForm_Resize(System::Object^ sender, System::EventArgs^ e)
	{
		actualizarLayoutBranding();
	}

	private: System::Void timerAnimacion_Tick(System::Object^ sender, System::EventArgs^ e)
	{
		++this->pasoAnimacion;
		actualizarAnimacion();
	}

	private: System::Void buttonContinuar_Click(System::Object^ sender, System::EventArgs^ e)
	{
		MainForm^ main = gcnew MainForm();
		main->FormClosed += gcnew FormClosedEventHandler(this, &SplashForm::cerrarAplicacion);
		main->Show();
		this->Hide();
	}
	};
}

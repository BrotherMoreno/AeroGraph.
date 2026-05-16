#pragma once
// ============================================================
//  VUELOS AEREOS PERU - LATAM & SKY
//  Matematica Discreta – UPC 2026-01
//  AeroGraph v2.0:
//    * Grafo DIRIGIDO
//    * Multiplicación matricial real M2 y M3 
//    * Diferenciación por aerolínea (LATAM / SKY)
//    * 18 ciudades con aeropuertos comerciales reales en Perú
//    * Panel de matriz de adyacencia visible
//    * Modo de visualización: grafo dirigido con flechas
//    * Estadísticas de conectividad en tiempo real
//    * ComboBox de aerolínea al agregar vuelo
//    * Leyenda de colores por aerolínea
// ============================================================

namespace VuelosAereosApp {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Collections::Generic;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Text;

  
    //  Struct para una arista dirigida con aerolínea
    value struct Arista {
        int origen;
        int destino;
        int aerolinea; // 0 = LATAM, 1 = SKY, 2 = Ambas
    };

    public ref class Form1 : public Form
    {
    public:
        Form1(void) {
            InitializeComponent();
            inicializar();
        }

    private:
        // -Datos del grafo -
        array<String^>^ ciudades;
        array<int, 2>^ matriz;        // M (adyacencia dirigida)
        array<int, 2>^ matrizAero;  
        List<Arista>^ aristas;      
        Dictionary<String^, Point>^ posBase;
        int n;

        //  UI principal 
        Panel^ panelControl;
        TabControl^ tabMain;
        TabPage^ tabRutas;
        TabPage^ tabMatriz;
        TabPage^ tabStats;

        // Tab Rutas
        Label^ lblTitulo;
        ComboBox^ cbO;
        ComboBox^ cbD;
        ComboBox^ cbAerolinea;
        Button^ btnAdd;
        Button^ btnCheck;
        Button^ btnLimpiarRuta;
        RichTextBox^ rtbResultado;
        Label^ lblTeoria;
        CheckBox^ chkDirigido;

        // Tab Matriz
        DataGridView^ dgvMatriz;
        Label^ lblMatrizTitulo;
        Button^ btnMostrarM2;
        Button^ btnMostrarM3;
        Label^ lblMatrizInfo;

        // Tab Stats
        Label^ lblStats;

        // Animación
        Timer^ timerAnim;
        Image^ mapa;
        Rectangle     mapaArea;
        List<int>^ rutaActual;
        int           animStep;
        float         animT;
        int           hoverIdx;
        bool          mostrarDirigido;

#pragma region InitializeComponent
        void InitializeComponent(void) {
            this->Text = "AeroGraph v2.0 - Vuelos Aereos Peru | Matematica Discreta UPC";
            this->Size = Drawing::Size(1340, 820);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::FromArgb(10, 18, 36);
            this->ForeColor = Color::White;
            this->Font = gcnew Drawing::Font("Segoe UI", 10.0f, FontStyle::Regular, GraphicsUnit::Point);
            this->DoubleBuffered = true;
            this->MinimumSize = Drawing::Size(1100, 700);

            // ── Panel lateral ------------------------------------------
            panelControl = gcnew Panel();
            panelControl->BackColor = Color::FromArgb(20, 30, 55);
            panelControl->Location = Point(12, 12);
            panelControl->Size = Drawing::Size(370, 780);
            panelControl->BorderStyle = BorderStyle::None;

            // Título
            lblTitulo = gcnew Label();
            lblTitulo->Text = "VUELOS AEREOS PERU";
            lblTitulo->Font = gcnew Drawing::Font("Segoe UI", 15.0f, FontStyle::Bold, GraphicsUnit::Point);
            lblTitulo->ForeColor = Color::FromArgb(96, 165, 250);
            lblTitulo->Location = Point(16, 18);
            lblTitulo->Size = Drawing::Size(340, 36);

            Label^ lblSub = gcnew Label();
            lblSub->Text = "Grafos dirigidos - Matrices - LATAM & SKY";
            lblSub->Font = gcnew Drawing::Font("Segoe UI", 9.0f, FontStyle::Regular, GraphicsUnit::Point);
            lblSub->ForeColor = Color::FromArgb(100, 116, 139);
            lblSub->Location = Point(18, 54);
            lblSub->AutoSize = true;

            // Separador visual
            Label^ sep1 = crearSeparador(Point(16, 80));

            // Origen
            Label^ lblO = crearLabel("Origen", Point(16, 92), true);
            cbO = crearCombo(Point(16, 112));

            // Destino
            Label^ lblD = crearLabel("Destino", Point(16, 152), true);
            cbD = crearCombo(Point(16, 172));

            // Aerolinea
            Label^ lblAero = crearLabel("Aerolinea (al agregar)", Point(16, 212), true);
            cbAerolinea = gcnew ComboBox();
            cbAerolinea->Location = Point(16, 232);
            cbAerolinea->Size = Drawing::Size(338, 30);
            cbAerolinea->Font = gcnew Drawing::Font("Segoe UI", 10.0f, FontStyle::Regular, GraphicsUnit::Point);
            cbAerolinea->BackColor = Color::FromArgb(40, 55, 80);
            cbAerolinea->ForeColor = Color::White;
            cbAerolinea->DropDownStyle = ComboBoxStyle::DropDownList;
            cbAerolinea->Items->Add("LATAM");
            cbAerolinea->Items->Add("SKY");
            cbAerolinea->Items->Add("Ambas aerolineas");
            cbAerolinea->SelectedIndex = 0;

            // Botones
            Label^ sep2 = crearSeparador(Point(16, 274));

            btnAdd = crearBoton("(+) Agregar Vuelo Dirigido", Point(16, 284),
                Color::FromArgb(5, 150, 105));
            btnCheck = crearBoton(">>> Verificar Rutas (0-1-2 escalas)", Point(16, 336),
                Color::FromArgb(37, 99, 235));
            btnLimpiarRuta = crearBoton("(x) Limpiar Ruta", Point(16, 388),
                Color::FromArgb(100, 116, 139));
            btnLimpiarRuta->Size = Drawing::Size(338, 34);
            btnLimpiarRuta->Font = gcnew Drawing::Font("Segoe UI", 9.0f, FontStyle::Regular, GraphicsUnit::Point);

            // CheckBox grafo dirigido
            chkDirigido = gcnew CheckBox();
            chkDirigido->Text = "Mostrar flechas (grafo dirigido)";
            chkDirigido->Location = Point(16, 432);
            chkDirigido->Size = Drawing::Size(338, 24);
            chkDirigido->ForeColor = Color::FromArgb(148, 163, 184);
            chkDirigido->Checked = true;

            // Resultado
            Label^ sep3 = crearSeparador(Point(16, 464));
            Label^ lblRes = crearLabel("Resultado del analisis", Point(16, 472), true);

            rtbResultado = gcnew RichTextBox();
            rtbResultado->Location = Point(16, 492);
            rtbResultado->Size = Drawing::Size(338, 210);
            rtbResultado->BackColor = Color::FromArgb(15, 23, 42);
            rtbResultado->ForeColor = Color::FromArgb(226, 232, 240);
            rtbResultado->Font = gcnew Drawing::Font("Consolas", 9.5f, FontStyle::Regular, GraphicsUnit::Point);
            rtbResultado->ReadOnly = true;
            rtbResultado->BorderStyle = BorderStyle::None;
            rtbResultado->ScrollBars = RichTextBoxScrollBars::Vertical;

            // Leyenda aerolineas
            Label^ lblLeyenda = gcnew Label();
            lblLeyenda->Text = "[ ] LATAM  azul    [ ] SKY  naranja    [ ] Ambas  verde";
            lblLeyenda->ForeColor = Color::FromArgb(100, 116, 139);
            lblLeyenda->Font = gcnew Drawing::Font("Segoe UI", 8.5f, FontStyle::Regular, GraphicsUnit::Point);
            lblLeyenda->Location = Point(16, 710);
            lblLeyenda->Size = Drawing::Size(338, 20);

            lblTeoria = gcnew Label();
            lblTeoria->Location = Point(16, 732);
            lblTeoria->Size = Drawing::Size(338, 36);
            lblTeoria->Font = gcnew Drawing::Font("Segoe UI", 8.0f, FontStyle::Italic, GraphicsUnit::Point);
            lblTeoria->ForeColor = Color::FromArgb(71, 85, 105);
            lblTeoria->Text = "Relaciones binarias - Grafos dirigidos - M, M2, M3\nMatematica Discreta UPC 2026-01";

            panelControl->Controls->Add(lblTitulo);
            panelControl->Controls->Add(lblSub);
            panelControl->Controls->Add(sep1);
            panelControl->Controls->Add(lblO);
            panelControl->Controls->Add(cbO);
            panelControl->Controls->Add(lblD);
            panelControl->Controls->Add(cbD);
            panelControl->Controls->Add(lblAero);
            panelControl->Controls->Add(cbAerolinea);
            panelControl->Controls->Add(sep2);
            panelControl->Controls->Add(btnAdd);
            panelControl->Controls->Add(btnCheck);
            panelControl->Controls->Add(btnLimpiarRuta);
            panelControl->Controls->Add(chkDirigido);
            panelControl->Controls->Add(sep3);
            panelControl->Controls->Add(lblRes);
            panelControl->Controls->Add(rtbResultado);
            panelControl->Controls->Add(lblLeyenda);
            panelControl->Controls->Add(lblTeoria);

            // TabControl (Matriz y Estadísticas) 

            //  Timer animación 
            timerAnim = gcnew Timer();
            timerAnim->Interval = 18;
            timerAnim->Tick += gcnew EventHandler(this, &Form1::tickAnim);

            // Eventos 
            btnAdd->Click += gcnew EventHandler(this, &Form1::agregarRuta);
            btnCheck->Click += gcnew EventHandler(this, &Form1::verificarRuta);
            btnLimpiarRuta->Click += gcnew EventHandler(this, &Form1::limpiarRuta);
            chkDirigido->CheckedChanged += gcnew EventHandler(this, &Form1::onToggleDirigido);

            this->Controls->Add(panelControl);
            this->Resize += gcnew EventHandler(this, &Form1::onResize);
            this->MouseMove += gcnew MouseEventHandler(this, &Form1::onMouseMove);
            this->Paint += gcnew PaintEventHandler(this, &Form1::OnPaintCustom);
        }
#pragma endregion

        // ---------------------------------------------------───────────
        //  HELPERS UI
        // ---------------------------------------------------───────────
        Label^ crearLabel(String^ texto, Point pos, bool bold) {
            Label^ l = gcnew Label();
            l->Text = texto;
            l->Location = pos;
            l->AutoSize = true;
            l->ForeColor = bold ? Color::FromArgb(203, 213, 225) : Color::FromArgb(148, 163, 184);
            l->Font = gcnew Drawing::Font("Segoe UI", 9.0f,
                bold ? FontStyle::Bold : FontStyle::Regular, GraphicsUnit::Point);
            return l;
        }

        Label^ crearSeparador(Point pos) {
            Label^ l = gcnew Label();
            l->Location = pos;
            l->Size = Drawing::Size(338, 1);
            l->BackColor = Color::FromArgb(40, 55, 80);
            return l;
        }

        ComboBox^ crearCombo(Point pos) {
            ComboBox^ c = gcnew ComboBox();
            c->Location = pos;
            c->Size = Drawing::Size(338, 30);
            c->Font = gcnew Drawing::Font("Segoe UI", 10.5f, FontStyle::Regular, GraphicsUnit::Point);
            c->BackColor = Color::FromArgb(40, 55, 80);
            c->ForeColor = Color::White;
            c->DropDownStyle = ComboBoxStyle::DropDownList;
            return c;
        }

        Button^ crearBoton(String^ texto, Point pos, Color bg) {
            Button^ b = gcnew Button();
            b->Text = texto;
            b->Location = pos;
            b->Size = Drawing::Size(338, 42);
            b->Font = gcnew Drawing::Font("Segoe UI", 10.5f, FontStyle::Bold, GraphicsUnit::Point);
            b->BackColor = bg;
            b->ForeColor = Color::White;
            b->FlatStyle = FlatStyle::Flat;
            b->FlatAppearance->BorderSize = 0;
            b->Cursor = Cursors::Hand;
            return b;
        }

        // ---------------------------------------------------───────────
        //  INICIALIZACIÓN DEL GRAFO
        // ---------------------------------------------------───────────
        void inicializar() {
            // 18 ciudades con aeropuertos comerciales reales en Perú
            ciudades = gcnew array<String^>{
                "Lima", "Cusco", "Arequipa", "Trujillo", "Chiclayo", "Piura",
                    "Iquitos", "Puerto Maldonado", "Tarapoto", "Pucallpa", "Juliaca",
                    "Tacna", "Cajamarca", "Ayacucho", "Huaraz", "Chimbote",
                    "Tumbes", "Huanuco"
            };
            n = ciudades->Length;
            matriz = gcnew array<int, 2>(n, n);
            matrizAero = gcnew array<int, 2>(n, n);
            aristas = gcnew List<Arista>();
            posBase = gcnew Dictionary<String^, Point>();

            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    matrizAero[i, j] = -1;

            // Coordenadas sobre imagen 630630
            posBase["Tumbes"] = Point(187, 122);
            posBase["Piura"] = Point(178, 180);
            posBase["Chiclayo"] = Point(215, 225);
            posBase["Cajamarca"] = Point(252, 205);
            posBase["Trujillo"] = Point(236, 268);
            posBase["Chimbote"] = Point(250, 308);
            posBase["Huaraz"] = Point(262, 340);
            posBase["Iquitos"] = Point(355, 150);
            posBase["Tarapoto"] = Point(303, 206);
            posBase["Huanuco"] = Point(286, 298);
            posBase["Pucallpa"] = Point(318, 346);
            posBase["Lima"] = Point(262, 390);
            posBase["Ayacucho"] = Point(305, 442);
            posBase["Cusco"] = Point(341, 407);
            posBase["Puerto Maldonado"] = Point(393, 387);
            posBase["Arequipa"] = Point(331, 488);
            posBase["Juliaca"] = Point(387, 458);
            posBase["Tacna"] = Point(388, 558);

            for each (String ^ c in ciudades) {
                cbO->Items->Add(c);
                cbD->Items->Add(c);
            }


            //  RUTAS LATAM PERÚ (aerolinea = 0)
            //  Lima es el hub principal. 

            conectarDirigido("Lima", "Cusco", 0);
            conectarDirigido("Cusco", "Lima", 0);
            conectarDirigido("Lima", "Arequipa", 0);
            conectarDirigido("Arequipa", "Lima", 0);
            conectarDirigido("Lima", "Trujillo", 0);
            conectarDirigido("Trujillo", "Lima", 0);
            conectarDirigido("Lima", "Chiclayo", 0);
            conectarDirigido("Chiclayo", "Lima", 0);
            conectarDirigido("Lima", "Piura", 0);
            conectarDirigido("Piura", "Lima", 0);
            conectarDirigido("Lima", "Iquitos", 0);
            conectarDirigido("Iquitos", "Lima", 0);
            conectarDirigido("Lima", "Juliaca", 0);
            conectarDirigido("Juliaca", "Lima", 0);
            conectarDirigido("Lima", "Tacna", 0);
            conectarDirigido("Tacna", "Lima", 0);
            conectarDirigido("Lima", "Puerto Maldonado", 0);
            conectarDirigido("Puerto Maldonado", "Lima", 0);
            // Regionales LATAM 
            conectarDirigido("Cusco", "Arequipa", 0);
            conectarDirigido("Arequipa", "Cusco", 0);
            conectarDirigido("Cusco", "Puerto Maldonado", 0);
            conectarDirigido("Puerto Maldonado", "Cusco", 0);
            conectarDirigido("Arequipa", "Juliaca", 0);
            conectarDirigido("Juliaca", "Arequipa", 0);
            conectarDirigido("Arequipa", "Tacna", 0);
            conectarDirigido("Tacna", "Arequipa", 0);

            //  RUTAS SKY AIRLINE PERÚ 
            conectarDirigido("Lima", "Cajamarca", 1);
            conectarDirigido("Cajamarca", "Lima", 1);
            conectarDirigido("Lima", "Tarapoto", 1);
            conectarDirigido("Tarapoto", "Lima", 1);
            conectarDirigido("Lima", "Pucallpa", 1);
            conectarDirigido("Pucallpa", "Lima", 1);
            conectarDirigido("Lima", "Ayacucho", 1);
            conectarDirigido("Ayacucho", "Lima", 1);
            conectarDirigido("Lima", "Huaraz", 1);
            conectarDirigido("Huaraz", "Lima", 1);
            conectarDirigido("Lima", "Tumbes", 1);
            conectarDirigido("Tumbes", "Lima", 1);
            conectarDirigido("Lima", "Chimbote", 1);
            conectarDirigido("Chimbote", "Lima", 1);
            conectarDirigido("Lima", "Huanuco", 1);
            conectarDirigido("Huanuco", "Lima", 1);
            // Regionales SKY 
            conectarDirigido("Trujillo", "Chiclayo", 1);
            conectarDirigido("Chiclayo", "Trujillo", 1);
            conectarDirigido("Iquitos", "Tarapoto", 1);
            conectarDirigido("Tarapoto", "Iquitos", 1);
            conectarDirigido("Cusco", "Juliaca", 1);
            conectarDirigido("Juliaca", "Cusco", 1);

            try { mapa = Image::FromFile("peru.jpg"); }
            catch (...) { mapa = nullptr; }

            rutaActual = gcnew List<int>();
            animStep = 0;
            animT = 0.0f;
            hoverIdx = -1;
            mostrarDirigido = true;
            recalcularMapaArea();

            // Mensaje de bienvenida
            rtbResultado->Text =
                "Selecciona origen y destino,\r\n"
                "luego presiona [Verificar Rutas].\r\n\r\n"
                "El sistema analiza:\r\n"
                "  * Vuelos directos (M)\r\n"
                "  * 1 escala (M2)\r\n"
                "  * 2 escalas (M3)\r\n\r\n"
                "Diferencia rutas LATAM y SKY.\r\n"
                "Grafo DIRIGIDO activado.";
        }

        //  CONEXIÓN DIRIGIDA 
        void conectarDirigido(String^ a, String^ b, int aerolinea) {
            int i = Array::IndexOf(ciudades, a);
            int j = Array::IndexOf(ciudades, b);
            if (i < 0 || j < 0) return;

            if (matriz[i, j] == 0) {
                // Arco nuevo
                matriz[i, j] = 1;
                matrizAero[i, j] = aerolinea;
                Arista ar; ar.origen = i; ar.destino = j; ar.aerolinea = aerolinea;
                aristas->Add(ar);
            }
            else {
                // Ya existe: marca como "ambas"
                matrizAero[i, j] = 2;
                for (int k = 0; k < aristas->Count; k++) {
                    Arista ar = aristas[k];
                    if (ar.origen == i && ar.destino == j) {
                        ar.aerolinea = 2;
                        aristas[k] = ar;
                    }
                }
            }
        }

        //  Multiplicacion de matrices -> sección 3.5 del informe (afirma esa seccion respecto al informe)
        //  Devuelve la cantidad de caminos de longitud 'pasos'
        array<int, 2>^ multiplicarMatriz(array<int, 2>^ A, array<int, 2>^ B) {
            array<int, 2>^ C = gcnew array<int, 2>(n, n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    for (int k = 0; k < n; k++)
                        C[i, j] += A[i, k] * B[k, j];
            return C;
        }

        //  VERIFICAR RUTAS  

        void verificarRuta(Object^, EventArgs^) {
            int o = cbO->SelectedIndex, d = cbD->SelectedIndex;
            if (o < 0 || d < 0) {
                rtbResultado->Text = "[!]  Selecciona origen y destino.";
                return;
            }
            if (o == d) {
                rtbResultado->Text = "[!]  Origen y destino son iguales.";
                return;
            }

            rutaActual->Clear();

            // Calcular M2 y M3
            array<int, 2>^ M2 = multiplicarMatriz(matriz, matriz);
            array<int, 2>^ M3 = multiplicarMatriz(M2, matriz);

            StringBuilder^ sb = gcnew StringBuilder();
            sb->AppendLine("==============================");
            sb->AppendLine("  " + ciudades[o] + "  ->  " + ciudades[d]);
            sb->AppendLine("==============================");

            bool hayAlgo = false;

            // Vuelo directo (M)
            if (matriz[o, d] == 1) {
                hayAlgo = true;
                String^ aero = nombreAerolinea(matrizAero[o, d]);
                sb->AppendLine("\r\n[DIRECTO] VUELO DIRECTO");
                sb->AppendLine("  " + ciudades[o] + " -> " + ciudades[d]);
                sb->AppendLine("  Aerolinea: " + aero);
                rutaActual->Add(o); rutaActual->Add(d);
            }

            // 1 Escala (M2)
            bool hay1escala = false;
            for (int i = 0; i < n; i++) {
                if (i == o || i == d) continue;
                if (matriz[o, i] == 1 && matriz[i, d] == 1) {
                    if (!hay1escala) {
                        sb->AppendLine("\r\n[1 ESC]  CON 1 ESCALA  (M2)");
                        hay1escala = true; hayAlgo = true;
                    }
                    String^ a1 = nombreAerolinea(matrizAero[o, i]);
                    String^ a2 = nombreAerolinea(matrizAero[i, d]);
                    sb->AppendLine("  " + ciudades[o] + " -> " + ciudades[i]
                        + " (" + a1 + ")");
                    sb->AppendLine("  " + ciudades[i] + " -> " + ciudades[d]
                        + " (" + a2 + ")");
                    sb->AppendLine("  ---------------------");
                    if (rutaActual->Count == 0) {
                        rutaActual->Add(o); rutaActual->Add(i); rutaActual->Add(d);
                    }
                }
            }
            // Confirmar con M2
            if (hay1escala) {
                sb->AppendLine("  [M2](" + o + "," + d + ") = "
                    + M2[o, d].ToString() + " camino(s)");
            }

            //  2 Escalas (M3) 
            bool hay2escalas = false;
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (i == o || i == d || j == o || j == d || i == j) continue;
                    if (matriz[o, i] == 1 && matriz[i, j] == 1 && matriz[j, d] == 1) {
                        if (!hay2escalas) {
                            sb->AppendLine("\r\n[2 ESC]  CON 2 ESCALAS  (M3)");
                            hay2escalas = true; hayAlgo = true;
                        }
                        String^ a1 = nombreAerolinea(matrizAero[o, i]);
                        String^ a2 = nombreAerolinea(matrizAero[i, j]);
                        String^ a3 = nombreAerolinea(matrizAero[j, d]);
                        sb->AppendLine("  " + ciudades[o] + " -> " + ciudades[i]
                            + " (" + a1 + ")");
                        sb->AppendLine("  " + ciudades[i] + " -> " + ciudades[j]
                            + " (" + a2 + ")");
                        sb->AppendLine("  " + ciudades[j] + " -> " + ciudades[d]
                            + " (" + a3 + ")");
                        sb->AppendLine("  ---------------------");
                        if (rutaActual->Count == 0) {
                            rutaActual->Add(o); rutaActual->Add(i);
                            rutaActual->Add(j); rutaActual->Add(d);
                        }
                    }
                }
            }
            if (hay2escalas) {
                sb->AppendLine("  [M3](" + o + "," + d + ") = "
                    + M3[o, d].ToString() + " camino(s)");
            }

            if (!hayAlgo) {
                sb->AppendLine("\r\n[---] Sin ruta con maximo 2 escalas.");
                sb->AppendLine("  La red no conecta estos nodos");
                sb->AppendLine("  dentro del alcance M3.");
            }

            // Estadísticas generales
            sb->AppendLine("\r\n------------------------------");
            sb->AppendLine("  M2[" + o + "," + d + "] = " + M2[o, d]);
            sb->AppendLine("  M3[" + o + "," + d + "] = " + M3[o, d]);

            rtbResultado->Text = sb->ToString();

            if (rutaActual->Count >= 2) iniciarAnim();
            else timerAnim->Stop();
            Invalidate();
        }


        //  AGREGAR VUELO DIRIGIDO

        void agregarRuta(Object^, EventArgs^) {
            int o = cbO->SelectedIndex, d = cbD->SelectedIndex;
            int aero = cbAerolinea->SelectedIndex; // 0=LATAM,1=SKY,2=Ambas
            if (o < 0 || d < 0) {
                rtbResultado->Text = "[!]  Selecciona origen y destino.";
                return;
            }
            if (o == d) {
                rtbResultado->Text = "[!]  Origen y destino son iguales.";
                return;
            }
            conectarDirigido(ciudades[o], ciudades[d], aero);
            rtbResultado->Text = "[OK]  Vuelo agregado:\r\n"
                + "  " + ciudades[o] + " -> " + ciudades[d] + "\r\n"
                + "  Aerolinea: " + nombreAerolinea(aero) + "\r\n"
                + "  (Grafo dirigido - solo IDA)";
            Invalidate();
        }

        void limpiarRuta(Object^, EventArgs^) {
            rutaActual->Clear();
            timerAnim->Stop();
            rtbResultado->Text = "Ruta limpiada. Selecciona nuevas ciudades.";
            Invalidate();
        }

        void onToggleDirigido(Object^, EventArgs^) {
            mostrarDirigido = chkDirigido->Checked;
            Invalidate();
        }

        String^ nombreAerolinea(int a) {
            if (a == 0) return "LATAM";
            if (a == 1) return "SKY";
            if (a == 2) return "LATAM + SKY";
            return "?";
        }


        //  ANIMACIÓN flecha 

        void iniciarAnim() {
            animStep = 0; animT = 0.0f;
            timerAnim->Start();
        }

        void tickAnim(Object^, EventArgs^) {
            if (rutaActual->Count < 2) { timerAnim->Stop(); return; }
            animT += 0.040f;
            if (animT >= 1.0f) {
                animT = 0.0f; animStep++;
                if (animStep >= rutaActual->Count - 1) {
                    timerAnim->Stop();
                }
            }
            Invalidate();
        }


        //  LAYOUT

        void recalcularMapaArea() {
            int px = panelControl->Right + 14;
            mapaArea = Rectangle(px, 12,
                this->ClientSize.Width - px - 12,
                this->ClientSize.Height - 24);
        }

        Point escalar(Point p) {
            int x = mapaArea.X + (int)(p.X * mapaArea.Width / 630.0);
            int y = mapaArea.Y + (int)(p.Y * mapaArea.Height / 630.0);
            return Point(x, y);
        }

        void onResize(Object^, EventArgs^) {
            panelControl->Height = this->ClientSize.Height - 24;
            recalcularMapaArea();
            Invalidate();
        }

        void onMouseMove(Object^, MouseEventArgs^ e) {
            hoverIdx = -1;
            for (int i = 0; i < n; i++) {
                Point p = escalar(posBase[ciudades[i]]);
                if (Rectangle(p.X - 10, p.Y - 10, 20, 20).Contains(e->Location)) {
                    hoverIdx = i; break;
                }
            }
            if (mapaArea.Contains(e->Location)) {
                int px = (int)((e->X - mapaArea.X) * 630.0 / mapaArea.Width);
                int py = (int)((e->Y - mapaArea.Y) * 630.0 / mapaArea.Height);
                this->Text = "CALIBRADOR  X=" + px + "  Y=" + py
                    + "   |   Vuelos Aereos Peru - LATAM & SKY";
            }
            Invalidate();
        }

      
    protected:
        virtual void OnPaint(PaintEventArgs^ e) override {
            Form::OnPaint(e);
            OnPaintCustom(this, e);
        }

        void OnPaintCustom(Object^, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAlias;

            // img(mapa Perú)
            if (mapa != nullptr)
                g->DrawImage(mapa, mapaArea);
            else {
                //fondo azul
                array<Color>^ cols = { Color::FromArgb(12, 22, 48), Color::FromArgb(20, 35, 70) };
                array<float>^ pos = { 0.0f, 1.0f };
                LinearGradientBrush^ bg = gcnew LinearGradientBrush(
                    mapaArea,
                    Color::FromArgb(12, 22, 48),
                    Color::FromArgb(20, 35, 70),
                    LinearGradientMode::Vertical);
                g->FillRectangle(bg, mapaArea);
            }

            // Borde del área del mapa
            g->DrawRectangle(gcnew Pen(Color::FromArgb(40, 60, 100), 2), mapaArea);

            // Arcos del grafo dirigido 
            for each (Arista ar in aristas) {
                Point p1 = escalar(posBase[ciudades[ar.origen]]);
                Point p2 = escalar(posBase[ciudades[ar.destino]]);

                // Color por aerolínea
                Color c;
                if (ar.aerolinea == 0)      c = Color::FromArgb(180, 59, 130, 246);  
                else if (ar.aerolinea == 1) c = Color::FromArgb(180, 251, 146, 60);  
                else                        c = Color::FromArgb(160, 167, 243, 208); 

                Pen^ pen = gcnew Pen(c, mostrarDirigido ? 1.8f : 1.4f);
                if (mostrarDirigido)
                    pen->CustomEndCap = gcnew AdjustableArrowCap(5, 5, true);
                g->DrawLine(pen, p1, p2);
            }

            // Ruta animada
            if (rutaActual->Count >= 2) {
                Pen^ penAnim = gcnew Pen(Color::FromArgb(250, 250, 255), 4);
                penAnim->DashStyle = DashStyle::Dash;
                penAnim->CustomEndCap = gcnew AdjustableArrowCap(6, 6, true);

                // Tramos ya recorridos
                for (int k = 0; k < animStep && k < rutaActual->Count - 1; k++) {
                    Point a = escalar(posBase[ciudades[rutaActual[k]]]);
                    Point b = escalar(posBase[ciudades[rutaActual[k + 1]]]);
                    g->DrawLine(gcnew Pen(Color::FromArgb(253, 224, 71), 4), a, b);
                }
                // Tramo en progreso
                if (animStep < rutaActual->Count - 1) {
                    Point a = escalar(posBase[ciudades[rutaActual[animStep]]]);
                    Point b = escalar(posBase[ciudades[rutaActual[animStep + 1]]]);
                    Point mid((int)(a.X + (b.X - a.X) * animT),
                        (int)(a.Y + (b.Y - a.Y) * animT));
                    g->DrawLine(penAnim, a, mid);
                }
            }

            // Nodos
            for (int i = 0; i < n; i++) {
                Point p = escalar(posBase[ciudades[i]]);
                int r = (i == hoverIdx) ? 10 : 6;

                // Halo suave
                if (i == hoverIdx) {
                    g->FillEllipse(
                        gcnew SolidBrush(Color::FromArgb(50, 253, 224, 71)),
                        p.X - r - 4, p.Y - r - 4, (r + 4) * 2, (r + 4) * 2);
                }

                // ¿Nodo en ruta actual?
                bool enRuta = rutaActual->Contains(i);
                Color nColor = enRuta
                    ? Color::FromArgb(253, 224, 71)
                    : (i == hoverIdx ? Color::FromArgb(253, 224, 71)
                        : Color::FromArgb(96, 130, 182));

                // Sombra
                g->FillEllipse(gcnew SolidBrush(Color::FromArgb(60, 0, 0, 0)),
                    p.X - r + 2, p.Y - r + 2, r * 2, r * 2);
                // Nodo
                g->FillEllipse(gcnew SolidBrush(nColor),
                    p.X - r, p.Y - r, r * 2, r * 2);
                // Borde
                g->DrawEllipse(gcnew Pen(Color::FromArgb(200, 200, 255), 1.2f),
                    p.X - r, p.Y - r, r * 2, r * 2);

                // Etiqueta
                Color txtColor = enRuta ? Color::FromArgb(30, 30, 30) : Color::White;
                Brush^ txtBrush = gcnew SolidBrush(txtColor);

                // Fondo semi-transparente para legibilidad
                SizeF sz = g->MeasureString(ciudades[i],
                    gcnew Drawing::Font("Segoe UI", 8.0f, FontStyle::Bold, GraphicsUnit::Point));
                g->FillRectangle(
                    gcnew SolidBrush(Color::FromArgb(140, 10, 18, 36)),
                    RectangleF((float)(p.X + r + 2), (float)(p.Y - 9), sz.Width + 2.0f, sz.Height));
                g->DrawString(ciudades[i],
                    gcnew Drawing::Font("Segoe UI", 8.0f, FontStyle::Bold, GraphicsUnit::Point),
                    txtBrush,
                    (float)(p.X + r + 3), (float)(p.Y - 8));
            }

            // Panel de leyenda inferior
            dibujarLeyendaMapa(g);

            //Panel de estadísticas flotante
            dibujarPanelStats(g);
        }

        void dibujarLeyendaMapa(Graphics^ g) {
            int bx = mapaArea.X + 8;
            int by = mapaArea.Bottom - 68;
            int bw = 230, bh = 60;

            // Fondo
            g->FillRectangle(gcnew SolidBrush(Color::FromArgb(190, 10, 18, 36)),
                bx, by, bw, bh);
            g->DrawRectangle(gcnew Pen(Color::FromArgb(40, 60, 100), 1),
                bx, by, bw, bh);

            Drawing::Font^ fLey = gcnew Drawing::Font("Segoe UI", 8.5f, FontStyle::Regular, GraphicsUnit::Point);
            g->DrawString("LATAM", fLey, gcnew SolidBrush(Color::FromArgb(59, 130, 246)), bx + 24, by + 8);
            g->DrawString("SKY", fLey, gcnew SolidBrush(Color::FromArgb(251, 146, 60)), bx + 24, by + 26);
            g->DrawString("Ambas", fLey, gcnew SolidBrush(Color::FromArgb(167, 243, 208)), bx + 24, by + 44);

            g->FillRectangle(gcnew SolidBrush(Color::FromArgb(59, 130, 246)), bx + 8, by + 10, 14, 4);
            g->FillRectangle(gcnew SolidBrush(Color::FromArgb(251, 146, 60)), bx + 8, by + 28, 14, 4);
            g->FillRectangle(gcnew SolidBrush(Color::FromArgb(167, 243, 208)), bx + 8, by + 46, 14, 4);
        }

        void dibujarPanelStats(Graphics^ g) {
            // Contar arcos por aerolínea
            int cLatam = 0, cSky = 0, cAmbas = 0;
            for each (Arista ar in aristas) {
                if (ar.aerolinea == 0) cLatam++;
                else if (ar.aerolinea == 1) cSky++;
                else cAmbas++;
            }

            // Grado de cada nodo
            int maxGrado = 0; String^ hubNombre = "";
            for (int i = 0; i < n; i++) {
                int g2 = 0;
                for (int j = 0; j < n; j++) g2 += matriz[i, j];
                if (g2 > maxGrado) { maxGrado = g2; hubNombre = ciudades[i]; }
            }

            int bx = mapaArea.Right - 210;
            int by = mapaArea.Y + 8;
            int bw = 200, bh = 120;

            g->FillRectangle(gcnew SolidBrush(Color::FromArgb(200, 10, 18, 36)), bx, by, bw, bh);
            g->DrawRectangle(gcnew Pen(Color::FromArgb(40, 60, 100), 1), bx, by, bw, bh);

            Drawing::Font^ fStat = gcnew Drawing::Font("Segoe UI", 8.5f, FontStyle::Regular, GraphicsUnit::Point);
            Drawing::Font^ fBold = gcnew Drawing::Font("Segoe UI", 8.5f, FontStyle::Bold, GraphicsUnit::Point);
            Brush^ bW = gcnew SolidBrush(Color::FromArgb(203, 213, 225));
            Brush^ bA = gcnew SolidBrush(Color::FromArgb(96, 165, 250));

            g->DrawString("ESTADISTICAS DE RED", fBold, bA, (float)(bx + 10), (float)(by + 8));
            g->DrawString("Ciudades: " + n, fStat, bW, (float)(bx + 10), (float)(by + 28));
            g->DrawString("Arcos totales: " + aristas->Count, fStat, bW, (float)(bx + 10), (float)(by + 44));
            g->DrawString("LATAM: " + cLatam + "  SKY: " + cSky, fStat, bW, (float)(bx + 10), (float)(by + 60));
            g->DrawString("Hub principal: " + hubNombre, fStat, bW, (float)(bx + 10), (float)(by + 76));
            g->DrawString("Grado salida hub: " + maxGrado, fStat, bW, (float)(bx + 10), (float)(by + 92));
        }
    };
}
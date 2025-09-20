// Make sure to create a C++/CLI Windows Forms project in Visual Studio

#pragma once

namespace NeonLoginForm {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Threading;

    public ref class Form2;

    public ref class Form1 : public System::Windows::Forms::Form
    {
    private:
        Timer^ particleTimer;
        Random^ rand;
        array<Point>^ particles;
        int particleCount = 100;

    public:
        Form1(void)
        {
            InitializeComponent();

            // Initialize particles
            rand = gcnew Random();
            particles = gcnew array<Point>(particleCount);
            for (int i = 0; i < particleCount; i++)
                particles[i] = Point(rand->Next(this->Width), rand->Next(this->Height));

            // Timer for particle animation
            particleTimer = gcnew Timer();
            particleTimer->Interval = 30;
            particleTimer->Tick += gcnew EventHandler(this, &Form1::UpdateParticles);
            particleTimer->Start();
        }

    protected:
        ~Form1()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        System::Windows::Forms::TextBox^ txtUser;
        System::Windows::Forms::TextBox^ txtPass;
        System::Windows::Forms::Button^ btnLogin;
        System::Windows::Forms::Label^ lblTitle;

    private:
        System::ComponentModel::Container ^components;

        void InitializeComponent(void)
        {
            this->txtUser = (gcnew System::Windows::Forms::TextBox());
            this->txtPass = (gcnew System::Windows::Forms::TextBox());
            this->btnLogin = (gcnew System::Windows::Forms::Button());
            this->lblTitle = (gcnew System::Windows::Forms::Label());
            this->SuspendLayout();
            // 
            // lblTitle
            // 
            this->lblTitle->AutoSize = true;
            this->lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 24, FontStyle::Bold));
            this->lblTitle->ForeColor = Color::Cyan;
            this->lblTitle->Location = Point(80, 20);
            this->lblTitle->Text = L"Neon Login Form";
            // 
            // txtUser
            // 
            this->txtUser->Location = Point(100, 100);
            this->txtUser->Size = System::Drawing::Size(200, 30);
            this->txtUser->ForeColor = Color::Magenta;
            this->txtUser->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            this->txtUser->PlaceholderText = L"Username";
            // 
            // txtPass
            // 
            this->txtPass->Location = Point(100, 150);
            this->txtPass->Size = System::Drawing::Size(200, 30);
            this->txtPass->ForeColor = Color::Magenta;
            this->txtPass->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            this->txtPass->PasswordChar = '*';
            this->txtPass->PlaceholderText = L"Password";
            // 
            // btnLogin
            // 
            this->btnLogin->Location = Point(150, 200);
            this->btnLogin->Size = System::Drawing::Size(100, 40);
            this->btnLogin->Text = L"Login";
            this->btnLogin->BackColor = Color::Black;
            this->btnLogin->ForeColor = Color::Cyan;
            this->btnLogin->Click += gcnew EventHandler(this, &Form1::btnLogin_Click);
            // 
            // Form1
            // 
            this->BackColor = Color::Black;
            this->ClientSize = System::Drawing::Size(400, 300);
            this->Controls->Add(this->lblTitle);
            this->Controls->Add(this->txtUser);
            this->Controls->Add(this->txtPass);
            this->Controls->Add(this->btnLogin);
            this->Text = L"Form1";
            this->Paint += gcnew PaintEventHandler(this, &Form1::Form1_Paint);
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        // Particle animation
        void UpdateParticles(Object^ sender, EventArgs^ e)
        {
            for (int i = 0; i < particleCount; i++)
            {
                particles[i].Y += 5;
                if (particles[i].Y > this->Height) particles[i].Y = 0;
            }
            this->Invalidate();
        }

        void Form1_Paint(Object^ sender, PaintEventArgs^ e)
        {
            Graphics^ g = e->Graphics;
            for (int i = 0; i < particleCount; i++)
            {
                g->FillEllipse(gcnew SolidBrush(Color::HotPink), particles[i].X, particles[i].Y, 5, 5);
            }
        }

        void btnLogin_Click(Object^ sender, EventArgs^ e)
        {
            if (txtUser->Text == "admin" && txtPass->Text == "1234")
            {
                Form2^ f2 = gcnew Form2();
                f2->Show();
                this->Hide();
            }
            else
            {
                MessageBox::Show("Invalid Username or Password!", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    };

    public ref class Form2 : public System::Windows::Forms::Form
    {
    public:
        Form2(void)
        {
            this->BackColor = Color::Black;
            this->ClientSize = System::Drawing::Size(400, 300);
            Label^ lbl = gcnew Label();
            lbl->Text = "Welcome to Form 2!";
            lbl->ForeColor = Color::Cyan;
            lbl->Font = gcnew Font("Segoe UI", 20, FontStyle::Bold);
            lbl->AutoSize = true;
            lbl->Location = Point(70, 120);
            this->Controls->Add(lbl);
        }
    };
}

#include <msclr/marshal_cppstd.h>
#include "../mp2-lab4-queue_ui/queue/Queue.h"
#include "../mp2-lab4-queue_ui/queue/Task.h"
#pragma once

namespace CppWinForm1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Globalization;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	//Состояние процессора
	ref struct ProcessorState {
		bool busy; //Занят ли процессор
		int remaining_time; //Сколько тактов осталось задаче
		int total_time; //Сколько тактов у задачи изначально
		int task_id; //Номер задачи
		ProcessorState() : busy(false), remaining_time(0), total_time(0), task_id(-1) {}
	};

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//

			queue_capacity = 100; //Максимальный размер очереди
			//Массив состояний процессоров - каждый свободный
			processors = gcnew array<ProcessorState^>(9);
			for (int i = 0; i < 9; ++i)
				processors[i] = gcnew ProcessorState();
			//Сопоставление логических процессоров кнопкам
			proc_buttons = gcnew array<Button^>(9);
			proc_buttons[0] = button4;
			proc_buttons[1] = button5;
			proc_buttons[2] = button6;
			proc_buttons[3] = button7;
			proc_buttons[4] = button8;
			proc_buttons[5] = button9;
			proc_buttons[6] = button10;
			proc_buttons[7] = button11;
			proc_buttons[8] = button12;
			//Можно рисовать другой фон для процессоров
			for (int i = 0; i < 9; ++i)
				proc_buttons[i]->UseVisualStyleBackColor = false;
			random = gcnew Random(); //генератор случайных чисел
			task_queue = new ::Queue<::Task>(queue_capacity); //нативный указатель на очередь
			running = false; //запущена работа
			paused = false; //работа на паузе
			current_tick = 0; //номер текущего такта
			total_received = 0; //сколько задач пришло
			total_completed = 0; //Сколько задач завершилось
			total_missed = 0; //Сколько пропущено из-за полной очереди
			total_exec_ticks = 0; //суммарные такты выполнения задач
			total_wait_ticks = 0; //Суммарные такты ожидания в очереди задач
			busy_ticks = 0; //суммарные такты занятости процессоров
			next_task_id = 1; //Следующий номер задачи
			p_arrival = 0.5; //по умолчанию шанс поступления
			tick_ms = 500; //по умолчанию длительность такта
			min_proc = 1; //по умолчанию минимально процессоров для задачи
			max_proc = 5; //по умолчанию максимаьлно процессоров для задачи
			min_cycles = 3; //по умолчанию минимально тактов для задачи
			max_cycles = 7; //по умолчанию максимально тактов для задачи
			//подписка на события - нажимаем на кнопочки и запускается какой-то процесс
			timer1->Tick += gcnew System::EventHandler(this, &MyForm::timer1_Tick);
			start_button->Click += gcnew System::EventHandler(this, &MyForm::start_button_Click);
			pause_button->Click += gcnew System::EventHandler(this, &MyForm::pause_button_Click);
			reset_button->Click += gcnew System::EventHandler(this, &MyForm::reset_button_Click);
			//Отрисовка начального состояния
			RefreshUI();
			UpdateButtons();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm()
		{
			//к контейнеру принадлежит таймер
			if (components) {
				delete components;
				components = nullptr;
			}
			//удаляем очередь
			if (task_queue != nullptr) {
				delete task_queue;
				task_queue = nullptr;
			}

		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::TextBox^ chance_task;

	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::TextBox^ clock_cycle_time;

	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::TextBox^ processors_per_task1;


	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::TextBox^ cycles_per_task1;

	private: System::Windows::Forms::Button^ start_button;
	private: System::Windows::Forms::Button^ pause_button;
	private: System::Windows::Forms::Button^ reset_button;




	private: System::Windows::Forms::Button^ button4;
	private: System::Windows::Forms::Button^ button5;
	private: System::Windows::Forms::Button^ button6;
	private: System::Windows::Forms::Button^ button7;
	private: System::Windows::Forms::Button^ button8;
	private: System::Windows::Forms::Button^ button9;
	private: System::Windows::Forms::Button^ button10;
	private: System::Windows::Forms::Button^ button11;
	private: System::Windows::Forms::Button^ button12;
	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::Label^ label10;
	private: System::Windows::Forms::Label^ label11;
	private: System::Windows::Forms::Label^ label12;
	private: System::Windows::Forms::Label^ label13;
	private: System::Windows::Forms::Label^ label14;
	private: System::Windows::Forms::Label^ label15;
	private: System::Windows::Forms::Label^ label16;
	private: System::Windows::Forms::Label^ label17;
	private: System::Windows::Forms::Label^ label18;
	private: System::Windows::Forms::Label^ label20;
	private: System::Windows::Forms::Label^ label21;
	private: System::Windows::Forms::Label^ number_processors;
	private: System::Windows::Forms::Label^ running_tasks;


	private: System::Windows::Forms::Label^ label23;
	private: System::Windows::Forms::Label^ label24;
	private: System::Windows::Forms::Label^ label25;
	private: System::Windows::Forms::Label^ label26;
	private: System::Windows::Forms::Label^ label27;
	private: System::Windows::Forms::Label^ label28;
	private: System::Windows::Forms::Label^ label29;
	private: System::Windows::Forms::Label^ label30;
	private: System::Windows::Forms::TextBox^ processors_per_task2;
	private: System::Windows::Forms::TextBox^ cycles_per_task2;

	private: System::Windows::Forms::Label^ label22;
	private: System::Windows::Forms::Label^ label31;
	private: System::Windows::Forms::Timer^ timer1;
	private: System::Windows::Forms::ListBox^ listBox1;
	private: System::Windows::Forms::ListBox^ listBox2;
	private: System::Windows::Forms::Label^ label19;
	private: System::Windows::Forms::ListBox^ listBox3;

	private: System::ComponentModel::IContainer^ components;



	protected:


	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		array<ProcessorState^>^ processors;
		::Queue<::Task>* task_queue;
		int queue_capacity;
		int current_tick;
		int total_received;
		int total_completed;
		int total_missed;
		int total_exec_ticks;
		int total_wait_ticks;
		long long busy_ticks;
		int next_task_id;
		bool running;
		bool paused;
		double p_arrival;
		int tick_ms;
		int min_proc;
		int max_proc;
		int min_cycles;
		int max_cycles;
		Random^ random;
		array<Button^>^ proc_buttons;


#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->chance_task = (gcnew System::Windows::Forms::TextBox());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->clock_cycle_time = (gcnew System::Windows::Forms::TextBox());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->processors_per_task1 = (gcnew System::Windows::Forms::TextBox());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->cycles_per_task1 = (gcnew System::Windows::Forms::TextBox());
			this->start_button = (gcnew System::Windows::Forms::Button());
			this->pause_button = (gcnew System::Windows::Forms::Button());
			this->reset_button = (gcnew System::Windows::Forms::Button());
			this->button4 = (gcnew System::Windows::Forms::Button());
			this->button5 = (gcnew System::Windows::Forms::Button());
			this->button6 = (gcnew System::Windows::Forms::Button());
			this->button7 = (gcnew System::Windows::Forms::Button());
			this->button8 = (gcnew System::Windows::Forms::Button());
			this->button9 = (gcnew System::Windows::Forms::Button());
			this->button10 = (gcnew System::Windows::Forms::Button());
			this->button11 = (gcnew System::Windows::Forms::Button());
			this->button12 = (gcnew System::Windows::Forms::Button());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->label10 = (gcnew System::Windows::Forms::Label());
			this->label11 = (gcnew System::Windows::Forms::Label());
			this->label12 = (gcnew System::Windows::Forms::Label());
			this->label13 = (gcnew System::Windows::Forms::Label());
			this->label14 = (gcnew System::Windows::Forms::Label());
			this->label15 = (gcnew System::Windows::Forms::Label());
			this->label16 = (gcnew System::Windows::Forms::Label());
			this->label17 = (gcnew System::Windows::Forms::Label());
			this->label18 = (gcnew System::Windows::Forms::Label());
			this->label20 = (gcnew System::Windows::Forms::Label());
			this->label21 = (gcnew System::Windows::Forms::Label());
			this->number_processors = (gcnew System::Windows::Forms::Label());
			this->running_tasks = (gcnew System::Windows::Forms::Label());
			this->label23 = (gcnew System::Windows::Forms::Label());
			this->label24 = (gcnew System::Windows::Forms::Label());
			this->label25 = (gcnew System::Windows::Forms::Label());
			this->label26 = (gcnew System::Windows::Forms::Label());
			this->label27 = (gcnew System::Windows::Forms::Label());
			this->label28 = (gcnew System::Windows::Forms::Label());
			this->label29 = (gcnew System::Windows::Forms::Label());
			this->label30 = (gcnew System::Windows::Forms::Label());
			this->processors_per_task2 = (gcnew System::Windows::Forms::TextBox());
			this->cycles_per_task2 = (gcnew System::Windows::Forms::TextBox());
			this->label22 = (gcnew System::Windows::Forms::Label());
			this->label31 = (gcnew System::Windows::Forms::Label());
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->listBox1 = (gcnew System::Windows::Forms::ListBox());
			this->listBox2 = (gcnew System::Windows::Forms::ListBox());
			this->label19 = (gcnew System::Windows::Forms::Label());
			this->listBox3 = (gcnew System::Windows::Forms::ListBox());
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14));
			this->label1->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label1->Location = System::Drawing::Point(12, 6);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(100, 29);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Settings";
			this->label1->Click += gcnew System::EventHandler(this, &MyForm::label1_Click_2);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14));
			this->label2->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label2->Location = System::Drawing::Point(490, 6);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(208, 29);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Processors States";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label3->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label3->Location = System::Drawing::Point(12, 40);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(158, 18);
			this->label3->TabIndex = 2;
			this->label3->Text = L"Number of processors";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->BackColor = System::Drawing::SystemColors::HighlightText;
			this->label4->Location = System::Drawing::Point(205, 42);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(14, 16);
			this->label4->TabIndex = 3;
			this->label4->Text = L"9";
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label5->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label5->Location = System::Drawing::Point(12, 70);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(178, 18);
			this->label5->TabIndex = 4;
			this->label5->Text = L"Chance of receiving tasks";
			// 
			// chance_task
			// 
			this->chance_task->Location = System::Drawing::Point(205, 69);
			this->chance_task->Name = L"chance_task";
			this->chance_task->Size = System::Drawing::Size(70, 22);
			this->chance_task->TabIndex = 5;
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label6->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label6->Location = System::Drawing::Point(12, 100);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(117, 18);
			this->label6->TabIndex = 6;
			this->label6->Text = L"Clock cycle time";
			// 
			// clock_cycle_time
			// 
			this->clock_cycle_time->Cursor = System::Windows::Forms::Cursors::IBeam;
			this->clock_cycle_time->Location = System::Drawing::Point(205, 99);
			this->clock_cycle_time->Name = L"clock_cycle_time";
			this->clock_cycle_time->Size = System::Drawing::Size(70, 22);
			this->clock_cycle_time->TabIndex = 7;
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label7->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label7->Location = System::Drawing::Point(12, 130);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(143, 18);
			this->label7->TabIndex = 8;
			this->label7->Text = L"Processors per task";
			// 
			// processors_per_task1
			// 
			this->processors_per_task1->Location = System::Drawing::Point(205, 129);
			this->processors_per_task1->Name = L"processors_per_task1";
			this->processors_per_task1->Size = System::Drawing::Size(30, 22);
			this->processors_per_task1->TabIndex = 9;
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label8->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label8->Location = System::Drawing::Point(12, 160);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(150, 18);
			this->label8->TabIndex = 10;
			this->label8->Text = L"Clock cycles per task";
			// 
			// cycles_per_task1
			// 
			this->cycles_per_task1->Location = System::Drawing::Point(205, 159);
			this->cycles_per_task1->Name = L"cycles_per_task1";
			this->cycles_per_task1->Size = System::Drawing::Size(30, 22);
			this->cycles_per_task1->TabIndex = 11;
			// 
			// start_button
			// 
			this->start_button->BackColor = System::Drawing::Color::LawnGreen;
			this->start_button->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->start_button->Location = System::Drawing::Point(15, 194);
			this->start_button->Name = L"start_button";
			this->start_button->Size = System::Drawing::Size(114, 44);
			this->start_button->TabIndex = 12;
			this->start_button->Text = L"Start";
			this->start_button->UseVisualStyleBackColor = false;
			// 
			// pause_button
			// 
			this->pause_button->BackColor = System::Drawing::Color::Orange;
			this->pause_button->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->pause_button->Location = System::Drawing::Point(161, 194);
			this->pause_button->Name = L"pause_button";
			this->pause_button->Size = System::Drawing::Size(114, 44);
			this->pause_button->TabIndex = 13;
			this->pause_button->Text = L"Pause";
			this->pause_button->UseVisualStyleBackColor = false;
			// 
			// reset_button
			// 
			this->reset_button->BackColor = System::Drawing::Color::Red;
			this->reset_button->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->reset_button->Location = System::Drawing::Point(88, 245);
			this->reset_button->Name = L"reset_button";
			this->reset_button->Size = System::Drawing::Size(114, 44);
			this->reset_button->TabIndex = 14;
			this->reset_button->Text = L"Reset";
			this->reset_button->UseVisualStyleBackColor = false;
			this->reset_button->Click += gcnew System::EventHandler(this, &MyForm::button3_Click);
			// 
			// button4
			// 
			this->button4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30));
			this->button4->Location = System::Drawing::Point(397, 42);
			this->button4->Name = L"button4";
			this->button4->Size = System::Drawing::Size(130, 130);
			this->button4->TabIndex = 15;
			this->button4->Text = L"0";
			this->button4->UseVisualStyleBackColor = true;
			// 
			// button5
			// 
			this->button5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30));
			this->button5->Location = System::Drawing::Point(533, 42);
			this->button5->Name = L"button5";
			this->button5->Size = System::Drawing::Size(130, 130);
			this->button5->TabIndex = 16;
			this->button5->Text = L"0";
			this->button5->UseVisualStyleBackColor = true;
			// 
			// button6
			// 
			this->button6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30));
			this->button6->Location = System::Drawing::Point(669, 42);
			this->button6->Name = L"button6";
			this->button6->Size = System::Drawing::Size(130, 130);
			this->button6->TabIndex = 17;
			this->button6->Text = L"0";
			this->button6->UseVisualStyleBackColor = true;
			// 
			// button7
			// 
			this->button7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30));
			this->button7->Location = System::Drawing::Point(397, 178);
			this->button7->Name = L"button7";
			this->button7->Size = System::Drawing::Size(130, 130);
			this->button7->TabIndex = 18;
			this->button7->Text = L"0";
			this->button7->UseVisualStyleBackColor = true;
			// 
			// button8
			// 
			this->button8->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30));
			this->button8->Location = System::Drawing::Point(533, 178);
			this->button8->Name = L"button8";
			this->button8->Size = System::Drawing::Size(130, 130);
			this->button8->TabIndex = 19;
			this->button8->Text = L"0";
			this->button8->UseVisualStyleBackColor = true;
			// 
			// button9
			// 
			this->button9->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30));
			this->button9->Location = System::Drawing::Point(669, 178);
			this->button9->Name = L"button9";
			this->button9->Size = System::Drawing::Size(130, 130);
			this->button9->TabIndex = 20;
			this->button9->Text = L"0";
			this->button9->UseVisualStyleBackColor = true;
			// 
			// button10
			// 
			this->button10->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30));
			this->button10->Location = System::Drawing::Point(397, 314);
			this->button10->Name = L"button10";
			this->button10->Size = System::Drawing::Size(130, 130);
			this->button10->TabIndex = 21;
			this->button10->Text = L"0";
			this->button10->UseVisualStyleBackColor = true;
			// 
			// button11
			// 
			this->button11->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30));
			this->button11->Location = System::Drawing::Point(533, 314);
			this->button11->Name = L"button11";
			this->button11->Size = System::Drawing::Size(130, 130);
			this->button11->TabIndex = 22;
			this->button11->Text = L"0";
			this->button11->UseVisualStyleBackColor = true;
			// 
			// button12
			// 
			this->button12->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30));
			this->button12->Location = System::Drawing::Point(669, 314);
			this->button12->Name = L"button12";
			this->button12->Size = System::Drawing::Size(130, 130);
			this->button12->TabIndex = 23;
			this->button12->Text = L"0";
			this->button12->UseVisualStyleBackColor = true;
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14));
			this->label9->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label9->Location = System::Drawing::Point(12, 296);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(160, 29);
			this->label9->TabIndex = 24;
			this->label9->Text = L"Current status";
			this->label9->Click += gcnew System::EventHandler(this, &MyForm::label9_Click);
			// 
			// label10
			// 
			this->label10->AutoSize = true;
			this->label10->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label10->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label10->Location = System::Drawing::Point(12, 330);
			this->label10->Name = L"label10";
			this->label10->Size = System::Drawing::Size(158, 18);
			this->label10->TabIndex = 25;
			this->label10->Text = L"Number of processors";
			// 
			// label11
			// 
			this->label11->AutoSize = true;
			this->label11->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label11->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label11->Location = System::Drawing::Point(12, 360);
			this->label11->Name = L"label11";
			this->label11->Size = System::Drawing::Size(102, 18);
			this->label11->TabIndex = 26;
			this->label11->Text = L"Running tasks";
			// 
			// label12
			// 
			this->label12->AutoSize = true;
			this->label12->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label12->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label12->Location = System::Drawing::Point(12, 390);
			this->label12->Name = L"label12";
			this->label12->Size = System::Drawing::Size(132, 18);
			this->label12->TabIndex = 27;
			this->label12->Text = L"Tasks in the queue";
			// 
			// label13
			// 
			this->label13->AutoSize = true;
			this->label13->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14));
			this->label13->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label13->Location = System::Drawing::Point(12, 416);
			this->label13->Name = L"label13";
			this->label13->Size = System::Drawing::Size(108, 29);
			this->label13->TabIndex = 28;
			this->label13->Text = L"Statistics";
			// 
			// label14
			// 
			this->label14->AutoSize = true;
			this->label14->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label14->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label14->Location = System::Drawing::Point(14, 450);
			this->label14->Name = L"label14";
			this->label14->Size = System::Drawing::Size(152, 18);
			this->label14->TabIndex = 29;
			this->label14->Text = L"Time elapsed (cycles)";
			// 
			// label15
			// 
			this->label15->AutoSize = true;
			this->label15->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label15->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label15->Location = System::Drawing::Point(12, 480);
			this->label15->Name = L"label15";
			this->label15->Size = System::Drawing::Size(140, 18);
			this->label15->TabIndex = 30;
			this->label15->Text = L"Total tasks received";
			// 
			// label16
			// 
			this->label16->AutoSize = true;
			this->label16->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label16->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label16->Location = System::Drawing::Point(12, 630);
			this->label16->Name = L"label16";
			this->label16->Size = System::Drawing::Size(93, 18);
			this->label16->TabIndex = 31;
			this->label16->Text = L"Average load";
			// 
			// label17
			// 
			this->label17->AutoSize = true;
			this->label17->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label17->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label17->Location = System::Drawing::Point(12, 600);
			this->label17->Name = L"label17";
			this->label17->Size = System::Drawing::Size(84, 18);
			this->label17->TabIndex = 32;
			this->label17->Text = L"Wait cycles";
			this->label17->Click += gcnew System::EventHandler(this, &MyForm::label17_Click);
			// 
			// label18
			// 
			this->label18->AutoSize = true;
			this->label18->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label18->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label18->Location = System::Drawing::Point(12, 570);
			this->label18->Name = L"label18";
			this->label18->Size = System::Drawing::Size(119, 18);
			this->label18->TabIndex = 33;
			this->label18->Text = L"Execution cycles";
			this->label18->Click += gcnew System::EventHandler(this, &MyForm::label18_Click);
			// 
			// label20
			// 
			this->label20->AutoSize = true;
			this->label20->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label20->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label20->Location = System::Drawing::Point(12, 540);
			this->label20->Name = L"label20";
			this->label20->Size = System::Drawing::Size(101, 18);
			this->label20->TabIndex = 35;
			this->label20->Text = L"Tasks missed";
			// 
			// label21
			// 
			this->label21->AutoSize = true;
			this->label21->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			this->label21->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label21->Location = System::Drawing::Point(12, 510);
			this->label21->Name = L"label21";
			this->label21->Size = System::Drawing::Size(122, 18);
			this->label21->TabIndex = 36;
			this->label21->Text = L"Tasks completed";
			// 
			// number_processors
			// 
			this->number_processors->AutoSize = true;
			this->number_processors->BackColor = System::Drawing::SystemColors::HighlightText;
			this->number_processors->Location = System::Drawing::Point(185, 332);
			this->number_processors->Name = L"number_processors";
			this->number_processors->Size = System::Drawing::Size(25, 16);
			this->number_processors->TabIndex = 37;
			this->number_processors->Text = L"0/0";
			// 
			// running_tasks
			// 
			this->running_tasks->AutoSize = true;
			this->running_tasks->BackColor = System::Drawing::SystemColors::HighlightText;
			this->running_tasks->Location = System::Drawing::Point(185, 362);
			this->running_tasks->Name = L"running_tasks";
			this->running_tasks->Size = System::Drawing::Size(14, 16);
			this->running_tasks->TabIndex = 38;
			this->running_tasks->Text = L"0";
			this->running_tasks->Click += gcnew System::EventHandler(this, &MyForm::label22_Click);
			// 
			// label23
			// 
			this->label23->AutoSize = true;
			this->label23->BackColor = System::Drawing::SystemColors::HighlightText;
			this->label23->Location = System::Drawing::Point(185, 392);
			this->label23->Name = L"label23";
			this->label23->Size = System::Drawing::Size(14, 16);
			this->label23->TabIndex = 39;
			this->label23->Text = L"0";
			this->label23->Click += gcnew System::EventHandler(this, &MyForm::label23_Click);
			// 
			// label24
			// 
			this->label24->AutoSize = true;
			this->label24->BackColor = System::Drawing::SystemColors::HighlightText;
			this->label24->Location = System::Drawing::Point(185, 452);
			this->label24->Name = L"label24";
			this->label24->Size = System::Drawing::Size(14, 16);
			this->label24->TabIndex = 40;
			this->label24->Text = L"0";
			// 
			// label25
			// 
			this->label25->AutoSize = true;
			this->label25->BackColor = System::Drawing::SystemColors::HighlightText;
			this->label25->Location = System::Drawing::Point(185, 482);
			this->label25->Name = L"label25";
			this->label25->Size = System::Drawing::Size(14, 16);
			this->label25->TabIndex = 41;
			this->label25->Text = L"0";
			// 
			// label26
			// 
			this->label26->AutoSize = true;
			this->label26->BackColor = System::Drawing::SystemColors::HighlightText;
			this->label26->Location = System::Drawing::Point(185, 512);
			this->label26->Name = L"label26";
			this->label26->Size = System::Drawing::Size(14, 16);
			this->label26->TabIndex = 42;
			this->label26->Text = L"0";
			// 
			// label27
			// 
			this->label27->AutoSize = true;
			this->label27->BackColor = System::Drawing::SystemColors::HighlightText;
			this->label27->Location = System::Drawing::Point(185, 542);
			this->label27->Name = L"label27";
			this->label27->Size = System::Drawing::Size(14, 16);
			this->label27->TabIndex = 43;
			this->label27->Text = L"0";
			// 
			// label28
			// 
			this->label28->AutoSize = true;
			this->label28->BackColor = System::Drawing::SystemColors::HighlightText;
			this->label28->Location = System::Drawing::Point(185, 572);
			this->label28->Name = L"label28";
			this->label28->Size = System::Drawing::Size(14, 16);
			this->label28->TabIndex = 44;
			this->label28->Text = L"0";
			// 
			// label29
			// 
			this->label29->AutoSize = true;
			this->label29->BackColor = System::Drawing::SystemColors::HighlightText;
			this->label29->Location = System::Drawing::Point(185, 602);
			this->label29->Name = L"label29";
			this->label29->Size = System::Drawing::Size(14, 16);
			this->label29->TabIndex = 45;
			this->label29->Text = L"0";
			// 
			// label30
			// 
			this->label30->AutoSize = true;
			this->label30->BackColor = System::Drawing::SystemColors::HighlightText;
			this->label30->Location = System::Drawing::Point(185, 632);
			this->label30->Name = L"label30";
			this->label30->Size = System::Drawing::Size(25, 16);
			this->label30->TabIndex = 46;
			this->label30->Text = L"0/0";
			// 
			// processors_per_task2
			// 
			this->processors_per_task2->Location = System::Drawing::Point(245, 130);
			this->processors_per_task2->Name = L"processors_per_task2";
			this->processors_per_task2->Size = System::Drawing::Size(30, 22);
			this->processors_per_task2->TabIndex = 47;
			// 
			// cycles_per_task2
			// 
			this->cycles_per_task2->Location = System::Drawing::Point(245, 160);
			this->cycles_per_task2->Name = L"cycles_per_task2";
			this->cycles_per_task2->Size = System::Drawing::Size(30, 22);
			this->cycles_per_task2->TabIndex = 48;
			// 
			// label22
			// 
			this->label22->AutoSize = true;
			this->label22->BackColor = System::Drawing::Color::Turquoise;
			this->label22->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			this->label22->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->label22->Location = System::Drawing::Point(1095, 6);
			this->label22->Name = L"label22";
			this->label22->Size = System::Drawing::Size(72, 25);
			this->label22->TabIndex = 50;
			this->label22->Text = L"Queue";
			// 
			// label31
			// 
			this->label31->AutoSize = true;
			this->label31->BackColor = System::Drawing::Color::Firebrick;
			this->label31->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			this->label31->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label31->Location = System::Drawing::Point(560, 452);
			this->label31->Name = L"label31";
			this->label31->Size = System::Drawing::Size(72, 25);
			this->label31->TabIndex = 51;
			this->label31->Text = L"Events";
			// 
			// listBox1
			// 
			this->listBox1->BackColor = System::Drawing::SystemColors::ActiveBorder;
			this->listBox1->FormattingEnabled = true;
			this->listBox1->ItemHeight = 16;
			this->listBox1->Location = System::Drawing::Point(891, 32);
			this->listBox1->Name = L"listBox1";
			this->listBox1->Size = System::Drawing::Size(155, 644);
			this->listBox1->TabIndex = 52;
			// 
			// listBox2
			// 
			this->listBox2->BackColor = System::Drawing::SystemColors::ActiveBorder;
			this->listBox2->FormattingEnabled = true;
			this->listBox2->ItemHeight = 16;
			this->listBox2->Location = System::Drawing::Point(1052, 32);
			this->listBox2->Name = L"listBox2";
			this->listBox2->Size = System::Drawing::Size(155, 644);
			this->listBox2->TabIndex = 53;
			// 
			// label19
			// 
			this->label19->AutoSize = true;
			this->label19->BackColor = System::Drawing::Color::GreenYellow;
			this->label19->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			this->label19->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->label19->Location = System::Drawing::Point(916, 6);
			this->label19->Name = L"label19";
			this->label19->Size = System::Drawing::Size(109, 25);
			this->label19->TabIndex = 49;
			this->label19->Text = L"In progress";
			this->label19->Click += gcnew System::EventHandler(this, &MyForm::label19_Click);
			// 
			// listBox3
			// 
			this->listBox3->BackColor = System::Drawing::SystemColors::ActiveBorder;
			this->listBox3->FormattingEnabled = true;
			this->listBox3->ItemHeight = 16;
			this->listBox3->Location = System::Drawing::Point(397, 480);
			this->listBox3->Name = L"listBox3";
			this->listBox3->Size = System::Drawing::Size(402, 196);
			this->listBox3->TabIndex = 54;
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::WindowFrame;
			this->ClientSize = System::Drawing::Size(1211, 678);
			this->Controls->Add(this->listBox3);
			this->Controls->Add(this->listBox2);
			this->Controls->Add(this->listBox1);
			this->Controls->Add(this->label31);
			this->Controls->Add(this->label22);
			this->Controls->Add(this->label19);
			this->Controls->Add(this->cycles_per_task2);
			this->Controls->Add(this->processors_per_task2);
			this->Controls->Add(this->label30);
			this->Controls->Add(this->label29);
			this->Controls->Add(this->label28);
			this->Controls->Add(this->label27);
			this->Controls->Add(this->label26);
			this->Controls->Add(this->label25);
			this->Controls->Add(this->label24);
			this->Controls->Add(this->label23);
			this->Controls->Add(this->running_tasks);
			this->Controls->Add(this->number_processors);
			this->Controls->Add(this->label21);
			this->Controls->Add(this->label20);
			this->Controls->Add(this->label18);
			this->Controls->Add(this->label17);
			this->Controls->Add(this->label16);
			this->Controls->Add(this->label15);
			this->Controls->Add(this->label14);
			this->Controls->Add(this->label13);
			this->Controls->Add(this->label12);
			this->Controls->Add(this->label11);
			this->Controls->Add(this->label10);
			this->Controls->Add(this->label9);
			this->Controls->Add(this->button12);
			this->Controls->Add(this->button11);
			this->Controls->Add(this->button10);
			this->Controls->Add(this->button9);
			this->Controls->Add(this->button8);
			this->Controls->Add(this->button7);
			this->Controls->Add(this->button6);
			this->Controls->Add(this->button5);
			this->Controls->Add(this->button4);
			this->Controls->Add(this->reset_button);
			this->Controls->Add(this->pause_button);
			this->Controls->Add(this->start_button);
			this->Controls->Add(this->cycles_per_task1);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->processors_per_task1);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->clock_cycle_time);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->chance_task);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label1_Click_1(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label2_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label3_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label1_Click_2(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label9_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label18_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label17_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label22_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label23_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void label19_Click(System::Object^ sender, System::EventArgs^ e) {}

	//проверка диапазонов и равенства двух значений
	//int% low, high - в них записывается результат
	private: bool ReadRange(TextBox^ a, TextBox^ b, int low, int high, int% lo, int% hi){
		int x, y;
		//Проверка на целочисленность
		if (!Int32::TryParse(a->Text->Trim(), x)) return false;
		if (!Int32::TryParse(b->Text->Trim(), y)) return false;
		if (x > y) { int t = x; x = y; y = t; }
		if (x < low || y > high) return false;
		lo = x; hi = y;
		return true;
	}
	//Чтение настроек перед стартом
	private: bool ReadConfig(){
		//Шанс попадания - убирает пробелы, заменяет точки
		double p;
		String^ s = chance_task->Text->Trim()->Replace(',', '.');
		if (!Double::TryParse(s, NumberStyles::Float, CultureInfo::InvariantCulture, p)
			|| p < 0.0 || p > 1.0){
			MessageBox::Show(L"Chance must be from 0 to 1.");
			return false;
		}
		//длительность такта
		int interval;
		if (!Int32::TryParse(clock_cycle_time->Text->Trim(), interval) || interval < 1){
			MessageBox::Show(L"Clock cycle time must be a positive integer (ms).");
			return false;
		}
		//диапазон процессоров на задачу
		int pmin, pmax;
		if (!ReadRange(processors_per_task1, processors_per_task2, 1, 9, pmin, pmax)){
			MessageBox::Show(L"Processors per task: 1..9 and min <= max.");
			return false;
		}
		//диапазон тактов на задачу
		int cmin, cmax;
		if (!ReadRange(cycles_per_task1, cycles_per_task2, 1, 10000, cmin, cmax)){
			MessageBox::Show(L"Cycles per task: positive and min <= max.");
			return false;
		}
		//Присваивание всех данных после проверки
		p_arrival = p;
		tick_ms = interval;
		min_proc = pmin; max_proc = pmax;
		min_cycles = cmin; max_cycles = cmax;
		return true;
	}
//Сброс работы
private: void ResetState(){
	//Удаление старой очереди и создание новой пустой
	if (task_queue != nullptr)
		delete task_queue;
	task_queue = new ::Queue<::Task>(queue_capacity);
	//все процессоры снова свободны
	for (int i = 0; i < 9; ++i)
		processors[i] = gcnew ProcessorState();
	//обнуление счетчиков
	current_tick = 0;
	total_received = 0;
	total_completed = 0;
	total_missed = 0;
	total_exec_ticks = 0;
	total_wait_ticks = 0;
	busy_ticks = 0;
	next_task_id = 1;
}
	   //Подсчет свободных процессоров
private: int FreeProcessors(){
	int n = 0;
	for (int i = 0; i < 9; ++i)
		if (!processors[i]->busy) ++n;
	return n;
}
	   //подсчет занятых процессоров
private: int BusyProcessors(){
	int n = 0;
	for (int i = 0; i < 9; ++i)
		if (processors[i]->busy) ++n;
	return n;
}
	   //подсчет, сколько разных задач выполняется
private: int RunningTaskCount(){
	int count = 0;
	//идем по процессорам
	for (int i = 0; i < 9; ++i){
		//если процессор не занят - скип
		if (!processors[i]->busy) continue;
		bool seen = false;
		//Если процессор занят, смотрим, встречался ли уже его номер задачи раньше
		//Если нет, то новая задача - инкремент
		for (int j = 0; j < i; ++j)
			if (processors[j]->busy && processors[j]->task_id == processors[i]->task_id){
				seen = true; break;
			}
		if (!seen) ++count;
	}
	return count;
}
	   //преобразование числа в строку для вывода в графику
private: static String^ ToText(long long value){
	return String::Format(L"{0}", value);
}
	   //добавление строки в список событий
private: void LogEvent(String^ text){
	listBox3->Items->Add(text);
	if (listBox3->Items->Count > 400)
		listBox3->Items->RemoveAt(0);
	//прокручивает список к последней строке
	listBox3->TopIndex = listBox3->Items->Count - 1;
}
	   //старт недоступен пока идет работа
	   //пауза доступна только во время работы
	   //если стоим на паузе - кнопка называется resume
private: void UpdateButtons(){
	start_button->Enabled = !(running && !paused);
	pause_button->Enabled = running;
	pause_button->Text = paused ? L"Resume" : L"Pause";
}
	   //распределение задач по процессорам
private: void DispatchQueue(){
	//пока очередь не пустая берем новую задачу
	while (!task_queue->isEmpty()){
		Task t = task_queue->front();
		//если свободных меньше, чем нужно - выходим
		if (FreeProcessors() < t.u)
			break;
		task_queue->pop(); //убираем задачу из очереди
		//выделяем задаче номер и процессоры
		int id = next_task_id++;
		int assigned = 0;
		//идем поп роцессорам и занимаем свободные
		for (int i = 0; i < 9 && assigned < t.u; ++i){
			if (!processors[i]->busy){
				processors[i]->busy = true;
				processors[i]->remaining_time = t.time;
				processors[i]->total_time = t.time;
				processors[i]->task_id = id;
				++assigned;
			}
		}
		//пишем событие о старте
		array<Object^>^ args = gcnew array<Object^>(4);
		args[0] = current_tick + 1;
		args[1] = id;
		args[2] = t.u;
		args[3] = t.time;
		LogEvent(String::Format(
			L"[{0}] Task #{1} started: {2} CPU, {3} cycles", args));
	}
}
	   //один такт симуляции
private: void Tick(){
	//считаем сколько задач выполняется в этом такте и добавляем к статистике
	total_exec_ticks += RunningTaskCount();
	//уменьшение оставшегося времени на 1, если процессор занят
	for (int i = 0; i < 9; ++i)
		if (processors[i]->busy)
			--processors[i]->remaining_time;
	//поиск занятого процессора у которого время - 0
	for (int i = 0; i < 9; ++i){
		if (!processors[i]->busy || processors[i]->remaining_time > 0)
			continue;
		int id = processors[i]->task_id;
		//освобождаем все процессоры это задачи
		for (int j = 0; j < 9; ++j){
			if (processors[j]->busy && processors[j]->task_id == id){
				processors[j]->busy = false;
				processors[j]->remaining_time = 0;
				processors[j]->total_time = 0;
				processors[j]->task_id = -1;
			}
		}
		//увеличение счетчика завершенных и запись события
		++total_completed;
		LogEvent(String::Format(L"[{0}] Task #{1} completed", current_tick + 1, id));
	}
	//запуск задач из очереди
	//пытаемся запустить все ожидающие задачи
	DispatchQueue();
	//выбираем рандом число и если меньше чем укаазано то берем задачку
	if (random->NextDouble() < p_arrival){
		Task t;
		//рандом выбираются такты и процессоры из диапазона
		t.u = random->Next(min_proc, max_proc + 1);
		t.time = random->Next(min_cycles, max_cycles + 1);
		++total_received;
		//очередь полна - пропускаем, увеличивается пропуск; иначе вставляем в очередь
		if (task_queue->isFull()){
			++total_missed;
			LogEvent(String::Format(
				L"[{0}] Task missed (queue full): {1} CPU, {2} cycles",
				current_tick + 1, t.u, t.time));
		}
		else{
			task_queue->push(t);
			LogEvent(String::Format(
				L"[{0}] Task arrived: {1} CPU, {2} cycles",
				current_tick + 1, t.u, t.time));
		}
	}
	//новая задача могла сразу получить свободные процессоры,
	//поэтому вызываем еще раз
	DispatchQueue();
	//завершение тактов - наращивание статистики
	++current_tick;
	busy_ticks += BusyProcessors();
	total_wait_ticks += task_queue->getSize();
}
	   //отрисовка состояния
private: void RefreshUI(){
	//вся палитра
	array<Color>^ palette = gcnew array<Color>(9);
	palette[0] = Color::LightBlue;
	palette[1] = Color::LightGreen;
	palette[2] = Color::Khaki;
	palette[3] = Color::Plum;
	palette[4] = Color::Salmon;
	palette[5] = Color::LightCyan;
	palette[6] = Color::MistyRose;
	palette[7] = Color::PaleGreen;
	palette[8] = Color::Wheat;
	//если не занят - стандартный цвет и 0; иначе оставшиеся такты и новый цвет 
	for (int i = 0; i < 9; ++i){
		if (!processors[i]->busy){
			proc_buttons[i]->Text = L"0";
			proc_buttons[i]->BackColor = SystemColors::Control;
		}
		else{
			proc_buttons[i]->Text = ToText(processors[i]->remaining_time);
			proc_buttons[i]->BackColor =
				palette[(processors[i]->task_id - 1) % 9];
		}
	}
	//отключение перерисовки во время обновления - список не мигает
	listBox1->BeginUpdate();
	listBox1->Items->Clear();
	//для каждой задачи выводим строку один раз, если номер повторился - пропуск
	for (int i = 0; i < 9; ++i){
		if (!processors[i]->busy) continue;
		int id = processors[i]->task_id;
		bool seen = false;
		for (int j = 0; j < i; ++j)
			if (processors[j]->busy && processors[j]->task_id == id){
				seen = true; break;
			}
		if (seen) continue;
		//считаем сколько процессоров занимает задача - берем оставшееся / общее время
		int cpus = 0, rem = 0, total = 0;
		for (int j = 0; j < 9; ++j){
			if (processors[j]->busy && processors[j]->task_id == id){
				++cpus;
				rem = processors[j]->remaining_time;
				total = processors[j]->total_time;
			}
		}
		//строим лог
		array<Object^>^ args = gcnew array<Object^>(4);
		args[0] = id;
		args[1] = cpus;
		args[2] = rem;
		args[3] = total;
		listBox1->Items->Add(String::Format(
			L"Task #{0}: {1} CPU, {2}/{3} cycles", args));
	}
	//конец обновления
	listBox1->EndUpdate();
	listBox2->BeginUpdate();
	listBox2->Items->Clear();
	//проходим по очереди и выводим параметры каждой задачи
	for (int i = 0; i < task_queue->getSize(); ++i){
		Task t = task_queue->at(i);
		listBox2->Items->Add(String::Format(
			L"{0} CPU, {1} cycles", t.u, t.time));
	}
	listBox2->EndUpdate();
	//статистика
	number_processors->Text = String::Format(
		L"{0}/{1}", BusyProcessors(), 9);
	running_tasks->Text = ToText(RunningTaskCount());
	label23->Text = ToText(task_queue->getSize());
	label24->Text = ToText(current_tick);
	label25->Text = ToText(total_received);
	label26->Text = ToText(total_completed);
	label27->Text = ToText(total_missed);
	label28->Text = ToText(total_exec_ticks);
	label29->Text = ToText(total_wait_ticks);
	//подсчет средней нагрузки
	double load = 0.0;
	if (current_tick > 0)
		load = (double)busy_ticks / ((double)current_tick * 9.0);
	label30->Text = String::Format(
		CultureInfo::InvariantCulture, L"{0:F1}%", load * 100.0);
}
	   //таймер
private: System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e){
	if (!running || paused) return;
	Tick();
	RefreshUI();
}
	   //кнопка старта
private: System::Void start_button_Click(System::Object^ sender, System::EventArgs^ e){
	if (running && !paused) return; //если идет то ничего не делать
	//если пауза - снять и продолжить
	if (running && paused){
		paused = false;
		timer1->Start();
		LogEvent(L"Simulation resumed");
		UpdateButtons();
		return;
	}
	//иначе новый запуск
	if (!ReadConfig()) return; //чтение настроек
	ResetState();//сбросить состояние 
	running = true;
	paused = false;
	listBox3->Items->Clear(); //почистить события
	LogEvent(L"Simulation started"); 
	timer1->Interval = tick_ms; //интервал таймера
	timer1->Start(); //запуск таймера
	UpdateButtons(); //обновить кнопки
	RefreshUI(); //обновить интерфейс
}
	   //пауза
private: System::Void pause_button_Click(System::Object^ sender, System::EventArgs^ e){
	if (!running) return;
	if (paused){
		paused = false;
		timer1->Start();
		LogEvent(L"Simulation resumed");
	}
	else{
		paused = true;
		timer1->Stop();
		LogEvent(L"Simulation paused");
	}
	UpdateButtons();
}
	   //сброс - остановка времени, сброс сотояний, чистка событий
private: System::Void reset_button_Click(System::Object^ sender, System::EventArgs^ e){
	timer1->Stop();
	running = false;
	paused = false;
	ResetState();
	listBox3->Items->Clear();
	LogEvent(L"Simulation reset");
	UpdateButtons();
	RefreshUI();
}
};
}

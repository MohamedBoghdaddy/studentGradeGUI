#pragma once

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Collections::Generic;
using namespace System::IO;

namespace StudentGradeGUI {

	public ref class Student
	{
	public:
		String^ name;
		int id;
		array<float>^ marks;
		float average;
		String^ status;

		Student()
		{
			marks = gcnew array<float>(6);
		}
	};

	public ref class MyForm : public Form
	{
	private:
		List<Student^>^ students;

		TextBox^ txtName;
		TextBox^ txtID;
		array<TextBox^>^ txtMarks;
		TextBox^ txtSearchID;

		Button^ btnAdd;
		Button^ btnShow;
		Button^ btnSearch;
		Button^ btnLoad;

		ListBox^ listBox;

	public:
		MyForm()
		{
			students = gcnew List<Student^>();
			InitializeComponent();
		}

	private:
		void InitializeComponent()
		{
			this->Text = L"Student Grade Management System";
			this->Size = System::Drawing::Size(900, 600);
			this->BackColor = Color::FromArgb(30, 30, 30);

			// ===== TITLE =====
			Label^ title = gcnew Label();
			title->Text = L"Student Grade Management System";
			title->Font = gcnew Drawing::Font(L"Segoe UI", 18, FontStyle::Bold);
			title->ForeColor = Color::White;
			title->Location = Point(220, 10);
			title->AutoSize = true;
			Controls->Add(title);

			int x = 50;
			int y = 60;

			// ===== NAME =====
			Label^ lblName = gcnew Label();
			lblName->Text = L"Student Name:";
			lblName->ForeColor = Color::White;
			lblName->Location = Point(x, y);
			lblName->AutoSize = true;
			Controls->Add(lblName);

			txtName = gcnew TextBox();
			txtName->Location = Point(x + 140, y);
			Controls->Add(txtName);

			// ===== ID =====
			y += 40;
			Label^ lblID = gcnew Label();
			lblID->Text = L"Student ID:";
			lblID->ForeColor = Color::White;
			lblID->Location = Point(x, y);
			lblID->AutoSize = true;
			Controls->Add(lblID);

			txtID = gcnew TextBox();
			txtID->Location = Point(x + 140, y);
			Controls->Add(txtID);

			// ===== SUBJECTS =====
			txtMarks = gcnew array<TextBox^>(6);
			for (int i = 0; i < 6; i++)
			{
				y += 40;
				Label^ lblSub = gcnew Label();
				lblSub->Text = L"Subject " + (i + 1) + L":";
				lblSub->ForeColor = Color::White;
				lblSub->Location = Point(x, y);
				lblSub->AutoSize = true;
				Controls->Add(lblSub);

				txtMarks[i] = gcnew TextBox();
				txtMarks[i]->Location = Point(x + 140, y);
				Controls->Add(txtMarks[i]);
			}

			// ===== BUTTONS =====
			y += 50;

			btnAdd = gcnew Button();
			btnAdd->Text = L"Add Student";
			btnAdd->Location = Point(x, y);
			btnAdd->Click += gcnew EventHandler(this, &MyForm::AddStudent);
			Controls->Add(btnAdd);

			btnShow = gcnew Button();
			btnShow->Text = L"Show All";
			btnShow->Location = Point(x + 130, y);
			btnShow->Click += gcnew EventHandler(this, &MyForm::ShowStudents);
			Controls->Add(btnShow);

			btnLoad = gcnew Button();
			btnLoad->Text = L"Load File";
			btnLoad->Location = Point(x + 260, y);
			btnLoad->Click += gcnew EventHandler(this, &MyForm::LoadFromFile);
			Controls->Add(btnLoad);

			// ===== SEARCH =====
			y += 50;

			Label^ lblSearch = gcnew Label();
			lblSearch->Text = L"Search by ID:";
			lblSearch->ForeColor = Color::White;
			lblSearch->Location = Point(x, y);
			lblSearch->AutoSize = true;
			Controls->Add(lblSearch);

			txtSearchID = gcnew TextBox();
			txtSearchID->Location = Point(x + 140, y);
			Controls->Add(txtSearchID);

			btnSearch = gcnew Button();
			btnSearch->Text = L"Search";
			btnSearch->Location = Point(x + 260, y);
			btnSearch->Click += gcnew EventHandler(this, &MyForm::SearchByID);
			Controls->Add(btnSearch);

			// ===== LIST BOX =====
			listBox = gcnew ListBox();
			listBox->Location = System::Drawing::Point(450, 60);
			listBox->Size = System::Drawing::Size(400, 460);
			Controls->Add(listBox);
		}

		// ===== LOGIC =====
		void AddStudent(System::Object^ sender, System::EventArgs^ e)
		{
			// Validate Name
			if (String::IsNullOrWhiteSpace(txtName->Text))
			{
				MessageBox::Show("Please enter the student name.");
				return;
			}

			// Validate ID
			int id;
			if (!Int32::TryParse(txtID->Text, id))
			{
				MessageBox::Show("Student ID must be a valid number.");
				return;
			}

			Student^ s = gcnew Student();
			s->name = txtName->Text;
			s->id = id;

			float total = 0.0f;

			for (int i = 0; i < 6; i++)
			{
				float mark;

				if (!float::TryParse(txtMarks[i]->Text, mark))
				{
					MessageBox::Show(
						"Please enter a valid numeric mark for Subject " + (i + 1)
					);
					return;
				}

				if (mark < 0 || mark > 100)
				{
					MessageBox::Show(
						"Marks must be between 0 and 100 (Subject " + (i + 1) + ")"
					);
					return;
				}

				s->marks[i] = mark;
				total += mark;
			}

			s->average = total / 6.0f;
			s->status = (s->average >= 50.0f) ? "Pass" : "Fail";

			students->Add(s);

			MessageBox::Show("Student added successfully!");

			// Optional: clear inputs after adding
			txtName->Clear();
			txtID->Clear();
			for (int i = 0; i < 6; i++)
				txtMarks[i]->Clear();
		}


		void ShowStudents(Object^, EventArgs^)
		{
			listBox->Items->Clear();
			for each (Student ^ s in students)
			{
				listBox->Items->Add(
					s->name + L" | ID: " + s->id +
					L" | Avg: " + s->average.ToString("F1") +
					L" | " + s->status);
			}
		}

		void SearchByID(Object^, EventArgs^)
		{
			int id = Int32::Parse(txtSearchID->Text);
			listBox->Items->Clear();

			for each (Student ^ s in students)
			{
				if (s->id == id)
				{
					listBox->Items->Add(
						s->name + L" | ID: " + s->id +
						L" | Avg: " + s->average.ToString("F1") +
						L" | " + s->status);
					return;
				}
			}
			MessageBox::Show(L"Student not found.");
		}

		void SaveToFile()
		{
			StreamWriter^ sw = gcnew StreamWriter(L"students.txt");
			for each (Student ^ s in students)
				sw->WriteLine(
					s->name + L"," + s->id + L"," +
					s->average + L"," + s->status);
			sw->Close();
		}

		void LoadFromFile(Object^, EventArgs^)
		{
			if (!File::Exists(L"students.txt"))
			{
				MessageBox::Show(L"No file found.");
				return;
			}

			students->Clear();
			for each (String ^ line in File::ReadAllLines(L"students.txt"))
			{
				array<String^>^ p = line->Split(',');
				Student^ s = gcnew Student();
				s->name = p[0];
				s->id = Int32::Parse(p[1]);
				s->average = float::Parse(p[2]);
				s->status = p[3];
				students->Add(s);
			}
			MessageBox::Show(L"Data loaded successfully!");
		}
	};
}

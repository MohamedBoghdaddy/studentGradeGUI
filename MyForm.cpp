//#include "MyForm.h"
//#include <fstream>
//
//using namespace StudentGradeGUI;
//
//// ---------------- CONSTRUCTOR ----------------
//MyForm::MyForm(void)
//{
//	students = gcnew List<Student^>();
//	InitializeComponent();
//
//	this->Text = "Student Grade Management System";
//	this->Size = Size(800, 600);
//	this->BackColor = Color::FromArgb(30, 30, 30);
//
//	txtMarks = gcnew array<TextBox^>(6);
//
//	Label^ title = gcnew Label();
//	title->Text = "Student Grade Management System";
//	title->Font = gcnew Drawing::Font("Segoe UI", 16, FontStyle::Bold);
//	title->ForeColor = Color::White;
//	title->Location = Point(200, 10);
//	title->AutoSize = true;
//	Controls->Add(title);
//
//	txtName = gcnew TextBox();
//	txtName->Location = Point(150, 60);
//	Controls->Add(txtName);
//
//	txtID = gcnew TextBox();
//	txtID->Location = Point(150, 100);
//	Controls->Add(txtID);
//
//	for (int i = 0; i < 6; i++)
//	{
//		txtMarks[i] = gcnew TextBox();
//		txtMarks[i]->Location = Point(150, 140 + i * 35);
//		Controls->Add(txtMarks[i]);
//	}
//
//	btnAdd = gcnew Button();
//	btnAdd->Text = "Add Student";
//	btnAdd->Location = Point(50, 380);
//	btnAdd->Click += gcnew EventHandler(this, &MyForm::AddStudent);
//	Controls->Add(btnAdd);
//
//	btnShow = gcnew Button();
//	btnShow->Text = "Show All";
//	btnShow->Location = Point(200, 380);
//	btnShow->Click += gcnew EventHandler(this, &MyForm::ShowStudents);
//	Controls->Add(btnShow);
//
//	listBox = gcnew ListBox();
//	listBox->Location = Point(350, 60);
//	listBox->Size = Size(400, 460);
//	Controls->Add(listBox);
//}
//
//// ---------------- DESTRUCTOR ----------------
//MyForm::~MyForm()
//{
//	if (components)
//		delete components;
//}
//
//// ---------------- ADD STUDENT ----------------
//void MyForm::AddStudent(Object^ sender, EventArgs^ e)
//{
//	Student^ s = gcnew Student();
//	s->name = txtName->Text;
//	s->id = Int32::Parse(txtID->Text);
//
//	float total = 0;
//	for (int i = 0; i < 6; i++)
//	{
//		s->marks[i] = float::Parse(txtMarks[i]->Text);
//		total += s->marks[i];
//	}
//
//	s->average = total / 6;
//	s->status = (s->average >= 50) ? "Pass" : "Fail";
//
//	students->Add(s);
//
//	// Save to file using std::ofstream + UTF-8 safe ToString()
//	std::ofstream file("students.txt", std::ios::out);
//	for each (Student ^ st in students)
//	{
//		file << st->name->ToString()->Data() << ","
//			<<

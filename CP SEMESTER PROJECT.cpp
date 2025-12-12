#include<iostream>
#include<string>
using namespace std;

const int MAX_STUDENTS = 50;
const int MAX_DAYS = 30;

int rollno[MAX_STUDENTS];
string names[MAX_STUDENTS];
int marks[MAX_STUDENTS][6];
float avg[MAX_STUDENTS];
char grade[MAX_STUDENTS];
bool attendance[MAX_STUDENTS][MAX_DAYS];
int totalstuds = 0;
int totalattendancedays = 0;

char calculategrades(float avg) 
{
    if (avg >= 85)
        return 'A';
    else if (avg >= 70) 
        return 'B';
    else if (avg >= 50) 
        return 'C';
    return 'F';
}

void addstudent() 
{
    if (totalstuds >= MAX_STUDENTS) 
    {
        cout << "Student limit has been reached" << endl;
        return;
    }
    int roll;
    cout << "Enter the roll number: ";
    cin >> roll;
    for (int i = 0; i < totalstuds; i++)
    {
        if (rollno[i] == roll) 
        {
            cout << "Roll number already exists" << endl;
            return;
        }
    }
    rollno[totalstuds] = roll;
    cout << "Enter the name: ";
    cin >> names[totalstuds];
    int total = 0;
    cout << "Enter marks for 6 subjects: ";
    for (int i = 0; i < 6; i++) 
    {
        cin >> marks[totalstuds][i];
        if (marks[totalstuds][i] < 0 || marks[totalstuds][i] > 100) 
        {
            cout << "Invalid marks" << endl;
            return;
        }
        total += marks[totalstuds][i];
    }
    avg[totalstuds] = total / 6.0;
    grade[totalstuds] = calculategrades(avg[totalstuds]);
    totalstuds++;
    cout << "Student has been added successfully" << endl;
}

void displayall() 
{
    if (totalstuds == 0) 
    {
        cout << "No students to display" << endl;
        return;
    }
    for (int i = 0; i < totalstuds; i++) 
    {
        cout << "\nName: " << names[i];
        cout << "\nRoll: " << rollno[i];
        cout << "\nMarks: ";
        for (int j = 0; j < 6; j++) cout << marks[i][j] << " ";
        cout << "\nAverage: " << avg[i];
        cout << "\nGrade: " << grade[i] << endl;
    }
}

void searchstudent() 
{
    int roll;
    cout << "Enter the roll number: ";
    cin >> roll;
    for (int i = 0; i < totalstuds; i++)
    {
        if (rollno[i] == roll) 
        {
            cout << "\nName: " << names[i];
            cout << "\nMarks: ";
            for (int j = 0; j < 6; j++) cout << marks[i][j] << " ";
            cout << "\nAverage: " << avg[i];
            cout << "\nGrade: " << grade[i] << endl;
            return;
        }
    }
    cout << "Student not found" << endl;
}

void deleteStudent() 
{
    int roll;
    cout << "Enter the roll number to delete: ";
    cin >> roll;
    for (int i = 0; i < totalstuds; i++)
    {
        if (rollno[i] == roll) 
        {
            for (int j = i; j < totalstuds - 1; j++) 
            {
                rollno[j] = rollno[j + 1];
                names[j] = names[j + 1];
                for (int k = 0; k < 6; k++) marks[j][k] = marks[j + 1][k];
                avg[j] = avg[j + 1];
                grade[j] = grade[j + 1];
            }
            totalstuds--;
            cout << "Student has been deleted" << endl;
            return;
        }
    }
    cout << "Student not found" << endl;
}

void topthree() 
{
    if (totalstuds < 3)
    {
        cout << "Not enough students to display Top 3" << endl;
        return;
    }

    for (int i = 0; i < totalstuds - 1; i++) {
        for (int j = 0; j < totalstuds - i - 1; j++) {
            if (avg[j] < avg[j + 1]) {
                float tempAvg = avg[j]; avg[j] = avg[j + 1]; avg[j + 1] = tempAvg;
                int tempRoll =rollno[j]; rollno[j] = rollno[j + 1]; rollno[j + 1] = tempRoll;
                string tempName = names[j]; names[j] = names[j + 1]; names[j + 1] = tempName;
                char tempGrade = grade[j]; grade[j] = grade[j + 1]; grade[j + 1] = tempGrade;
                for (int k = 0; k < 6; k++) {
                    int tempMark = marks[j][k]; marks[j][k] = marks[j + 1][k]; marks[j + 1][k] = tempMark;
                }
            }
        }
    }

    cout << "Top 3 students:" << endl;;
    for (int i = 0; i < 3; i++) {
        cout << names[i] << " (Avg: " << avg[i] << ")"<<endl;
    }
}

void markattendance() 
{
    if (totalattendancedays >= MAX_DAYS) 
    {
        cout << "Attendance limit reached" << endl;
        return;
    }
    cout << "Mark attendance (1=Present, 0=Absent):\n";
    for (int i = 0; i < totalstuds; i++) {
        int y;
        cout << names[i] << ": ";
        cin >> y;
        attendance[i][totalattendancedays] = (y == 1);
    }
    totalattendancedays++;
    cout << "Attendance has been marked\n";
}

void showattendance() 
{
    int roll;
    cout << "Enter roll number: ";
    cin >> roll;
    for (int i = 0; i < totalstuds; i++) 
    {
        if (rollno[i] == roll)
        {
            for (int days= 0; days < totalattendancedays; days++) 
            cout << (attendance[i][days] ? "P" : "A");
            cout << endl;
            return;
        }
    }
    cout << "Student not found" << endl;
}

void updatemarks() 
{
    int roll;
    cout << "Enter roll number to update marks: ";
    cin >> roll;
    for (int i = 0; i < totalstuds; i++)
    {
        if (rollno[i] == roll) 
        {
            int total = 0;
            cout << "Enter 6 new marks: ";
            for (int j = 0; j < 6; j++) 
            {
                cin >> marks[i][j];
                total += marks[i][j];
            }
            avg[i] = total / 6.0;
            grade[i] = calculategrades(avg[i]);
            cout << "Marks have been updated" << endl;
            return;
        }
    }
    cout << "Student not found" << endl;
}

void attendancepercentage() 
{
    for (int i = 0; i < totalstuds; i++) 
    {
        int present = 0;
        for (int d = 0; d < totalattendancedays; d++) if (attendance[i][d]) present++;
        float percent = (totalattendancedays == 0) ? 0 : (present * 100.0 / totalattendancedays);
        cout << names[i] << " - " << percent << "%";
        if (percent < 75) cout << " (Low Attendance)";
        cout << endl;
    }
}

void laptopscheme()
{
    string name;
    float g;
    cout << "Enter the student name: ";
    cin >> name;
    cout << "Enter the grade: ";
    cin >> g;
    if (g >= 85)
    {
        cout << name << " is eligible for the PM Laptop Scheme\n";
    }
    else
    {
        cout << name << " is NOT eligible for the PM Laptop Scheme\n";
    }
    
}
int main()
{
    while (true) 
    {
        cout << "\n*********Menu**********\n";
        cout << "1.Add students\n2.Display All\n3.Search\n4.Update Marks\n5.Delete\n6.Top 3\n7.Mark attendance\n8.Show attendance\n9.Attendance percentage\n10.Laptop scheme\n11.Exit\n";

        int choice;
        cin >> choice;

        if (choice == 1)
            addstudent();
        else if (choice == 2)
            displayall();
        else if (choice == 3)
            searchstudent();
        else if (choice == 4)
            updatemarks();
        else if (choice == 5)
            deleteStudent();
        else if (choice == 6)
            topthree();
        else if (choice == 7)
            markattendance();
        else if (choice == 8)
            showattendance();
        else if (choice == 9)
            attendancepercentage();
        else if (choice == 10)
            laptopscheme();
        else if (choice == 11)
            break;
        else
            cout << "Invalid option" << endl;
    }
    return 0;
}

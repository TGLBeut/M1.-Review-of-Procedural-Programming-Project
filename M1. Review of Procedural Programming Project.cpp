// M1. Review of Procedural Programming Project.cpp
// Programmer: Sean Greene
// 2/17/2026
// Project: Grade Book
// Requiremenets: Write a C++ program that reads student names and test scores from a data file, computes each student’s average test score, assigns a letter grade based on a defined grading scale, and outputs a formatted grade report.
// The program must be modular and use parallel arrays and partially filled arrays so that it does not assume a fixed number of students.Write a C++ program that reads student names and test scores from a data file, computes each student’s average test score, assigns a letter grade based on a defined grading scale, and outputs a formatted grade report.
// The program must be modular and use parallel arrays and partially filled arrays so that it does not assume a fixed number of students.

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;
const int number_of_tests = 5;
const int max_students = 100;

int read_student_data(string names[], int scores[][number_of_tests]);
void calculate_averages(int student_count, int scores[][number_of_tests], double averages[]);
char get_letter_grade(double average);
void output_report(int student_count, string names[], double averages[]);

int main()
{
    string names[max_students];
    int scores[max_students][number_of_tests];
    double averages[max_students];

    int student_count = read_student_data(names, scores);

    calculate_averages(student_count, scores, averages);

    output_report(student_count, names, averages);

    return 0;
}

int read_student_data(string names[], int scores[][number_of_tests])
{
    ifstream infile("students.txt");

    int count = 0;

    if (!infile)
    {
        cout << "error opening file\n";
        return 0;
    }

    while (infile >> names[count])
    {
        for (int i = 0; i < number_of_tests; i++)
        {
            infile >> scores[count][i];
        }

        count++;
    }

    infile.close();

    return count;
}

void calculate_averages(int student_count, int scores[][number_of_tests], double averages[])
{
    for (int i = 0; i < student_count; i++)
    {
        int total = 0;

        for (int j = 0; j < number_of_tests; j++)
        {
            total += scores[i][j];
        }

        averages[i] = (double)total / number_of_tests;
    }
}

char get_letter_grade(double average)
{
    if (average >= 90)
        return 'A';
    else if (average >= 80)
        return 'B';
    else if (average >= 70)
        return 'C';
    else if (average >= 60)
        return 'D';
    else
        return 'F';
}

void output_report(int student_count, string names[], double averages[])
{
    cout << left << setw(15) << "student"
        << setw(15) << "average"
        << setw(10) << "grade" << endl;

    cout << "-----------------------------------\n";

    for (int i = 0; i < student_count; i++)
    {
        cout << left << setw(15) << names[i]
            << setw(15) << fixed << setprecision(2) << averages[i]
            << setw(10) << get_letter_grade(averages[i])
            << endl;
    }
}
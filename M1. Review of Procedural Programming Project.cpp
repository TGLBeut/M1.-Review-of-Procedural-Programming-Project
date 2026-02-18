// M1. Review of Procedural Programming Project.cpp
// Programmer: Sean Greene
// 2/17/2026
// Project: Rock, Paper, Scissors Tournament
// Requiremenets: This project requires you to write a fully procedural C++ program (no classes or structs) that allows a human player to play multiple rounds of Rock, Paper, Scissors against the computer until the user chooses to quit. The program must use modular functions, validate user input, generate the computer’s choice using the <random> library, apply correct game rules, and track scores across rounds including draws. When the user quits, the program must display the final scores and announce the tournament winner or declare a draw, and the submission must include proper documentation, planning, testing, and a GitHub repository with organized commits.

#include <iostream>
#include <string>
#include <random>

using namespace std;

string get_player_choice();
string get_computer_choice();
int determine_winner(string player_choice, string computer_choice);
void update_scores(int result, int& player_score, int& computer_score);
void display_tournament_winner(int player_score, int computer_score);

int main()
{
    int player_score = 0;
    int computer_score = 0;

    string player_choice;
    string computer_choice;

    cout << "rock paper scissors tournament\n";
    cout << "------------------------------\n";

    while (true)
    {
        player_choice = get_player_choice();

        if (player_choice == "quit")
        {
            break;
        }

        computer_choice = get_computer_choice();

        cout << "computer chose: " << computer_choice << endl;

        int result = determine_winner(player_choice, computer_choice);

        update_scores(result, player_score, computer_score);

        cout << "current score - you: " << player_score
            << " computer: " << computer_score << endl;

        cout << "------------------------------\n";
    }

    display_tournament_winner(player_score, computer_score);

    return 0;
}

string get_player_choice()
{
    string choice;

    while (true)
    {
        cout << "enter rock, paper, scissors, or quit: ";
        cin >> choice;

        if (choice == "rock" || choice == "paper" ||
            choice == "scissors" || choice == "quit")
        {
            return choice;
        }
        else
        {
            cout << "invalid input. try again.\n";
        }
    }
}

string get_computer_choice()
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 3);

    int number = dist(gen);

    if (number == 1)
        return "rock";
    else if (number == 2)
        return "paper";
    else
        return "scissors";
}

int determine_winner(string player_choice, string computer_choice)
{
    if (player_choice == computer_choice)
    {
        cout << "round result: draw\n";
        return 0;
    }

    if ((player_choice == "rock" && computer_choice == "scissors") ||
        (player_choice == "paper" && computer_choice == "rock") ||
        (player_choice == "scissors" && computer_choice == "paper"))
    {
        cout << "round result: you win\n";
        return 1;
    }
    else
    {
        cout << "round result: computer wins\n";
        return -1;
    }
}

void update_scores(int result, int& player_score, int& computer_score)
{
    if (result == 1)
    {
        player_score++;
    }
    else if (result == -1)
    {
        computer_score++;
    }
}

void display_tournament_winner(int player_score, int computer_score)
{
    cout << "\nfinal score - you: " << player_score
        << " computer: " << computer_score << endl;

    if (player_score > computer_score)
    {
        cout << "tournament winner: you\n";
    }
    else if (computer_score > player_score)
    {
        cout << "tournament winner: computer\n";
    }
    else
    {
        cout << "tournament result: draw\n";
    }
}

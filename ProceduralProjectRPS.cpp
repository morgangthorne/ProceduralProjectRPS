// Project Name: ProceduralProjectRPS.cpp 
// Programmer: Morgan Thorne
// Date: 9/22/25


#include <iostream>
#include <random>
#include <cctype>

using namespace std;

//Function Prototypes
int Get_User_Choice();
int Get_Computer_Choice();
int Determine_Victor(int User_Choice, int Computer_Choice);
void Display_Results(int User_Choice, int Computer_Choice, int Result);
void Score_Keeper(int Result, int& User_Score, int& Computer_Score);
void Game_Announcer(int User_Score, int Computer_Score);



int main()
{
    bool Play = true;

    int User_Score = 0;
    int Computer_Score = 0;

    while (Play) {
        int User = Get_User_Choice();

        if (User == 0) {   // quit option chosen
            Play = false;
            break;
        }
    
        int Computer = Get_Computer_Choice();
        int Result = Determine_Victor(User, Computer);

        Display_Results(User, Computer, Result);
        Score_Keeper(Result, User_Score, Computer_Score);

        cout << "Scores\n" << "You: " << User_Score << "  Computer: " << Computer_Score << endl;

    }

    Game_Announcer(User_Score, Computer_Score);

    return 0;
}

int Get_User_Choice() {
    char User_Choice;

    while (true) {
        cout << "Rock(R), Paper(P), Scissors(S), or Quit(Q): ";

        if (!(cin >> User_Choice)) {//Handles Input Error, Clears buffer so any char or string entered doesn't stay.
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input error. Try again.\n";
            continue;
        }

        User_Choice = tolower(static_cast<unsigned char>(User_Choice));//Allows any char entered to be correct format, stops capital letters from causing bugs.

        if (User_Choice == 'r') {//Input for Rock
            return 1;
        }
        else if (User_Choice == 'p') {//Input for Paper
            return 2;
        }
        else if (User_Choice == 's') {//Input for Scissors
            return 3;
        }
        else if (User_Choice == 'q') {//Allows user to quit
            return 0;
        }
        else { //Error message for any invalid input
            cout << "Invalid Choice! Enter Valid Character: \n";
        }
    }
}

int Get_Computer_Choice() {

    random_device myEngine;

    //Creates an object the will give the random int parameters of 1-3.
    uniform_int_distribution<int> randomInt(1, 3);

    //Uses the engine to generate a random number.
    int number = randomInt(myEngine);

    //Returns the number
    return number;
}



int Determine_Victor(int User_Choice, int Computer_Choice) {
    
    if (User_Choice == Computer_Choice) {
        return 0; //Draw
    }
    else if ((User_Choice == 1 && Computer_Choice == 3) || (User_Choice == 2 && Computer_Choice == 1) || (User_Choice == 3 && Computer_Choice == 2)) {
        return 1; //User Wins
    }
    else {
        return 2; //Computer Wins
    }

}

void Display_Results(int User_Choice, int Computer_Choice, int Result) {//Uses an array to hold the Choices and you win and you lose messages use thos to display correct choice.

    string Choices[] = { "Rock", "Paper", "Scissors" };

    cout << "You chose " << Choices[User_Choice - 1] << endl;
    cout << "Computer chose " << Choices[Computer_Choice - 1] << endl;

    if (Result == 0) {
        cout << "Draw!\n";
    }
    else if (Result == 1) {
        cout << "You won! " << Choices[User_Choice - 1] << " beats " << Choices[Computer_Choice - 1] << "!\n";
    }
    else {
        cout << "You lose! " << Choices[User_Choice - 1] << " does not beat " << Choices[Computer_Choice - 1] << "!\n";
    }
}

void Score_Keeper(int Result, int& User_Score, int& Computer_Score) {//Keeps user and computer score and increments by 1 if either side wins.

    if (Result == 1) {
        User_Score++;
    }
    else if (Result == 2) {
        Computer_Score++;
    }
}

void Game_Announcer(int User_Score, int Computer_Score) {//Just announces game winner and score once player has quit.

    cout << "=============================\n";
    cout << "   Tournament Results\n";
    cout << "=============================\n";
    cout << "Final Score -> You: " << User_Score
        << " | Computer: " << Computer_Score << "\n";

    if (User_Score > Computer_Score) {
        cout << "Congratulations! You won the tournament!\n";
    }
    else if (Computer_Score > User_Score) {
        cout << "Better luck next time! The computer wins the tournament!\n";
    }
    else {
        cout << "The tournament has ended in a draw!\n";
    }
}
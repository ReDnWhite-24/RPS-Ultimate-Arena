#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

// Function to clear console screen
void clearScreen()
{
    system("cls");
}

// Function to get valid integer input
int getIntegerInput()
{
    int value;

    while (!(cin >> value))
    {
        cout << "Invalid input! Please enter a valid number: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cin.ignore(10000, '\n');
    return value;
}

// Function to get valid Y/N input
char getYesNoChoice(string message)
{
    string input;

    while (true)
    {
        cout << message;
        cin >> input;

        if (input == "Y" || input == "y")
            return 'Y';

        if (input == "N" || input == "n")
            return 'N';

        cout << "Invalid input! Please enter Y or N.\n";
    }
}

// Function to get any key for continuation
void getContinueInput()
{
    string input;
    cin >> input;
}

// Function to display choices
void displayChoice(int choice)
{
    if (choice == 1)
        cout << "Rock";
    else if (choice == 2)
        cout << "Paper";
    else
        cout << "Scissors";
}

// Function to get a valid choice
int getChoice(int player)
{
    int choice;

    while (true)
    {
        cout << "\nPlayer " << player << ", choose:\n";
        cout << "1. Rock\n";
        cout << "2. Paper\n";
        cout << "3. Scissors\n";
        cout << "Enter your choice: ";

        choice = getIntegerInput();

        if (choice >= 1 && choice <= 3)
            return choice;

        cout << "Invalid choice! Try again.\n";
    }
}

// Function to decide the winner
int findWinner(int p1, int p2)
{
    if (p1 == p2)
        return 0;

    if ((p1 == 1 && p2 == 3) ||
        (p1 == 2 && p2 == 1) ||
        (p1 == 3 && p2 == 2))
        return 1;

    return 2;
}

// Function to update scores using pointers
void updateScore(int winner, int* score1, int* score2)
{
    if (winner == 1)
        (*score1)++;
    else if (winner == 2)
        (*score2)++;
}

// Function to handle shield activation using pointers
void handleShield(string playerName, bool* shield, bool* useShield)
{
    if (*shield)
    {
        char choice = getYesNoChoice(
            "\n" + playerName + ", do you want to activate your shield? (Y/N): "
        );

        if (choice == 'Y' || choice == 'y')
        {
            *useShield = true;
            *shield = false;
            cout << "\nShield activated!\n";
        }
        else
        {
            cout << "\nShield saved for later.\n";
        }
    }
    else
    {
        cout << "\n" << playerName << "'s shield has been used up!\n";
    }
}

// Function to select game mode
int selectMode()
{
    int mode;

    do
    {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Player vs Computer\n";
        cout << "2. Player vs Player\n";
        cout << "3. Duel Mode\n";
        cout << "4. Exit Game\n";
        cout << "Select game mode: ";

        mode = getIntegerInput();

        if (mode < 1 || mode > 4)
            cout << "Invalid mode! Please try again.\n";

    } while (mode < 1 || mode > 4);

    return mode;
}

// Function to select number of rounds
int selectRounds()
{
    int rounds;

    do
    {
        cout << "\nSelect number of rounds (3-5): ";

        rounds = getIntegerInput();

        if (rounds < 3 || rounds > 5)
            cout << "Please select 3, 4 or 5 rounds.\n";

    } while (rounds < 3 || rounds > 5);

    return rounds;
}

// Player vs Computer
void playerVsComputer()
{
    int player, computer;
    int playerScore = 0, computerScore = 0;
    int rounds = selectRounds();

    for (int i = 1; i <= rounds; i++)
    {
        cout << "\n========== ROUND " << i << " ==========\n";

        player = getChoice(1);
        computer = rand() % 3 + 1;

        cout << "\nYou chose: ";
        displayChoice(player);

        cout << "\nComputer chose: ";
        displayChoice(computer);

        int winner = findWinner(player, computer);

        if (winner == 1)
            cout << "\nYou win this round!\n";
        else if (winner == 2)
            cout << "\nComputer wins this round!\n";
        else
            cout << "\nIt's a draw!\n";

        updateScore(winner, &playerScore, &computerScore);

        cout << "\nYour Score: " << playerScore;
        cout << "\nComputer Score: " << computerScore << endl;
    }

    cout << "\n========== FINAL RESULT ==========\n";

    if (playerScore > computerScore)
        cout << "Congratulations! You won the match!\n";
    else if (computerScore > playerScore)
        cout << "Computer won the match!\n";
    else
        cout << "The match is a draw!\n";
}

// Player vs Player
void playerVsPlayer()
{
    string name1, name2;
    int p1, p2;
    int score1 = 0, score2 = 0;
    int rounds = selectRounds();

    cout << "\nEnter Player 1 name: ";
    cin >> name1;

    cout << "Enter Player 2 name: ";
    cin >> name2;

    for (int i = 1; i <= rounds; i++)
    {
        cout << "\n========== ROUND " << i << " ==========\n";

        p1 = getChoice(1);

        cout << "\n" << name1 << ", your choice is recorded.";
        cout << "\nPass the computer to " << name2 << ".";
        cout << "\nPress any key and Enter to continue: ";

        getContinueInput();
        clearScreen();

        cout << "========== ROUND " << i << " ==========\n";

        p2 = getChoice(2);

        cout << "\n" << name1 << " chose: ";
        displayChoice(p1);

        cout << "\n" << name2 << " chose: ";
        displayChoice(p2);

        int winner = findWinner(p1, p2);

        if (winner == 1)
            cout << "\n" << name1 << " wins this round!\n";
        else if (winner == 2)
            cout << "\n" << name2 << " wins this round!\n";
        else
            cout << "\nIt's a draw!\n";

        updateScore(winner, &score1, &score2);

        cout << "\n" << name1 << " Score: " << score1;
        cout << "\n" << name2 << " Score: " << score2 << endl;

        if (i < rounds)
        {
            cout << "\nPress any key and Enter for next round: ";
            getContinueInput();
            clearScreen();
        }
    }

    cout << "\n========== FINAL RESULT ==========\n";

    if (score1 > score2)
        cout << name1 << " wins the match!\n";
    else if (score2 > score1)
        cout << name2 << " wins the match!\n";
    else
        cout << "The match is a draw!\n";
}

// Duel Mode
void duelMode()
{
    string name1, name2;
    int p1, p2;
    int score1 = 0, score2 = 0;
    int lives1 = 3, lives2 = 3;
    bool shield1 = true, shield2 = true;
    int round = 1;

    cout << "\n========== DUEL MODE ==========\n";

    cout << "\nEnter Player 1 name: ";
    cin >> name1;

    cout << "Enter Player 2 name: ";
    cin >> name2;

    int mysteryRound = rand() % 5 + 1;

    while (lives1 > 0 && lives2 > 0)
    {
        cout << "\n========== DUEL MODE ==========\n";

        if (round == mysteryRound)
        {
            cout << "\n************************************\n";
            cout << "          MYSTERY ROUND!\n";
            cout << "       DOUBLE POINTS ACTIVE!\n";
            cout << "************************************\n";
        }
        else
        {
            cout << "\n========== ROUND " << round << " ==========\n";
        }

        cout << "\n" << name1 << " Lives: " << lives1;
        cout << "\n" << name2 << " Lives: " << lives2;

        cout << "\n\n" << name1 << " Score: " << score1;
        cout << "\n" << name2 << " Score: " << score2;

        // PLAYER 1 TURN
        cout << "\n\n========== PLAYER 1 TURN ==========\n";

        bool useShield1 = false;
        bool useShield2 = false;

        handleShield(name1, &shield1, &useShield1);
        p1 = getChoice(1);

        cout << "\n" << name1 << ", your turn is complete.";
        cout << "\nPlease pass the computer to " << name2 << ".";
        cout << "\nPress any key and Enter to continue: ";

        getContinueInput();
        clearScreen();

        // PLAYER 2 TURN
        cout << "========== DUEL MODE ==========\n";

        if (round == mysteryRound)
        {
            cout << "\n************************************\n";
            cout << "          MYSTERY ROUND!\n";
            cout << "       DOUBLE POINTS ACTIVE!\n";
            cout << "************************************\n";
        }
        else
        {
            cout << "\n========== ROUND " << round << " ==========\n";
        }

        cout << "\n========== PLAYER 2 TURN ==========\n";

        handleShield(name2, &shield2, &useShield2);
        p2 = getChoice(2);

        // DISPLAY RESULTS
        cout << "\n========== ROUND RESULT ==========\n";

        cout << "\n" << name1 << " chose: ";
        displayChoice(p1);

        cout << "\n" << name2 << " chose: ";
        displayChoice(p2);

        int winner = findWinner(p1, p2);

        if (winner == 1)
        {
            cout << "\n\n" << name1 << " wins the round!\n";

            score1 += (round == mysteryRound) ? 2 : 1;

            if (useShield2)
                cout << name2 << "'s shield protected a life!\n";
            else
                lives2--;
        }
        else if (winner == 2)
        {
            cout << "\n\n" << name2 << " wins the round!\n";

            score2 += (round == mysteryRound) ? 2 : 1;

            if (useShield1)
                cout << name1 << "'s shield protected a life!\n";
            else
                lives1--;
        }
        else
        {
            cout << "\n\nIt's a draw! No points or lives lost.\n";
        }

        // DISPLAY UPDATED STATUS
        cout << "\n========== DUEL STATUS ==========\n";

        cout << "\n" << name1 << " | Score: " << score1
            << " | Lives: " << lives1
            << " | Shield: " << (shield1 ? "Available" : "Used");

        cout << "\n" << name2 << " | Score: " << score2
            << " | Lives: " << lives2
            << " | Shield: " << (shield2 ? "Available" : "Used");

        round++;

        if (lives1 > 0 && lives2 > 0)
        {
            cout << "\n\nPress any key and Enter for next round: ";
            getContinueInput();
            clearScreen();
        }
    }

    // FINAL RESULT
    cout << "\n========== DUEL FINISHED ==========\n";

    cout << "\n" << name1 << " Final Score: " << score1;
    cout << "\n" << name2 << " Final Score: " << score2;

    if (score1 > score2)
        cout << "\n\n" << name1 << " WINS THE DUEL!\n";
    else if (score2 > score1)
        cout << "\n\n" << name2 << " WINS THE DUEL!\n";
    else
        cout << "\n\nTHE DUEL ENDS IN A DRAW!\n";
}

// Main Function
int main()
{
    srand(time(0));

    int mode;

    do
    {
        mode = selectMode();

        if (mode == 1)
            playerVsComputer();
        else if (mode == 2)
            playerVsPlayer();
        else if (mode == 3)
            duelMode();
        else
            cout << "\nThanks for playing RPS Ultimate Arena!\n";

        if (mode != 4)
        {
            char again = getYesNoChoice("\n\nReturn to main menu? (Y/N): ");

            if (again != 'Y' && again != 'y')
                break;

            clearScreen();
        }

    } while (mode != 4);

    cout << "\nThanks for playing!\n";

    return 0;
}
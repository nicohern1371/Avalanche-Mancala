/*******************************************
Name: Nicolas Hernandez
Instructor: Wayne Cook
Purpose: Create a working two player mancala game (avalanche)
Date: 11/11/2026
**********************************************/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>

using namespace std;

const int BOARD_SIZE = 14;

struct PlayerStats
{
	string name;
	int games = 0;
	int wins = 0;
	int losses = 0;
	int ties = 0;
};

//start every regular pit with 4 stones and stores with zero
void initializeBoard(int board[])
{
	for (int i = 0; i < BOARD_SIZE; i++)
		board[i] = 4;
	board[6] = 0;
	board[13] = 0;
}

//print the six pits on each side and both players' stores.
void displayBoard(const int board[], const string& p1, const string& p2)
{
    cout << "\n=============== MANCALA ===============\n";
    cout << "        " << p2 << " (Player 2)\n";
    cout << "       ";
    for (int i = 6; i >= 1; i--)
        cout << setw(4) << i;
    cout << "   <- Pit numbers\n";
    cout << "       ";
    for (int i = 12; i >= 7; i--)
        cout << setw(4) << board[i];
    cout << '\n';
    cout << setw(4) << board[13] << "                           " << board[6] << '\n';
    cout << "       ";
    for (int i = 0; i <= 5; i++)
        cout << setw(4) << board[i];
    cout << '\n';
    cout << "       ";
    for (int i = 1; i <= 6; i++)
        cout << setw(4) << i;
    cout << "   <- Pit numbers\n";
    cout << "        " << p1 << " (Player 1)\n";
    cout << "=======================================\n";
}

//ask for an existing, noempty pit on the current players side
int selectPit(const int board[], int currentPlayer, const string& name)
{
    while (true)
    {
        cout << '\n' << name << ", choose a pit (1-6): ";
        string line;
        if (!getline(cin, line)) return -1;

        istringstream input(line);
        int pit;
        string extra;
        if (!(input >> pit) || (input >> extra) || pit < 1 || pit > 6)
        {
            cout << "Please enter a number from 1 to 6.\n";
            continue;
        }

        int index = currentPlayer == 1 ? pit - 1 : pit + 6;
        if (board[index] == 0)
        {
            cout << "That pit is empty. Choose another.\n";
            continue;
        }
        return pit;
    }
}

 // distributes stones using Avalanche Mancala rules
 // Continues moving stones until the last stone lands in an empty pit or the current player's store
bool makeMove(int board[], int currentPlayer, int pit)
{
    // converts the selected pit into an array index
    int index;

    if (currentPlayer == 1)
    {
        index = pit - 1;
    }
    else
    {
        index = pit + 6;
    }

    // Pick up the stones from the selected pit
    int stones = board[index];
    board[index] = 0;

    // Identify the current player's store
    int store = currentPlayer == 1 ? 6 : 13;

    // Continue distributing stones until the move ends
    while (true)
    {
        // Drop stones one at a time around the board
        while (stones > 0)
        {
            index = (index + 1) % BOARD_SIZE;

            // Skip the opponent's store.
            if ((currentPlayer == 1 && index == 13) ||
                (currentPlayer == 2 && index == 6))
            {
                continue;
            }

            board[index]++;
            stones--;
        }

        // ending in your own store allows the player another turn
        if (index == store)
        {
            return true;
        }

        // continue if the last stone landed in an occupied pit
        if (board[index] > 1)
        {
            stones = board[index];
            board[index] = 0;
        }
        else
        {
            // landing in an empty pit ends the turn
            break;
        }
    }

    // no extra turns in this version
    return false;
}

// game ends when either player has no stones in their six pits
bool gameOver(const int board[])
{
    int side1 = 0;
    int side2 = 0;
    for (int i = 0; i < 6; i++) side1 += board[i];
    for (int i = 7; i < 13; i++) side2 += board[i];
    return side1 == 0 || side2 == 0;
}

// move any stones remaining on the board into the appropriate store
void collectRemainingStones(int board[])
{
    for (int i = 0; i < 6; i++)
    {
        board[6] += board[i];
        board[i] = 0;
    }
    for (int i = 7; i < 13; i++)
    {
        board[13] += board[i];
        board[i] = 0;
    }
}

// load the name and four statistics from the player's text file
void loadStats(PlayerStats& player)
{
    ifstream file(player.name + ".txt");
    if (!file) return;  // a new player keeps zero statistics

    string savedName;
    int games, wins, losses, ties;
    if (getline(file, savedName) && savedName == player.name &&
        file >> games >> wins >> losses >> ties &&
        games >= 0 && wins >= 0 && losses >= 0 && ties >= 0 &&
        games == wins + losses + ties)
    {
        player.games = games;
        player.wins = wins;
        player.losses = losses;
        player.ties = ties;
        cout << "Loaded stats for " << player.name << ".\n";
    }
    else
        cout << "No valid stats found for " << player.name
        << "; starting at zero.\n";
}

// write the player's name and statistics in the same format used to read
void saveStats(const PlayerStats& player)
{
    ofstream file(player.name + ".txt");
    if (!file)
    {
        cout << "Could not save stats for " << player.name << ".\n";
        return;
    }
    file << player.name << '\n'
        << player.games << '\n'
        << player.wins << '\n'
        << player.losses << '\n'
        << player.ties << '\n';
}

// displays a player's current game statistics
void displayStats(const PlayerStats& player)
{
    cout << "\n===== " << player.name << "'s Statistics =====\n";
    cout << "Games Played: " << player.games << endl;
    cout << "Wins:         " << player.wins << endl;
    cout << "Losses:       " << player.losses << endl;
    cout << "Ties:         " << player.ties << endl;
    cout << "===================================\n";
}

// get a player name that can safely be used as a Windows filename
string getName(const string& prompt, const string& other = "")
{
    while (true)
    {
        cout << prompt;
        string name;
        if (!getline(cin, name)) return "";
        if (name.empty() || name == other ||
            name.find_first_of("\\/:*?\"<>|") != string::npos ||
            name.back() == '.' || name.back() == ' ')
        {
            cout << "Enter a different name without filename symbols.\n";
            continue;
        }
        return name;
    }
}

// ask whether the same two players want another game
bool playAgain()
{
    while (true)
    {
        cout << "\nPlay again? (Y/N): ";
        string answer;
        if (!getline(cin, answer)) return false;
        if (answer == "Y" || answer == "y") return true;
        if (answer == "N" || answer == "n") return false;
        cout << "Please enter Y or N.\n";
    }
}

void clearScreen()
{
    system("cls");
}

int main()
{
    cout << "Welcome to Avalanche Mancala!\n";

    PlayerStats player1, player2;

    // get both players' names
    player1.name = getName("Player 1 name: ");
    if (player1.name.empty()) return 1;

    player2.name = getName("Player 2 name: ", player1.name);
    if (player2.name.empty()) return 1;

    // Load previously saved player statistics
    loadStats(player1);
    loadStats(player2);

    do
    {
        int board[BOARD_SIZE];
        initializeBoard(board);

        // Player 1 always starts
        int currentPlayer = 1;

        // Keeps track of whether an extra turn was earned
        bool extraTurn = false;

        // Continue playing until one side is empty
        while (!gameOver(board))
        {
            // Clear the previous board from the screen
            clearScreen();

            // Display the updated board.
            displayBoard(board, player1.name, player2.name);

            // Display the extra-turn message after clearing
            if (extraTurn)
            {
                cout << "\nYour last stone landed in your store!";
                cout << "\nYou earned another turn!\n";
            }

            // Reset the message for the next move
            extraTurn = false;

            // determine whose turn it is
            const string& name = currentPlayer == 1
                ? player1.name : player2.name;

            cout << "\n===== " << name << "'s Turn =====\n";

            // ask the player to choose a pit
            int pit = selectPit(board, currentPlayer, name);

            if (pit == -1)
            {
                saveStats(player1);
                saveStats(player2);
                return 1;
            }

            // distribute stones using Avalanche rules
            extraTurn = makeMove(board, currentPlayer, pit);

            // switch players unless an extra turn was earned
            if (!extraTurn)
            {
                currentPlayer = 3 - currentPlayer;
            }
        }

        // move remaining stones to the players stores
        collectRemainingStones(board);

        // display the final board
        clearScreen();
        displayBoard(board, player1.name, player2.name);

        // display the final scores
        cout << "\nFinal scores: " << player1.name
            << " " << board[6]
            << " - " << player2.name
            << " " << board[13] << '\n';

        // update games played
        player1.games++;
        player2.games++;

        // determine the winner and update statistics
        if (board[6] > board[13])
        {
            cout << player1.name << " wins!\n";
            player1.wins++;
            player2.losses++;
        }
        else if (board[13] > board[6])
        {
            cout << player2.name << " wins!\n";
            player2.wins++;
            player1.losses++;
        }
        else
        {
            cout << "It's a tie!\n";
            player1.ties++;
            player2.ties++;
        }

        // display the updated player statistics
        displayStats(player1);
        displayStats(player2);

        // save the statistics after every completed game
        saveStats(player1);
        saveStats(player2);

    } while (playAgain());

    cout << "\nPlayer statistics saved. Goodbye!\n";

    return 0;
}
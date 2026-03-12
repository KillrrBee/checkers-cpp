#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cmath>
#include <iomanip>
using namespace std;

// ============================================================
//  CHECKERS GAME
//  A two-player terminal-based Checkers game in C++
//
//  Board representation:
//    '#' = invalid (light) square
//    '.' = empty playable square
//    'b' = Black piece    'B' = Black King
//    'r' = Red piece      'R' = Red King
// ============================================================

// ── Function Declarations ────────────────────────────────────

// Board & Piece Management
void initializeBoard(char board[][8]);
void displayBoard(char board[][8]);
bool isValidSquare(int row, int col);
bool isPieceAt(char board[][8], int row, int col, char color);
void movePiece(char board[][8], int fromRow, int fromCol, int toRow, int toCol);
void removePiece(char board[][8], int row, int col, int& blackPieces, int& redPieces);
bool promoteToKing(char board[][8], int row, int col);
bool isKing(char board[][8], int row, int col);
void countPieces(char board[][8], int& blackPieces, int& redPieces);
void displayPieceCount(int blackPieces, int redPieces);

// Move Validation & Game Logic
char switchPlayer(char currentPlayer);
bool getCoordinates(int& fromRow, int& fromCol, int& toRow, int& toCol);
bool isValidRegularMove(char board[8][8], int fromRow, int fromCol, int toRow, int toCol, char currentPlayer);
bool isValidCapture(char board[8][8], int fromRow, int fromCol, int toRow, int toCol, char currentPlayer);
void executeCapture(char board[8][8], int fromRow, int fromCol, int toRow, int toCol, int& blackPieces, int& redPieces);
bool canCapture(char board[8][8], int row, int col, char currentPlayer);
bool hasForcedCaptures(char board[8][8], char currentPlayer);
bool canContinueCapture(char board[8][8], int row, int col, char currentPlayer);
bool hasValidMoves(char board[8][8], char currentPlayer);
int checkWinCondition(char board[8][8], int blackPieces, int redPieces);
bool executeMove(char board[8][8], int fromRow, int fromCol, int toRow, int toCol, char currentPlayer, int& blackPieces, int& redPieces);

// UI & File I/O
void clearScreen();
void pauseScreen();
int displayMainMenu();
void showInstructions();
void displayTurnInfo(char currentPlayer, int turnNumber);
void displayStatistics(int gamesPlayed, int blackWins, int redWins);
void displayWinScreen(int winner, int turnNumber);
void saveGame(const char* filename, char board[8][8], char currentPlayer, int blackPieces, int redPieces, int turnNumber);
bool loadGame(const char* filename, char board[8][8], char& currentPlayer, int& blackPieces, int& redPieces, int& turnNumber);


// ============================================================
//  MAIN
// ============================================================
int main() {
    char board[8][8];
    int blackPieces = 12, redPieces = 12, turnNumber = 1;
    int gamesPlayed = 0, blackWins = 0, redWins = 0;
    char currentPlayer = 'b';
    bool gameOver = false, exitProgram = false;

    // Main program loop — keeps running until the user chooses Exit
    while (!exitProgram) {
        int menuChoice = displayMainMenu();

        switch (menuChoice) {

            // ── New Game ─────────────────────────────────────
            case 1: {
                // Reset all game state for a fresh game
                initializeBoard(board);
                blackPieces = 12; redPieces = 12;
                currentPlayer = 'b'; turnNumber = 1;
                gameOver = false;

                while (!gameOver) {
                    clearScreen();
                    displayBoard(board);
                    displayPieceCount(blackPieces, redPieces);
                    displayTurnInfo(currentPlayer, turnNumber);

                    // Allow player to save and exit mid-game
                    cout << "\n[C] Continue  [S] Save and Exit\n";
                    cout << "Choice: ";
                    char gameChoice;
                    cin >> gameChoice;
                    cin.ignore(10000, '\n');

                    if (gameChoice == 'S' || gameChoice == 's') {
                        saveGame("checkers_save.txt", board, currentPlayer, blackPieces, redPieces, turnNumber);
                        break;
                    }

                    // Keep asking for input until the player enters a valid move
                    int fromRow, fromCol, toRow, toCol;
                    bool validMove = false;
                    while (!validMove) {
                        if (getCoordinates(fromRow, fromCol, toRow, toCol)) {
                            validMove = executeMove(board, fromRow, fromCol, toRow, toCol, currentPlayer, blackPieces, redPieces);
                        }
                    }

                    // Check if the move ended the game
                    int winner = checkWinCondition(board, blackPieces, redPieces);
                    if (winner != 0) {
                        clearScreen();
                        displayBoard(board);
                        displayWinScreen(winner, turnNumber);
                        gameOver = true;
                        gamesPlayed++;
                        if (winner == 1) blackWins++; else redWins++;
                    }

                    // Switch to the other player; increment turn after both have moved
                    currentPlayer = switchPlayer(currentPlayer);
                    if (currentPlayer == 'b') turnNumber++;
                }
                pauseScreen();
                break;
            }

            // ── Load Saved Game ───────────────────────────────
            case 2: {
                if (loadGame("checkers_save.txt", board, currentPlayer, blackPieces, redPieces, turnNumber)) {
                    cout << "\nResume game? (y/n): ";
                    char choice;
                    cin >> choice;
                    cin.ignore(10000, '\n');

                    if (choice == 'y' || choice == 'Y') {
                        gameOver = false;

                        // Same game loop as New Game, resumed from saved state
                        while (!gameOver) {
                            clearScreen();
                            displayBoard(board);
                            displayPieceCount(blackPieces, redPieces);
                            displayTurnInfo(currentPlayer, turnNumber);

                            cout << "\n[C] Continue  [S] Save and Exit\n";
                            cout << "Choice: ";
                            char gameChoice;
                            cin >> gameChoice;
                            cin.ignore(10000, '\n');

                            if (gameChoice == 'S' || gameChoice == 's') {
                                saveGame("checkers_save.txt", board, currentPlayer, blackPieces, redPieces, turnNumber);
                                break;
                            }

                            int fromRow, fromCol, toRow, toCol;
                            bool validMove = false;
                            while (!validMove) {
                                if (getCoordinates(fromRow, fromCol, toRow, toCol)) {
                                    validMove = executeMove(board, fromRow, fromCol, toRow, toCol, currentPlayer, blackPieces, redPieces);
                                }
                            }

                            int winner = checkWinCondition(board, blackPieces, redPieces);
                            if (winner != 0) {
                                clearScreen();
                                displayBoard(board);
                                displayWinScreen(winner, turnNumber);
                                gameOver = true;
                                gamesPlayed++;
                                if (winner == 1) blackWins++; else redWins++;
                            }

                            currentPlayer = switchPlayer(currentPlayer);
                            if (currentPlayer == 'b') turnNumber++;
                        }
                    }
                }
                pauseScreen();
                break;
            }

            case 3: { showInstructions(); break; }
            case 4: { displayStatistics(gamesPlayed, blackWins, redWins); break; }

            // ── Exit ─────────────────────────────────────────
            case 5: {
                cout << "\nThank you for playing Checkers!\n";
                cout << "Final Statistics:\n";
                cout << "Games Played: " << gamesPlayed << "\n";
                cout << "Black Wins:   " << blackWins << "\n";
                cout << "Red Wins:     " << redWins << "\n";
                pauseScreen();
                exitProgram = true;
                break;
            }

            default: {
                cout << "Invalid choice! Please try again.\n";
                pauseScreen();
                break;
            }
        }
    }
    return 0;
}


// ============================================================
//  BOARD & PIECE MANAGEMENT
// ============================================================

// Sets up the starting board layout.
// Dark squares (where (row+col) is odd) are playable.
// Black pieces occupy rows 0–2, red pieces occupy rows 5–7.
void initializeBoard(char board[][8]) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if ((row + col) % 2 == 0) {
                board[row][col] = '#';  // Invalid light square
            } else {
                if (row < 3)       board[row][col] = 'b';  // Black piece
                else if (row >= 5) board[row][col] = 'r';  // Red piece
                else               board[row][col] = '.';  // Empty square
            }
        }
    }
}

// Prints the board to the terminal with row/column labels and a legend.
void displayBoard(char board[][8]) {
    cout << endl << "  +---+---+---+---+---+---+---+---+" << endl;
    for (int row = 0; row < 8; row++) {
        cout << row << " |";
        for (int col = 0; col < 8; col++) {
            cout << " " << board[row][col] << " |";
        }
        cout << endl << "  +---+---+---+---+---+---+---+---+" << endl;
    }
    cout << "    0   1   2   3   4   5   6   7" << endl;
    cout << endl << "Legend: b=Black  B=Black King  r=Red  R=Red King" << endl << endl;
}

// Returns true if (row, col) is within the board and is a valid dark (playable) square.
bool isValidSquare(int row, int col) {
    if (row < 0 || row > 7 || col < 0 || col > 7) return false;
    return ((row + col) % 2 == 1);
}

// Returns true if there is a piece of the given color at (row, col).
// color = 'b' checks for black pieces (b or B), color = 'r' checks for red (r or R).
bool isPieceAt(char board[][8], int row, int col, char color) {
    char piece = board[row][col];
    if (color == 'b') return (piece == 'b' || piece == 'B');
    if (color == 'r') return (piece == 'r' || piece == 'R');
    return false;
}

// Moves the piece from one square to another, leaving the original square empty.
void movePiece(char board[][8], int fromRow, int fromCol, int toRow, int toCol) {
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = '.';
}

// Removes a piece from the board and decrements the appropriate piece counter.
void removePiece(char board[][8], int row, int col, int& blackPieces, int& redPieces) {
    char piece = board[row][col];
    if (piece == 'b' || piece == 'B') blackPieces--;
    else if (piece == 'r' || piece == 'R') redPieces--;
    board[row][col] = '.';
}

// Promotes a piece to King if it has reached the opponent's back row.
// Black promotes at row 7, red promotes at row 0.
// Returns true if a promotion occurred.
bool promoteToKing(char board[][8], int row, int col) {
    char piece = board[row][col];
    if (piece == 'b' && row == 7) { board[row][col] = 'B'; return true; }
    if (piece == 'r' && row == 0) { board[row][col] = 'R'; return true; }
    return false;
}

// Returns true if the piece at (row, col) is a King (B or R).
bool isKing(char board[][8], int row, int col) {
    char piece = board[row][col];
    return (piece == 'B' || piece == 'R');
}

// Counts all black and red pieces currently on the board.
void countPieces(char board[][8], int& blackPieces, int& redPieces) {
    blackPieces = 0; redPieces = 0;
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            char piece = board[row][col];
            if (piece == 'b' || piece == 'B') blackPieces++;
            else if (piece == 'r' || piece == 'R') redPieces++;
        }
    }
}

// Displays a formatted box showing how many pieces each player has remaining.
void displayPieceCount(int blackPieces, int redPieces) {
    cout << "+----------------+" << endl;
    cout << "|  PIECE COUNT   |" << endl;
    cout << "+----------------+" << endl;
    cout << "| Black: " << setw(7) << blackPieces << " |" << endl;
    cout << "| Red:   " << setw(7) << redPieces   << " |" << endl;
    cout << "+----------------+" << endl << endl;
}


// ============================================================
//  MOVE VALIDATION & GAME LOGIC
// ============================================================

// Switches the current player from black to red or vice versa.
char switchPlayer(char currentPlayer) {
    return (currentPlayer == 'b') ? 'r' : 'b';
}

// Prompts the current player to enter their move as four coordinates.
// Returns false if the input is non-numeric or out of range (0–7).
bool getCoordinates(int& fromRow, int& fromCol, int& toRow, int& toCol) {
    cout << "\nEnter move (fromRow fromCol toRow toCol): ";
    cin >> fromRow >> fromCol >> toRow >> toCol;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input! Please enter numbers only.\n";
        return false;
    }

    if (fromRow < 0 || fromRow > 7 || fromCol < 0 || fromCol > 7 ||
        toRow  < 0 || toRow  > 7 || toCol  < 0 || toCol  > 7) {
        cout << "Invalid coordinates! Must be 0-7.\n";
        return false;
    }
    return true;
}

// Checks whether a regular (non-capture) move is valid.
// Regular pieces can only move forward; kings can move in any diagonal direction.
bool isValidRegularMove(char board[8][8], int fromRow, int fromCol, int toRow, int toCol, char currentPlayer) {
    if (!isValidSquare(toRow, toCol)) return false;
    if (board[toRow][toCol] != '.') return false;  // Target square must be empty

    int rowDiff = toRow - fromRow;
    int colDiff = abs(toCol - fromCol);
    if (colDiff != 1) return false;  // Must move exactly one column diagonally

    char piece = board[fromRow][fromCol];
    if (piece == 'b') return (rowDiff == 1);           // Black moves down (increasing row)
    if (piece == 'r') return (rowDiff == -1);           // Red moves up (decreasing row)
    if (piece == 'B' || piece == 'R') return (abs(rowDiff) == 1);  // Kings move either direction
    return false;
}

// Checks whether a capture (jump) move is valid.
// A capture moves two squares diagonally over an opponent's piece into an empty square.
bool isValidCapture(char board[8][8], int fromRow, int fromCol, int toRow, int toCol, char currentPlayer) {
    int rowDiff = toRow - fromRow;
    int colDiff = abs(toCol - fromCol);

    if (colDiff != 2 || abs(rowDiff) != 2) return false;  // Must jump exactly two squares
    if (board[toRow][toCol] != '.') return false;           // Landing square must be empty

    // Find the piece being jumped over (the middle square)
    int midRow = fromRow + rowDiff / 2;
    int midCol = fromCol + (toCol - fromCol) / 2;
    char piece    = board[fromRow][fromCol];
    char midPiece = board[midRow][midCol];

    // The middle piece must belong to the opponent
    if (piece == 'b' || piece == 'B') {
        if (midPiece != 'r' && midPiece != 'R') return false;
    } else if (piece == 'r' || piece == 'R') {
        if (midPiece != 'b' && midPiece != 'B') return false;
    } else return false;

    // Non-king pieces can only capture in their forward direction
    if (piece == 'b') return (rowDiff == 2);
    if (piece == 'r') return (rowDiff == -2);
    return true;  // Kings can capture in any diagonal direction
}

// Executes a capture move: removes the jumped piece, moves the capturing piece,
// and checks if it should be promoted to King.
void executeCapture(char board[8][8], int fromRow, int fromCol, int toRow, int toCol, int& blackPieces, int& redPieces) {
    int midRow = fromRow + (toRow - fromRow) / 2;
    int midCol = fromCol + (toCol - fromCol) / 2;
    removePiece(board, midRow, midCol, blackPieces, redPieces);
    movePiece(board, fromRow, fromCol, toRow, toCol);
    promoteToKing(board, toRow, toCol);
}

// Returns true if the piece at (row, col) has at least one valid capture available.
bool canCapture(char board[8][8], int row, int col, char currentPlayer) {
    int directions[4][2] = {{2, 2}, {2, -2}, {-2, 2}, {-2, -2}};
    for (int i = 0; i < 4; i++) {
        int newRow = row + directions[i][0];
        int newCol = col + directions[i][1];
        if (isValidCapture(board, row, col, newRow, newCol, currentPlayer)) return true;
    }
    return false;
}

// Returns true if any piece belonging to currentPlayer has a capture available.
// Used to enforce the forced-capture rule.
bool hasForcedCaptures(char board[8][8], char currentPlayer) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (isPieceAt(board, row, col, currentPlayer)) {
                if (canCapture(board, row, col, currentPlayer)) return true;
            }
        }
    }
    return false;
}

// Returns true if the piece at (row, col) can make another capture (multi-jump check).
bool canContinueCapture(char board[8][8], int row, int col, char currentPlayer) {
    return canCapture(board, row, col, currentPlayer);
}

// Returns true if currentPlayer has at least one legal move (regular or capture).
// Used to detect a stalemate/blocked condition.
bool hasValidMoves(char board[8][8], char currentPlayer) {
    int directions[4][2] = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (isPieceAt(board, row, col, currentPlayer)) {
                // Check regular moves
                for (int i = 0; i < 4; i++) {
                    int newRow = row + directions[i][0];
                    int newCol = col + directions[i][1];
                    if (isValidRegularMove(board, row, col, newRow, newCol, currentPlayer)) return true;
                }
                // Check captures
                if (canCapture(board, row, col, currentPlayer)) return true;
            }
        }
    }
    return false;
}

// Checks the win condition after each move.
// Returns: 1 if Black wins, 2 if Red wins, 0 if the game is still ongoing.
int checkWinCondition(char board[8][8], int blackPieces, int redPieces) {
    if (blackPieces == 0)              return 2;  // All black pieces captured
    if (redPieces == 0)                return 1;  // All red pieces captured
    if (!hasValidMoves(board, 'b'))    return 2;  // Black has no legal moves
    if (!hasValidMoves(board, 'r'))    return 1;  // Red has no legal moves
    return 0;
}

// Validates and executes a move entered by the player.
// Enforces the forced-capture rule and handles multi-jump continuation.
// Returns true if the turn should end, false if the player must move again.
bool executeMove(char board[8][8], int fromRow, int fromCol, int toRow, int toCol,
                 char currentPlayer, int& blackPieces, int& redPieces) {

    // Make sure the player is moving their own piece
    if (!isPieceAt(board, fromRow, fromCol, currentPlayer)) {
        cout << "That's not your piece!\n";
        return false;
    }

    bool mustCapture = hasForcedCaptures(board, currentPlayer);

    // Handle capture move
    if (isValidCapture(board, fromRow, fromCol, toRow, toCol, currentPlayer)) {
        executeCapture(board, fromRow, fromCol, toRow, toCol, blackPieces, redPieces);
        cout << "Capture successful!\n";

        // Offer multi-jump if another capture is available from the new position
        if (canContinueCapture(board, toRow, toCol, currentPlayer)) {
            cout << "\nYou can capture again with this piece!\n";
            cout << "Continue capturing? (y/n): ";
            char choice;
            cin >> choice;
            cin.ignore(10000, '\n');
            if (choice == 'y' || choice == 'Y') return false;  // Keep same player's turn
        }
        return true;
    }

    // Block regular move if a capture is available (forced-capture rule)
    if (mustCapture) {
        cout << "You must capture when possible!\n";
        return false;
    }

    // Handle regular move
    if (isValidRegularMove(board, fromRow, fromCol, toRow, toCol, currentPlayer)) {
        movePiece(board, fromRow, fromCol, toRow, toCol);
        if (promoteToKing(board, toRow, toCol)) cout << "Piece promoted to King!\n";
        cout << "Move successful!\n";
        return true;
    }

    cout << "Invalid move!\n";
    return false;
}


// ============================================================
//  UI & FILE I/O
// ============================================================

// Clears the terminal screen (works on both Windows and Unix/Linux/Mac).
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Pauses the program until the user presses Enter.
void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.clear();
    cin.ignore(10000, '\n');
    cin.get();
}

// Displays the main menu and returns the player's choice as an integer.
int displayMainMenu() {
    clearScreen();
    cout << "\n====================================\n";
    cout << "          CHECKERS GAME\n";
    cout << "====================================\n\n";
    cout << "[1] New Game (2 Players)\n";
    cout << "[2] Load Game\n";
    cout << "[3] Instructions\n";
    cout << "[4] Statistics\n";
    cout << "[5] Exit\n\n";
    cout << "Enter your choice: ";
    int choice;
    cin >> choice;
    cin.ignore(10000, '\n');
    return choice;
}

// Displays the game instructions screen.
void showInstructions() {
    clearScreen();
    cout << "\n====================================\n";
    cout << "           INSTRUCTIONS\n";
    cout << "====================================\n\n";
    cout << "OBJECTIVE:\n";
    cout << "  Capture all opponent pieces OR block all their moves.\n\n";
    cout << "MOVEMENT:\n";
    cout << "  - Regular pieces move diagonally forward only.\n";
    cout << "  - Kings move diagonally in any direction.\n\n";
    cout << "CAPTURES:\n";
    cout << "  - Jump over an opponent's piece diagonally to capture it.\n";
    cout << "  - You MUST capture if a capture is available (forced capture).\n";
    cout << "  - If another capture is possible after jumping, you may continue.\n\n";
    cout << "KINGS:\n";
    cout << "  - Reach the opponent's back row to promote to King.\n";
    cout << "  - Kings are shown as 'B' (Black King) or 'R' (Red King).\n\n";
    cout << "WIN CONDITIONS:\n";
    cout << "  - Eliminate all opponent pieces, OR\n";
    cout << "  - Leave the opponent with no legal moves.\n\n";
    pauseScreen();
}

// Shows the current player and turn number at the top of each turn.
void displayTurnInfo(char currentPlayer, int turnNumber) {
    cout << "\n====================================\n";
    cout << "  Turn " << turnNumber;
    if (currentPlayer == 'b') cout << " - BLACK'S MOVE\n";
    else                       cout << " - RED'S MOVE\n";
    cout << "====================================\n";
}

// Displays win/loss statistics and win rates for the current session.
void displayStatistics(int gamesPlayed, int blackWins, int redWins) {
    clearScreen();
    cout << "\n====================================\n";
    cout << "           STATISTICS\n";
    cout << "====================================\n\n";
    cout << "Games Played: " << gamesPlayed << endl;
    cout << "Black Wins:   " << blackWins   << endl;
    cout << "Red Wins:     " << redWins     << endl;
    if (gamesPlayed > 0) {
        double blackWinRate = (blackWins * 100.0) / gamesPlayed;
        double redWinRate   = (redWins   * 100.0) / gamesPlayed;
        cout << "\nBlack Win Rate: " << blackWinRate << "%\n";
        cout << "Red Win Rate:   " << redWinRate   << "%\n";
    }
    pauseScreen();
}

// Displays the win screen showing which player won and how long the game lasted.
void displayWinScreen(int winner, int turnNumber) {
    cout << "\n====================================\n";
    if (winner == 1) cout << "           BLACK WINS!\n";
    else             cout << "           RED WINS!\n";
    cout << "====================================\n";
    cout << "\nGame lasted " << turnNumber << " turns.\n\n";
}

// Saves the current game state to a text file so it can be resumed later.
// Saves: current player, piece counts, turn number, and the full board.
void saveGame(const char* filename, char board[8][8], char currentPlayer,
              int blackPieces, int redPieces, int turnNumber) {
    ofstream file(filename);
    if (!file) { cout << "Error saving game!\n"; return; }

    file << currentPlayer << endl;
    file << blackPieces << " " << redPieces << endl;
    file << turnNumber << endl;
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) file << board[row][col];
        file << endl;
    }
    file.close();
    cout << "Game saved successfully!\n";
}

// Loads a previously saved game from a text file.
// Returns true if the file was found and loaded successfully.
bool loadGame(const char* filename, char board[8][8], char& currentPlayer,
              int& blackPieces, int& redPieces, int& turnNumber) {
    ifstream file(filename);
    if (!file) { cout << "Save file not found!\n"; return false; }

    file >> currentPlayer >> blackPieces >> redPieces >> turnNumber;
    file.ignore();
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) file >> board[row][col];
    }
    file.close();
    cout << "Game loaded successfully!\n";
    return true;
}

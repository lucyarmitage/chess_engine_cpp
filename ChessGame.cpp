#include "ChessGame.h"
#include <iostream>


/* Constructor for ChessGame, setting White to move first */
ChessGame::ChessGame() : whiteToMove(true) {
    // Initialise board to an empty state (null pointers at every square)
    for (int rank = 0; rank < 8; rank++) {
        for (int file= 0; file < 8; file++) {
            board[rank][file] = nullptr;    
        }
    }
}


/* Retrieves piece at specified square */
Piece* ChessGame::getPiece(int rank, int file) const {
    return board[rank][file];
}


/*  Loads chessboard state from a FEN string */
void ChessGame::loadState(const string fen) {

    // Clear the chessboard before loading a new game
    for (int rank = 0; rank < 8; rank++) {
        for (int file = 0; file < 8; file++) {
            if (board[rank][file] != nullptr) {
                delete board[rank][file]; // Deallocate memory for the current piece
                board[rank][file] = nullptr; // Set pointer to null to avoid dangling pointers
            }
        }
    }

    // Determine whether White or Black to move
    if (fen[fen.find(' ') + 1] == 'w') {
        whiteToMove = true;
    } else {
        whiteToMove = false;
    }

    // Load starting board from FEN string 
    int rank = 0;
    int file = 0;
    int i = 0; 
    char ch = fen[i]; // Initialise `ch` with the first character of the FEN string

    // Loop until the end of first component of FEN
    while (ch != ' ') { 
        if (isalpha(ch)) {     // if character represents a piece

            bool isWhite = isupper(ch); // Determine if piece is White
            char type = tolower(ch);    // Convert to lowercase for switch-case

            // Create the Piece and place it on the board
            switch (type) {
                case 'k': board[rank][file] = new King(isWhite, "King"); break;
                case 'r': board[rank][file] = new Rook(isWhite, "Rook"); break;
                case 'b': board[rank][file] = new Bishop(isWhite, "Bishop"); break;
                case 'q': board[rank][file] = new Queen(isWhite, "Queen"); break;
                case 'n': board[rank][file] = new Knight(isWhite, "Knight"); break;
                case 'p': board[rank][file] = new Pawn(isWhite, "Pawn"); break;
                default: break;
            }
            file++; // Move to the next next square
        } 

        // Leave the number of squares empty (nullptrs)
        else if (isdigit(ch)) { 
            file += ch - '0';
        } 

        // Move to the first file of the next rank
        else if (ch == '/') {  
            rank++;
            file = 0; 
        }

        // Move to the next character in the FEN string
        i++;
        ch = fen[i];
    }

    cout << "A new board state is loaded!" << endl;
}


/* Submits a move for the current player, validates it, and updates the game state */
void ChessGame::submitMove(const char source[2], const char dest[2]) {

    // Convert positions from chess notation to board indices
    int sourceFile = source[0] - 'A';
    int sourceRank = 8 - (source[1] - '0') ;
    int destFile = dest[0] - 'A';
    int destRank = 8 - (dest[1] - '0');

    // Retrieve the piece at the source position (exits if no piece)
    Piece* movingPiece = board[sourceRank][sourceFile];
    if (movingPiece == nullptr) {
        cout << "There is no piece at position " << source << "!" << endl;
        return;
    }

    // Checks if move is legal, exits if not
    if(!(isMoveLegal(sourceRank, sourceFile, destRank, destFile, movingPiece, false, dest))) {
        return;
    }

    // Move piece and determine if it was a capture
    Piece* capturedPiece = movePiece(sourceRank, sourceFile, destRank, destFile);
    cout << (whiteToMove ? "White's " : "Black's ") << movingPiece->getType()
         << " moves from " << source << " to " << dest;
    // If a capture, captured piece is deleted 
    if (capturedPiece != nullptr) {
        cout << " taking " << (whiteToMove ? "Black's " : "White's ") << capturedPiece->getType();
        delete capturedPiece;
    }
    cout << endl;

    // Mark the moving piece as having moved, if it hasn't already
    if (!movingPiece->getHasMoved()) {
        movingPiece->setHasMoved(true);
    } 

    // If castling, rook is moved automatically 
    if (movingPiece->getType() == "King" && abs(destFile - sourceFile) == 2) {
        int rookSourceFile = (destFile > sourceFile) ? 7 : 0;
        int rookDestFile = (destFile > sourceFile) ? destFile - 1 : destFile + 1;
        movePiece(sourceRank, rookSourceFile, sourceRank, rookDestFile);
        board[sourceRank][rookDestFile]->setHasMoved(true);
    }

    // Check if the opponent's king is in check after the move
    if (isKingInCheck(!whiteToMove)) {
        // If opponent's king is in check, check if it is also checkmate
        if (isCheckmateOrStalemate(!whiteToMove)) {
            cout << (whiteToMove ? "Black" : "White") << " is in checkmate" << endl;
            return;
        }
        cout << (whiteToMove ? "Black" : "White") << " is in check" << endl;
    // Check if opponent is in stalemate after the move 
    } else if (isCheckmateOrStalemate(!whiteToMove)) {
        cout << "Stalemate" << endl;
        return;
    }

    // Toggle the turn
    whiteToMove = !whiteToMove;
}


/* Checks whether a move is allowed */
bool ChessGame::isMoveLegal(int sourceRank, int sourceFile, int destRank, int destFile, Piece* movingPiece, bool suppressOutput, const string dest) {

    // Check if source or destination squares are out of bounds
    if (sourceFile < 0 || sourceFile > 7 || 
        sourceRank < 0 || sourceRank > 7 ||
        destFile < 0 || destFile > 7 || 
        destRank < 0 || destRank > 7) {
            if (!suppressOutput) {
        cout << "Invalid move: square out of bounds." << endl;
            }
        return false;
    }

    // Check if source and destination squares are the same
    if (sourceFile == destFile && sourceRank == destRank) {
        if (!suppressOutput) {
            cout << "Invalid move: same destination square as source square." << endl;
        } 
        return false;
    }

    // Check if wrong colour attempts to move
    if (whiteToMove != movingPiece->getIsWhite()) {
            if (!suppressOutput) {
                cout << "It is not " << (whiteToMove ? "Black" : "White") << "'s turn to move!" << endl;
            }
        return false;
    }   

    // Check if destination square is occupied by player's own piece 
    if (board[destRank][destFile] != nullptr) {
        if (board[destRank][destFile]->getIsWhite() == whiteToMove) {
            if (!suppressOutput) {
                cout << "Cannot move to a square occupied by your own piece!" << endl;
            }
            return false;
        }
    }

    // Check if piece's movement rules allow this move
    if (!movingPiece->isValidMove(sourceRank, sourceFile, destRank, destFile, *this)) {
        if (!suppressOutput) {        
            cout << (whiteToMove ? "White's " : "Black's ") << movingPiece->getType() << " cannot move to " << dest << "!" << endl;
        }
        return false;
    }

    // Temporarily make move to check if it leaves the king in check
    Piece* destPiece = board[destRank][destFile];
    board[destRank][destFile] = movingPiece;
    board[sourceRank][sourceFile] = nullptr;
    bool kingInCheck = isKingInCheck(movingPiece->getIsWhite());
    // Undo the temporary move to restore the original board state
    board[sourceRank][sourceFile] = movingPiece;
    board[destRank][destFile] = destPiece;
    if (kingInCheck) {
        if (!suppressOutput) {
            cout << (whiteToMove ? "White " : "Black ") << "cannot put own king in check!" << endl;
        }
        return false;
    }

    // If all checks pass, move is legal
    return true; 

}


/* Moves a piece from source to destination square */
Piece* ChessGame::movePiece(int sourceRank, int sourceFile, int destRank, int destFile) {
    Piece* capturedPiece = board[destRank][destFile];
    board[destRank][destFile] = board[sourceRank][sourceFile];
    board[sourceRank][sourceFile] = nullptr;
    return capturedPiece;   // Returns the piece that is captured, or nullptr otherwise
}


/* Determine's whether player's king is in check */
bool ChessGame::isKingInCheck(bool isWhite) const {

    int kingRank, kingFile;

    // Locates the king of the specified color on the board
    for (int rank = 0; rank < 8; rank++) {
        for (int file = 0; file < 8; file++) {
            Piece* piece = board[rank][file];
            if (piece != nullptr && piece->getType() == "King" && piece->getIsWhite() == isWhite) {
                kingRank = rank;
                kingFile = file;
            }
        }
    }

    // Checks all opponent pieces to see if any can legally attack the king's position
    for (int rank = 0; rank < 8; rank++) {
        for (int file = 0; file < 8; file++) {
            Piece* opponentPiece = board[rank][file];
            if (opponentPiece != nullptr && opponentPiece->getIsWhite() != isWhite) {
                if (opponentPiece->isValidMove(rank, file, kingRank, kingFile, *this)) {
                    return true;   
                }
            }
        }
    }

    // If no opponent piece can attack the king, the king is not in check
    return false;
}


/* Determines whether player is in checkmate/stalemate */
bool ChessGame::isCheckmateOrStalemate(bool isWhite) {

    // Save current turn so can restore later
    bool initialTurn = whiteToMove;
    // Temporarily swap who's turn it is
    whiteToMove = isWhite;

    // Iterate through all squares on the board to find pieces belonging to the specified color
    for (int rank = 0; rank < 8; rank++) {
        for (int file = 0; file < 8; file++) {
            Piece* piece = board[rank][file];
            if (piece != nullptr && piece->getIsWhite() == isWhite) {
                // For each piece, try moving it to every possible destination square
                for (int destRank = 0; destRank < 8; destRank++) {
                    for (int destFile = 0; destFile < 8; destFile++) {

                        // If a move is legal it is not checkmate/stalemate
                        if (isMoveLegal(rank, file, destRank, destFile, piece, true)) {
                            // Return to current turn
                            whiteToMove = initialTurn;
                            return false;
                        }
                    }
                }
            }
        }
    }
    whiteToMove = initialTurn;
    // If no legal moves are found, it is checkmate/stalemate
    return true;
}

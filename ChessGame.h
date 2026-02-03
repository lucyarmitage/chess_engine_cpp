#ifndef CHESSGAME_H
#define CHESSGAME_H

#include "Pieces.h" 
#include <string>  
using namespace std;

class ChessGame {

    public:

            /* Default constructor for ChessGame class*/
            ChessGame();

            /* Retrieves piece at specified square */
            Piece* getPiece(int rank, int file) const;

            /*  Loads chessboard state from a FEN string */
            void loadState(const string fen);

            /* Submits a move for the current player, validates it, and updates the game state */
            void submitMove(const char source[2], const char dest[2]);

            /* Checks whether a move is allowed */
            bool isMoveLegal(int sourceRank, int sourceFile, int destRank, int destFile, Piece* movingPiece, bool suppressOutput, const string dest = "");

            /* Moves a piece from source to destination square */    
            Piece* movePiece(int sourceRank, int sourceFile, int destRank, int destFile);        

            /* Determine's whether player's king is in check */
            bool isKingInCheck(bool isWhite) const;

            /* Determines whether player is in checkmate/stalemate */
            bool isCheckmateOrStalemate(bool isWhite);


    private:
            
            bool whiteToMove;   // Indicates which player's turn it is
            Piece* board[8][8];    // 8x8 grid of pointers to Piece objects 
};

#endif

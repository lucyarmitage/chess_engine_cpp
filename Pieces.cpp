#include "Pieces.h"
#include "ChessGame.h"
#include <iostream>
#include <cmath>
#include <string>

/* Constructs a Piece of a specified colour that has not moved */
Piece::Piece(bool isWhite, string type): isWhite(isWhite), hasMoved(false), type(type) {}


/* Returns whether the piece is white*/
bool Piece::getIsWhite() const {
    return isWhite;
}


/* Returns piece's type */
string Piece::getType() const {
    return type;
}


/* Returns whether piece has been moved from original position */
bool Piece::getHasMoved() const {
    return hasMoved;
}


/* Sets whether the piece has been moved from original position */
void Piece::setHasMoved(bool moved) {
    hasMoved = moved;
}


/* Checks whether straight path between source and destination is clear */
bool Piece::isPathClearStraight(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const {

    // Check for horizontal movement
    if (sourceRank == destRank) {
        // Determine direction of movement along file
        int step = (destFile > sourceFile) ? 1 : -1;
        // If any square between source and destination is occupied, path is not clear
        for (int file = sourceFile + step; file != destFile; file += step) {
            if (game.getPiece(sourceRank, file) != nullptr) {
                return false;
            }
        }
    } 
    // Check for vertical movement 
    else if (sourceFile == destFile) {
        // Determine direction of movement along rank
        int step = (destRank > sourceRank) ? 1 : -1;
        // If any square between source and destiation is occupied, path is not clear
        for (int rank = sourceRank + step; rank != destRank; rank += step) {
            if (game.getPiece(rank, sourceFile) != nullptr) {
                return false;
            }
        }
    }
    return true;
}


/* Checks whether diagonal path between source and destination is clear */
bool Piece::isPathClearDiagonal(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const {

    // // Determine direction of movement for rank and file
    int rankStep = (destRank > sourceRank) ? 1 : -1;
    int fileStep = (destFile > sourceFile) ? 1 : -1;

    // Traverse along diagonal path until reaching the destination
    int rank = sourceRank + rankStep;
    int file = sourceFile + fileStep;
    while (rank != destRank && file != destFile) {
        // If any square is occupied, path is not clear
        if (game.getPiece(rank, file) != nullptr) {
            return false;
        }
        rank += rankStep;
        file += fileStep;
    }
    return true;
}


/* Constructor for King class */
King::King(bool isWhite, string type) : Piece(isWhite, type) {}


/* Checks if moving from source to destination is valid for a King */
bool King::isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const {

    // Check if the move is within one square in any direction
    int rankDiff = abs(destRank - sourceRank);
    int fileDiff = abs(destFile - sourceFile);
    if (rankDiff <= 1 && fileDiff <= 1) {
        return true;
    }

    // Castling
    if (!hasMoved && rankDiff == 0 && abs(destFile - sourceFile) == 2) {
        // Determine location of where involved rook should be
        int rookFile = (destFile > sourceFile) ? 7 : 0;
        Piece* rook = game.getPiece(sourceRank, rookFile);
        //  Checks an unmoved rook is there
        if (rook && rook->getType() == "Rook" && !rook->getHasMoved()) {
            // Checks path between rook and king are clear
            int step = (destFile > sourceFile) ? 1 : -1;
            for (int file = sourceFile + step; file != destFile; file += step) {
                if (game.getPiece(sourceRank, file) != nullptr) {
                    return false; 
                }
            }

            // Check the king is not in check at any of the squares along the path or at destination
            for (int file = sourceFile; file != destFile + step; file += step) {
                if (game.isKingInCheck(isWhite)) {
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}


/* Constructor for Rook class */
Rook::Rook(bool isWhite, string type) : Piece(isWhite, type) {}


/* Checks if moving from source to destination is valid for a Rook */
bool Rook::isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const {

    // Checks move is either horizontal or vertical and that the path is clear 
    if (sourceRank == destRank || sourceFile == destFile) {
        return isPathClearStraight(sourceRank, sourceFile, destRank, destFile, game);
    }
    return false;
}


/* Constructor for Bishop class */
Bishop::Bishop(bool isWhite, string type) : Piece(isWhite, type) {}


/* Checks if moving from source to destination is valid for a Bishop */
bool Bishop::isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const {
    
    // Checks move is diagonal and the path is clear
    if (abs(sourceRank - destRank) == abs(sourceFile - destFile)) {
        return isPathClearDiagonal(sourceRank, sourceFile, destRank, destFile, game);;
    }
    return false;
}


/* Constructor for Queen class */
Queen::Queen(bool isWhite, string type) : Piece(isWhite, type) {}


/* Checks if moving from source to destination is valid for a Queen */
bool Queen::isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const {

    // Checks move is horizontal or vertical and the path is clear 
    if (sourceRank == destRank || sourceFile == destFile) {
        return isPathClearStraight(sourceRank, sourceFile, destRank, destFile, game);
    } 
    // Checks if move is diagonal and the path is clear
    else if (abs(sourceRank - destRank) == abs(sourceFile - destFile)) {
        return isPathClearDiagonal(sourceRank, sourceFile, destRank, destFile, game);
    }
    return false;
}


/* Constructor for Knight class */
Knight::Knight(bool isWhite, string type) : Piece(isWhite, type) {}


/* Checks if moving from source to destination is valid for a Knight */
bool Knight::isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const {

    // Checks if movement is L-shaped
    int horizontal = abs(sourceFile - destFile);
    int vertical = abs(sourceRank - destRank);
    return ((horizontal == 2 && vertical == 1) || (horizontal == 1 && vertical == 2));
}


/* Constructor for Pawn class */
Pawn::Pawn(bool isWhite, string type) : Piece(isWhite, type) {}


/* Checks if moving from source to destination is valid for a Pawn */
bool Pawn::isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const {
    
    // Determine correct direction of movement based on colour
    int direction = isWhite ? -1 : 1; 

    if (destFile == sourceFile) {
        // Single square move forward if no piece there
        if (destRank == sourceRank + direction && game.getPiece(destRank, destFile) == nullptr) {
                return true;
        }
        // Double square move forward if no piece in way and is pawn's first move
        if (destRank == sourceRank + 2*direction && hasMoved == false
            && game.getPiece(destRank, destFile) == nullptr && game.getPiece(sourceRank + direction, sourceFile) == nullptr) {
            return true;
            }
    }

    // Diagonal capture
    if (abs(destFile - sourceFile) == 1 &&
        destRank == sourceRank + direction &&
        game.getPiece(destRank, destFile) != nullptr &&
        game.getPiece(destRank, destFile)->getIsWhite() != isWhite) {
        return true;
    }

    return false;
}

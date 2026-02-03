#include <string>
using namespace std;

#ifndef CHESSBOARD_H
#define CHESSBOARD_H

class ChessGame;

class Piece {
        public:
                /* Constructs a Piece of a specified colour that has not moved */
                Piece(bool isWhite, string type);
 
                // Virtual destructor for the Piece class
                virtual ~Piece() {}

                /* Returns whether the piece is white*/
                bool getIsWhite() const;

                /* Returns piece's type */
                string getType() const;

                /* Returns whether piece has been moved from original position */
                bool getHasMoved() const;

                /* Sets whether the piece has been moved from original position */
                void setHasMoved(bool moved);

                /* Checks if moving from source to destination is valid for piece */
                virtual bool isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const = 0;

                /* Checks whether straight path between source and destination is clear */
                bool isPathClearStraight(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const;

                /* Checks whether diagonal path between source and destination is clear */
                bool isPathClearDiagonal(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const;

        protected:
                bool isWhite;   // Whether piece is white
                bool hasMoved;   // Whether piece has moved 
                string type;     // Type of piece
};


class King : public Piece {
        public:
                /* Constructor for King class */
                King(bool isWhite, string type);

                /* Checks if moving from source to destination is valid for a King */
                bool isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const override;
};


class Rook : public Piece {
        public:
                /* Constructor for Rook class */
                Rook(bool isWhite, string type);

                /* Checks if moving from source to destination is valid for a Rook */
                bool isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const override;
};


class Bishop : public Piece {
        public:
                /* Constructor for Bishop class */
                Bishop(bool isWhite, string type);

                /* Checks if moving from source to destination is valid for a Bishop */
                bool isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const override;
};


class Queen : public Piece {
        public:
                /* Constructor for Queen class */
                Queen(bool isWhite, string type);

                /* Checks if moving from source to destination is valid for a Queen */
                bool isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const override;
};


class Knight : public Piece {
        public:
                /* Constructor for Knight class */
                Knight(bool isWhite, string type);

                /* Checks if moving from source to destination is valid for a Knight */
                bool isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const override;
};


class Pawn : public Piece {
        public:
                /* Constructor for Pawn class */
                Pawn(bool isWhite, string type);

                /* Checks if moving from source to destination is valid for a Pawn */
                bool isValidMove(int sourceRank, int sourceFile, int destRank, int destFile, const ChessGame& game) const override;
                
        private:
};

#endif

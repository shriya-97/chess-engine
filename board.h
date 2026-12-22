#pragma once
#include<vector>
#include<string>

 enum Color {
        WHITE,
        BLACK
    }; 

    enum PieceType {
        NONE,
        PAWN,
        KNIGHT,
        BISHOP,
        ROOK,
        QUEEN,
        KING
    };  

    struct Piece {
        Color color;
        PieceType type; 
    };
    
    struct Move {
        int fromRow;
        int fromCol;
        int toRow;
        int toCol;
        PieceType promotion = NONE;
    }; 

    struct Square {
        int row;
        int col;
    };

    class Board {  
        private: 
        Piece grid[8][8];
        Color sideToMove; 
        bool attacks(int fromRow,int fromCol,int toRow,int toCol)const;
        bool isPseudoLegal(const Move& m)const;
        int halfMoveClock;

        int epRow,epCol;
        bool whiteKingSide;
        bool whiteQueenSide;
        bool blackKingSide;
        bool blackQueenSide;

        public:
        Board();
        Piece pieceAt(int row,int col)const;
        void setPiece(int row,int col,Piece piece);
        void setupStartPosition();
        void makeMove(Move m);
        Color getSideToMove() const;
        bool isSquareAttacked(int row,int col,Color byColor)const;
        Square findKing(Color color) const;
        bool isInCheck(Color color)const;
        bool isLegal(const Move& move)const;
        int countLegalMoves(Color color)const;
        std::vector<Move> legalMoves() const;
        std::string positionKey() const;
        int getHalfMoveClock() const;
        bool isInsufficientMaterial() const;
    }; 
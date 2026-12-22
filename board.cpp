#include"board.h"
#include<cstdlib>
#include<iostream> 
#include<cassert> 

Board::Board() {
        for(int i = 0;i < 8;i++) {
             for(int j = 0;j < 8;j++){
                grid[i][j] = {WHITE,NONE};
            } 
            sideToMove = WHITE;
        } 
        epRow = -1;
        epCol = -1;
        whiteKingSide = true;
        whiteQueenSide = true;
        blackKingSide = true;
        blackQueenSide = true;
}

Piece Board::pieceAt(int row, int col)const {
            return grid[row][col];
        } 
void Board::setPiece(int row, int col, Piece piece) {
            grid[row][col] = piece;
        }  

void Board::setupStartPosition() {
    halfMoveClock = 0;
            PieceType backRank[8] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};

            for(int i = 0;i < 8;i++) {
                grid[0][i] = {WHITE,backRank[i]};
                grid[1][i] = {WHITE,PAWN}; 
                grid[2][i] = {WHITE,NONE};
                grid[3][i] = {WHITE,NONE};
                grid[4][i] = {WHITE,NONE};
                grid[5][i] = {WHITE,NONE};
                grid[6][i] = {BLACK,PAWN};
                grid[7][i] = {BLACK,backRank[i]};
            } 

            sideToMove = WHITE;
            epRow = -1;
            epCol = -1;
            whiteKingSide = true;
            whiteQueenSide = true;
            blackKingSide = true;
            blackQueenSide = true;
        }  

void Board::makeMove (Move m) {
        assert(m.fromRow >= 0 && m.fromRow < 8 && m.fromCol >= 0 && m.fromCol < 8 &&
       m.toRow >= 0 && m.toRow < 8 && m.toCol >= 0 && m.toCol < 8);

            Piece piece = pieceAt(m.fromRow, m.fromCol);

            if(piece.type == PAWN || pieceAt(m.toRow,m.toCol).type != NONE){
               halfMoveClock = 0;
            } else {
                halfMoveClock++;
            } 

            bool isEnPassant = (piece.type == PAWN && pieceAt(m.toRow,m.toCol).type == NONE && m.fromCol != m.toCol);
            bool isCastling = (piece.type == KING && abs(m.toCol - m.fromCol) == 2);

            setPiece(m.toRow, m.toCol, piece);
            setPiece(m.fromRow, m.fromCol, {WHITE,NONE});
            sideToMove = (sideToMove == WHITE) ? BLACK : WHITE;
            if(m.promotion != NONE) {
                setPiece(m.toRow,m.toCol,{piece.color,m.promotion});
            } 
           
            if(isEnPassant) {
                setPiece(m.fromRow,m.toCol,{WHITE,NONE});
            }   

            if(isCastling){
                if(m.toCol > m.fromCol){
                    setPiece(m.fromRow,5,{piece.color,ROOK});
                    setPiece(m.fromRow,6,{piece.color,KING});
                    setPiece(m.fromRow,4,{WHITE,NONE});
                    setPiece(m.fromRow,7,{WHITE,NONE});
                } else {
                    setPiece(m.fromRow,3,{piece.color,ROOK});
                    setPiece(m.fromRow,2,{piece.color,KING});
                    setPiece(m.fromRow,4,{WHITE,NONE});
                    setPiece(m.fromRow,0,{WHITE,NONE});
                }
            }

             epRow = -1;
             epCol = -1;
            if(piece.type == PAWN && abs(m.toRow - m.fromRow) == 2) {
                epRow = (m.fromRow + m.toRow) / 2;
                epCol = m.fromCol;
            } 

            if(piece.type == KING) {
                if(piece.color == WHITE){
                    whiteKingSide = false;
                    whiteQueenSide = false;
                } else {
                    blackKingSide = false;
                    blackQueenSide = false;
                }
            } 

            if((m.fromRow == 0 && m.fromCol == 0) || (m.toRow == 0 && m.toCol == 0)){
                whiteQueenSide = false;
            } 
            if((m.fromRow == 0 && m.fromCol == 7) || (m.toRow == 0 && m.toCol == 7)){
                whiteKingSide = false;
            } 
            if((m.fromRow == 7 && m.fromCol == 0) || (m.toRow == 7 && m.toCol == 0)){
                blackQueenSide = false;
            } 
            if((m.fromRow == 7 && m.fromCol == 7) || (m.toRow == 7 && m.toCol == 7)){
                blackKingSide = false;
            } 
            


         }  

bool Board::isPseudoLegal(const Move& m)const {
           Piece startSquare = pieceAt(m.fromRow, m.fromCol);
           if(startSquare.type == NONE) {
            return false;
           } 
           if(startSquare.color != sideToMove) {
            return false;
           } 
           Piece targetSquare = pieceAt(m.toRow, m.toCol);
           if(targetSquare.type != NONE && targetSquare.color == startSquare.color) {
            return false;
           } 
           if(m.fromRow == m.toRow && m.fromCol == m.toCol) {
            return false;
           }  

           int rowDiff = m.toRow - m.fromRow;
           int colDiff = m.toCol - m.fromCol;

           if(startSquare.type == PAWN) {
            bool allowed = false;
            if(startSquare.color == WHITE) {
                if(rowDiff == 1 && colDiff == 0 && targetSquare.type == NONE) {
                    allowed = true;
                } else if(rowDiff == 2 && colDiff == 0 && m.fromRow == 1 && targetSquare.type == NONE && pieceAt(m.fromRow + 1, m.fromCol).type == NONE) {
                    allowed = true;
                } else if(rowDiff == 1 && abs(colDiff) == 1 && ((targetSquare.type != NONE && targetSquare.color == BLACK) || (m.toRow == epRow && m.toCol == epCol))) {
                    allowed = true;
                } else {
                    return false;
                } 
            } else {
                if(rowDiff == -1 && colDiff == 0 && targetSquare.type == NONE) {
                    allowed = true;
                } else if(rowDiff == -2 && colDiff == 0 && m.fromRow == 6 && targetSquare.type == NONE && pieceAt(m.fromRow - 1,m.fromCol).type == NONE) {
                    allowed = true;
                } else if(rowDiff == -1 && abs(colDiff) == 1 && ((targetSquare.type != NONE && targetSquare.color == WHITE) || (m.toRow == epRow && m.toCol == epCol))) {
                    allowed = true;
                } else {
                    return false;
                } 
            } 
            if(!allowed) return false;
           

            if(m.toRow == 0 || m.toRow == 7) {
                if(m.promotion == NONE) {
                    return false;
                } 
            } else {
                if(m.promotion != NONE) {
                    return false;
                } 
            } 
             return true;
           }  

           if(startSquare.type == KING && rowDiff == 0 && abs(colDiff) == 2){
            Color enemy = (startSquare.color == WHITE) ? BLACK : WHITE;
            int row = m.fromRow;

            if(colDiff > 0){
                bool hasRight = (startSquare.color == WHITE) ? whiteKingSide : blackKingSide;
                if(!hasRight) return false;
                if(pieceAt(row,5).type != NONE) return false;
                if(pieceAt(row,6).type != NONE) return false;
                if(isInCheck(startSquare.color)) return false;
                if(isSquareAttacked(row,5,enemy)) return false;
            } 
            if(colDiff < 0) {
                bool hasRight = (startSquare.color == WHITE) ? whiteQueenSide : blackQueenSide;
                if(!hasRight) return false;
                if(pieceAt(row,2).type != NONE) return false;
                if(pieceAt(row,3).type != NONE) return false;
                if(isInCheck(startSquare.color)) return false;
                if(isSquareAttacked(row,3,enemy)) return false;
            } 
            return true;
           }

           
           return attacks(m.fromRow, m.fromCol, m.toRow, m.toCol); 
        } 

Color Board::getSideToMove() const {
            return sideToMove;
        }  

bool Board::attacks(int fromRow,int fromCol,int toRow,int toCol)const {
    Piece piece = pieceAt(fromRow,fromCol);
    int rowDiff = toRow - fromRow;
    int colDiff = toCol - fromCol;

    if(piece.type == NONE) {
        return false;
    } 

    if(fromRow == toRow && fromCol == toCol) {
        return false;
    } 

    if(piece.type == KNIGHT) {
        if((abs(rowDiff) == 2 && abs(colDiff) == 1) || (abs(rowDiff) == 1 && abs(colDiff) == 2)) {
            return true;
        } else {
            return false;
        } 
    } 

    if(piece.type == ROOK) {
        if(rowDiff == 0 || colDiff == 0) {
            int stepRow = (rowDiff == 0) ? 0 : (rowDiff > 0) ? 1 : -1;
            int stepCol = (colDiff == 0) ? 0 : (colDiff > 0) ? 1 : -1;
            int r = fromRow + stepRow;
            int c = fromCol + stepCol;
            while(r != toRow || c != toCol) {
                if(pieceAt(r,c).type != NONE) {
                    return false;
                } else {
                    r += stepRow;
                    c += stepCol;
                } 
            } 
            return true;
        }
    } 

    if(piece.type == BISHOP) {
        if(abs(rowDiff) == abs(colDiff)) {
            int stepRow = (rowDiff > 0) ? 1 : -1;
            int stepCol = (colDiff > 0) ? 1 : -1;
            int r = fromRow + stepRow;
            int c = fromCol + stepCol;
            while(r != toRow || c != toCol) {
                if(pieceAt(r,c).type != NONE) {
                    return false;
                } else {
                    r += stepRow;
                    c += stepCol;
                } 
            } 
            return true;
        }
    } 

    if(piece.type == QUEEN) {
        if(rowDiff == 0 || colDiff == 0 || abs(rowDiff) == abs(colDiff)) {
            int stepRow = (rowDiff == 0) ? 0 : (rowDiff > 0) ? 1 : -1;
            int stepCol = (colDiff == 0) ? 0 : (colDiff > 0) ? 1 : -1;
            int r = fromRow + stepRow;
            int c = fromCol + stepCol;
            while(r != toRow || c != toCol) {
                if(pieceAt(r,c).type != NONE) {
                    return false;
                } else {
                    r += stepRow;
                    c += stepCol;
                } 
            } 
            return true;
        }
    } 

    if(piece.type == KING) {
        if(abs(rowDiff) <= 1 && abs(colDiff) <= 1) {
            return true;
        } else {
            return false;
        } 
    } 

    if(piece.type == PAWN) {
        if(piece.color == WHITE) {
            if(rowDiff == 1 && abs(colDiff) == 1) {
                return true;
            } else {
                return false;
            } 
        } else {
            if(rowDiff == -1 && abs(colDiff) == 1) {
                return true;
            } else {
                return false;
            } 
        } 
    }
    return false;
} 

bool Board::isSquareAttacked(int row,int col,Color byColor)const {
    int r = 0;
    int c = 0;
    for(r = 0;r < 8;r++) {
        for(c = 0;c < 8;c++) {
           Piece piece = pieceAt(r,c);
            if(piece.type != NONE && piece.color == byColor) {
                if(attacks(r,c,row,col)){
                    return true;
                }
            }
        }
    }
    return false;
}

Square Board::findKing(Color color)const {
    for(int r = 0;r < 8;r++) {
        for(int c = 0;c < 8;c++) {
            Piece piece = pieceAt(r,c);
            if(piece.type == KING && piece.color == color) {
                return {r,c};
            }
        }
    }
    return {-1,-1};
} 

bool Board::isInCheck(Color color)const {
    Square kingSquare = findKing(color);
    if(kingSquare.row < 0) return false;
    Color opponentColor = (color == WHITE) ? BLACK : WHITE;
    return isSquareAttacked(kingSquare.row, kingSquare.col, opponentColor);
} 

bool Board::isLegal(const Move& move)const {
    if(!isPseudoLegal(move)) {
        return false;
    } 

    Color mover = pieceAt(move.fromRow,move.fromCol).color;
    Board tempBoard = *this;
    tempBoard.makeMove(move);
    if(tempBoard.isInCheck(mover)) {
        return false;
    }

    return true;
}   

int Board::countLegalMoves(Color color)const {
    int count = 0;
    for(int fromRow = 0;fromRow < 8;fromRow++) {
        for(int fromCol = 0;fromCol < 8;fromCol++) {
            Piece piece = pieceAt(fromRow,fromCol);
            if(piece.type == NONE || piece.color != color) {
                continue;
            } 
            for(int toRow = 0;toRow < 8;toRow++) {
                for(int toCol = 0;toCol < 8;toCol++) {
                    Move move = {fromRow,fromCol,toRow,toCol};
                    if(isLegal(move)) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}

std::vector<Move> Board::legalMoves() const {
       std::vector<Move> moves;
       PieceType promos[4] = {QUEEN,ROOK,KNIGHT,BISHOP};
       for(int fromRow = 0;fromRow < 8;fromRow++) {
        for(int fromCol = 0;fromCol < 8;fromCol++) {
            Piece piece = pieceAt(fromRow,fromCol);
            if(piece.type == NONE || piece.color != sideToMove) {
                continue;
            } 
            for(int toRow = 0;toRow < 8;toRow++) {
                for(int toCol = 0;toCol < 8;toCol++) {
                   bool isPromotion = (piece.type == PAWN && (toRow == 0 || toRow == 7));
                   if(isPromotion){
                     for(PieceType p : promos){
                        Move move = {fromRow,fromCol,toRow,toCol,p};
                        if(isLegal(move)) {
                            moves.push_back(move);
                        }
                     }
                   } else {
                    Move move = {fromRow,fromCol,toRow,toCol,NONE};
                    if(isLegal(move)){
                       moves.push_back(move);
                    }                
                   }
                }
            }
        }
    }
    return moves;
} 

std::string Board::positionKey() const {
    std::string key = "";
    for(int i = 0;i < 8;i++){
        for(int j = 0;j < 8;j++){
           Piece p = pieceAt(i,j);
           if(p.type == NONE) key += '.';
           if(p.type == QUEEN && p.color == WHITE) key += 'Q';
           if(p.type == QUEEN && p.color == BLACK) key += 'q';
           if(p.type == KING && p.color == WHITE) key += 'K';
           if(p.type == KING && p.color == BLACK) key += 'k';
           if(p.type == ROOK && p.color == WHITE) key += 'R';
           if(p.type == ROOK && p.color == BLACK) key += 'r';
           if(p.type == KNIGHT && p.color == WHITE) key += 'N';
           if(p.type == KNIGHT && p.color == BLACK) key += 'n';
           if(p.type == BISHOP && p.color == WHITE) key += 'B';
           if(p.type == BISHOP && p.color == BLACK) key += 'b';
           if(p.type == PAWN && p.color == WHITE) key += 'P';
           if(p.type == PAWN && p.color == BLACK) key += 'p'; 
        }
    } 
    if(sideToMove == WHITE) key += 'w';
    else {
        key += 'b';
    } 

    if(whiteQueenSide){ key += '1';}
    else {
        key += '0';
    } 
    if(blackQueenSide){ key += '1';}
    else {
        key += '0';
    } 
    if(whiteKingSide){ key += '1';}
    else {
        key += '0';
    } 
    if(blackKingSide){ key += '1';}
    else {
        key += '0';
    } 
    key += std::to_string(epRow);
    key += std::to_string(epCol);
    return key;
} 

int Board::getHalfMoveClock() const {
    return halfMoveClock;
} 

bool Board::isInsufficientMaterial() const {
    int knightCount = 0,darkBishopCount = 0,lightBishopCount = 0;
    for(int i = 0;i < 8;i++){
        for(int j = 0;j < 8;j++){
            Piece p = pieceAt(i,j);
            if(p.type == PAWN || p.type == ROOK || p.type == QUEEN){
                return false;
            } 
            if(p.type == KNIGHT){
                knightCount++;
            } 
            if(p.type == BISHOP){
                if((i + j) % 2 == 0) { darkBishopCount++; }
                else {
                    lightBishopCount++;
                }
            } 
             
        } 
    }  
    if(knightCount + lightBishopCount + darkBishopCount <= 1){
        return true;
    } 
    if(knightCount == 0 && (lightBishopCount == 0 || darkBishopCount == 0)){
        return true;
    }
    return false;
}

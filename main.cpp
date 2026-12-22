#include<iostream>
#include<string>
#include"board.h"
#include"engine.h"
#include<vector>

    void printBoard(const Board& board) {
        for(int i = 7;i >= 0;i--) {
            std::cout<<i + 1<<" ";
            for(int j = 0;j < 8;j++){
              Piece piece = board.pieceAt(i,j);
              char symbol = '.'; 

              switch(piece.type) {
                case PAWN: symbol = piece.color == WHITE ? 'P' : 'p'; break;
                case KNIGHT: symbol = piece.color == WHITE ? 'N' : 'n'; break;
                case BISHOP: symbol = piece.color == WHITE ? 'B' : 'b'; break;
                case ROOK: symbol = piece.color == WHITE ? 'R' : 'r'; break;
                case QUEEN: symbol = piece.color == WHITE ? 'Q' : 'q'; break;
                case KING: symbol = piece.color == WHITE ? 'K' : 'k'; break;
                case NONE: symbol = '.'; break;
              }
              std::cout<<symbol<<' ';
            } 
            std::cout<<"\n";
        } 
        std::cout<<"  ";
        for(int j = 0;j < 8;j++) {
            std::cout<<static_cast<char>('a' + j) << ' ';
        }
        std::cout<<"\n";

    } 

    bool parseMove(const std::string& text, Move& out) {
        if(text.length() != 4 && text.length() != 5) {
            return false;
        } 
        out.fromCol = text[0] - 'a';
        out.fromRow = text[1] - '1';
        out.toCol = text[2] - 'a';
        out.toRow = text[3] - '1';
        for(int i = 0;i < 4;i++) {
            if(i == 0 || i == 2) {
                if(text[i] < 'a' || text[i] > 'h') {
                    return false;
                }
            } else {
                if(text[i] < '1' || text[i] > '8') {
                    return false;
                }
            } 
        }  

        if(text.length() == 5) {
            char promotionChar = text[4];
            switch(promotionChar) {
                case 'q': out.promotion = QUEEN; break;
                case 'r': out.promotion = ROOK; break;
                case 'b': out.promotion = BISHOP; break;
                case 'n': out.promotion = KNIGHT; break;
                default: return false;
            } 
        } else {
            out.promotion = NONE;
        }
        return true; 
    } 

    long long perft(const Board& board, int depth){
        if(depth == 0) return 1;
        long long total = 0;
        for(Move move : board.legalMoves()){
            Board temp = board;
            temp.makeMove(move);
            total += perft(temp,depth - 1);
        }
        return total;
    }

    std::string moveToString(const Move& m){
         std::string s;
         s += char('a' + m.fromCol);
         s += char('1' + m.fromRow);
         s += char('a' + m.toCol);
         s += char('1' + m.toRow);

         if(m.promotion == QUEEN) s += 'q';
         if(m.promotion == ROOK) s += 'r';
         if(m.promotion == KNIGHT) s += 'n';
         if(m.promotion == BISHOP) s += 'b';

         return s;
    }

int main() {
    std::cout<<"Chess engine starting\n";
  Board board; 
   board.setupStartPosition(); 
  
  const bool computerPlays = true; 

  std::vector<std::string> history;
  history.push_back(board.positionKey());
   while(true) { 
    printBoard(board); 
    if (board.isInCheck(board.getSideToMove())) {
    std::cout << "Check!\n";
} 
    if(board.getSideToMove() == WHITE) {
        std::cout<<"White to move: "<<"\n";
    }
        else {
            std::cout<<"Black to move: "<<"\n";
        } 

    if (board.countLegalMoves(board.getSideToMove()) == 0){
         if(board.isInCheck(board.getSideToMove())) {
            std::cout<<"Checkmate!"<<"\n";
            std::cout<<(board.getSideToMove() == WHITE ? "Black wins!" : "White wins!")<<"\n";
            break;
         } else {
            std::cout<<"Stalemate!"<<"\n";
            break;
         }
    }   

    int count = 0;
    for(std::string key : history){
        if(key == board.positionKey()){
            count++;
        } 
        if(count >= 3){
            std::cout<<"Draw by threefold repitition"<<"\n";
            break;
        }
    }  

    if(board.getHalfMoveClock() >= 100){
        std::cout<<"Its a draw by fifty-move rule"<<"\n";
    } 

    if(board.isInsufficientMaterial()){
        std::cout<<"Its a draw by insufficient material"<<"\n";
    }

    if(computerPlays == true && board.getSideToMove() == BLACK){ 
    Move m = bestMove(board,4);
    std::cout<<"Computer plays : "<<moveToString(m)<<"\n";
    board.makeMove(m);
    history.push_back(board.positionKey());
    continue;
    } 

    std::string input;
    std::getline(std::cin,input);
    Move move; 
    if(input == "exit") {
        break;
    }
    if(!parseMove(input,move)) {
        std::cout<<"Invalid input.Try again.\n";
        continue;
    } 
        
    
    if(!board.isLegal(move)) {
        std::cout<<"That move is not allowed.\n";
        continue;
    } 
    board.makeMove(move);
    history.push_back(board.positionKey());
   }  
   return 0;
}
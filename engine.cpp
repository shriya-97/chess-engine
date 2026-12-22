#include"board.h"
#include"engine.h"
#include<algorithm>
#include<random> 

const int MATE = 100000; 

std::vector<std::vector<int>> knightTable; 
std::vector<std::vector<int>> pawnTable;

void initializeTables() {
    knightTable.assign(8, std::vector<int>(8,0));
    pawnTable.assign(8, std::vector<int>(8,0));

    for(int i = 0;i < 8;i++){
        for(int j = 0;j < 8;j++){
           if((i == 0 && j == 0) || (i == 0 && j == 7) || (i == 7 && j == 0) || (i == 7 && j == 7)){
            knightTable[i][j] = -30;
           } 
           else if(i == 0 || i == 7 || j == 0 || j == 7){
            knightTable[i][j] = -10;
           } 
           else if((i == 3 && j == 3) || (i == 3 && j == 4) || (i == 4 && j == 3) || (i == 4 && j == 4)){
            knightTable[i][j] = 20;
           } 
           if(i <= 1){
            pawnTable[i][j] = 0;
           } else {
            pawnTable[i][j] = (i - 1) * 5;
           }
        }
    }
}
int evaluate(const Board& board) {
  const  int value[7] = {0,100,300,300,500,900,0};
  int score = 0;
  int tableRow = 0;

  for(int i = 0;i < 8;i++){
    for(int j = 0;j < 8;j++){
        Piece piece = board.pieceAt(i,j);
        if(piece.type == NONE) continue;
        if(piece.color == WHITE){
            tableRow = i;
        } else {
            tableRow = 7 - i;
        } 
        int bonus = 0;
        if(piece.type == KNIGHT){
            bonus = knightTable[tableRow][j];
        } 
        if(piece.type == PAWN){
            bonus = pawnTable[tableRow][j];
        } 
        if(piece.color == WHITE){
            score += value[piece.type] + bonus;
        } else {
            score -= value[piece.type] + bonus;
        }
    }
  } 
  return score;
} 

int minimax(const Board& board, int depth,int alpha,int beta) {
    std::vector<Move> moves = board.legalMoves();
    int score = 0;

    if(moves.empty()) {
        Color side = board.getSideToMove();
        if(board.isInCheck(side)){
            return (side == WHITE) ? -(MATE + depth) : +(MATE + depth);
        }
        return 0;
    } 

    if(depth == 0) return evaluate(board);

    if(board.getSideToMove() == WHITE){
       int best = -1000000;
       for(Move move : moves){
        Board temp = board;
        temp.makeMove(move);
        score = minimax(temp,depth - 1,alpha,beta);
        best = std::max(best,score);
        alpha = std::max(alpha,best);
        if(alpha >= beta) break;
       }  
       return best;
    } else {
        int best = 1000000;
        for(Move move : moves){
        Board temp = board;
        temp.makeMove(move);
        score = minimax(temp,depth - 1,alpha,beta);
        best = std::min(best,score);
        beta = std::min(beta,best);
        if(alpha >= beta) break;
        } 
        return best;
    }

} 

Move bestMove(const Board& board,int depth){
    initializeTables();
    std::vector<Move> moves = board.legalMoves();
    static std::mt19937 rng(std::random_device{}());
std::shuffle(moves.begin(), moves.end(), rng);

    Move best = moves[0];
    int bestScore = (board.getSideToMove() == WHITE) ? -1000000 : +1000000;

    for(Move move : moves){
        Board temp = board;
        temp.makeMove(move);
        int score = minimax(temp,depth - 1,-1000000,1000000);
        if(board.getSideToMove() == WHITE && score > bestScore){
            best = move;
            bestScore = score;
        } 
        if(board.getSideToMove() == BLACK && score < bestScore){
            best = move;
            bestScore = score; 
        }
    } 
    return best;
}
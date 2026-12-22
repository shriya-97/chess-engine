#pragma once
#include"board.h"

int evaluate(const Board& board);
int minimax(const Board& board,int depth,int alpha,int beta);
Move bestMove(const Board& board,int depth);

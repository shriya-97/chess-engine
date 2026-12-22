#include <SFML/Graphics.hpp>
#include "board.h"
#include<iostream>
#include"engine.h"

const int SQ = 80; 

std::string gameResult(const Board& board,const std::vector<std::string>& history){
    std::vector<Move> moves = board.legalMoves();
    if(!moves.empty()) return "";
    Color side = board.getSideToMove();
    if(board.isInCheck(side)){
        return (side == WHITE) ? "Checkmate : Black Wins!" : "Checkmate : White wins!";
    } 
    return "Stalemate - Draw"; 

    int count = 0;
    for(std::string key : history){
        if(key == board.positionKey()){ count++; }
        if(count >= 3){
            return "Draw by threefold repitition";
        }
    } 

    if(board.getHalfMoveClock() >= 100){
        return "Draw by fifty-move rule";
    } 
    if(board.isInsufficientMaterial()){
        return "Draw by insufficient material";
    } 
    return "";
}

int main() {
    sf::RenderWindow window(sf::VideoMode(8 * SQ, 8 * SQ), "Chess");

    Board board;
    board.setupStartPosition();

    sf::Font font;
    if(!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")){
        return 1;
    } 
    sf::Uint32 glyph[7] = {0,0x265F,0x265E,0x265D,0x265C,0x265B,0x265A};

    int selRow = -1,selCol = -1;
    std::vector<Move> targets; 

    std::string result; 
    const bool computerPlays = true; 

    std::vector<std::string> history;
    history.push_back(board.positionKey());

    Move pendingMove;
    bool waitingForPromotion = false;
   
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if(event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left){
                int x = event.mouseButton.x;
                int y = event.mouseButton.y;
                int col = x / SQ;
                int row = 7 - (y / SQ);
                std::cout<<char('a' + col)<<"\n";
                std::cout<<char('1' + row)<<"\n";
                Piece piece = board.pieceAt(row,col);
           if(selRow == -1){
            if(piece.type != NONE && piece.color == board.getSideToMove()){
                selRow = row;
                selCol = col; 
                targets.clear();
                for(Move move : board.legalMoves()){
                    if(move.fromRow == selRow && move.fromCol == selCol){
                        targets.push_back(move);
                    }
                }
            }
           } else {
             if(piece.type != NONE && piece.color == board.getSideToMove()){
                selRow = row;
                selCol = col;
                targets.clear();
                for(Move move : board.legalMoves()){
                    if(move.fromRow == selRow && move.fromCol == selCol){
                        targets.push_back(move);
                    }
                }
             } else {
                Move m = {selRow,selCol,row,col,NONE};
                Piece mover = board.pieceAt(selRow,selCol);
                if(mover.type == PAWN && (row == 0 || row == 7) && board.isLegal(m)){
                    pendingMove = m;
                    waitingForPromotion = true;
                }  else if(board.isLegal(m)){
                    board.makeMove(m); 
                    history.push_back(board.positionKey());
                    result = gameResult(board,history);
                }
                selRow = -1;
                selCol = -1;
                targets.clear();
             }
            }
            }  
            
            if(event.type == sf::Event::KeyPressed && waitingForPromotion == true){
                if(event.key.code == sf::Keyboard::Q){
                   pendingMove.promotion = QUEEN;
                } 
                if(event.key.code == sf::Keyboard::R){
                    pendingMove.promotion = ROOK;
                } 
                if(event.key.code == sf::Keyboard::B){
                    pendingMove.promotion = BISHOP;
                } 
                if(event.key.code == sf::Keyboard::N){
                    pendingMove.promotion = KNIGHT;
                } 
                if(pendingMove.promotion != NONE){
                    board.makeMove(pendingMove);
                    history.push_back(board.positionKey());
                    result = gameResult(board,history);
                    waitingForPromotion = false;
                }
            }
            else if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R){
                waitingForPromotion = false;
                board.setupStartPosition();
                history.clear();
                history.push_back(board.positionKey());
                targets.clear();
                result = "";
            } 
        }

        window.clear();
        for(int i = 0;i < 8;i++) {
            for(int j = 0;j < 8;j++){
                sf::RectangleShape sq(sf::Vector2f(SQ,SQ));
                sq.setPosition(j * SQ,(7 - i) * SQ);
                if((i + j) % 2 == 0){ 
                sq.setFillColor(sf::Color(181,136,99));
                } else {
                    sq.setFillColor(sf::Color(240,217,181));
                } 
                window.draw(sq);
            }
        } 

        if(selRow != -1){
            sf::RectangleShape hl(sf::Vector2f(SQ,SQ));
            hl.setPosition(selCol * SQ, (7 - selRow) * SQ);
            hl.setFillColor(sf::Color(0,0,0,60));
            window.draw(hl);
        } 
        
        for(Move move : targets){
            sf::CircleShape dot(SQ / 6);
            dot.setOrigin(dot.getRadius(),dot.getRadius());
            dot.setPosition(move.toCol * SQ + SQ / 2,(7 - move.toRow) * SQ + SQ / 2);
            dot.setFillColor(sf::Color(0,0,0,70));
            window.draw(dot);
        }
        for(int i = 0;i < 8;i++){
            for(int j = 0;j < 8;j++){
                Piece p = board.pieceAt(i,j);
                if(p.type == NONE) continue;
                sf::Text(text);
                text.setFont(font);
                text.setCharacterSize(SQ * 9 / 10);
                text.setString(sf::String(glyph[p.type]));
                if(p.color == WHITE){
                    text.setFillColor(sf::Color::White);
                    text.setOutlineColor(sf::Color::Black);
                    text.setOutlineThickness(2);
                } else {
                    text.setFillColor(sf::Color::Black);
                } 
                sf::FloatRect b = text.getLocalBounds();
                text.setOrigin(b.left + b.width/2,b.top + b.height/2);
                text.setPosition(j * SQ + SQ/2,(7 - i) * SQ + SQ/2);
                window.draw(text);
            }    
        } 

        if(!result.empty()){
            sf::RectangleShape overlay(sf::Vector2f(8 * SQ,8 * SQ));
            overlay.setFillColor(sf::Color(0,0,0,150));
            window.draw(overlay);
            sf::Text msg;
            msg.setFont(font);
            msg.setString(result);
            msg.setCharacterSize(40);
            msg.setFillColor(sf::Color::White);
            sf::FloatRect b = msg.getLocalBounds();
            msg.setOrigin(b.left + + b.width / 2,b.top + b.height / 2);
            msg.setPosition(4 * SQ,4 * SQ);
            window.draw(msg);
        }

        window.display(); 

        if(computerPlays && result.empty() && board.getSideToMove() == BLACK){
            std::vector<Move> moves = board.legalMoves();
            if(!moves.empty()){
                Move m = bestMove(board,3);
                board.makeMove(m);
                history.push_back(board.positionKey());
                result = gameResult(board,history);
            }
        }
    }
    return 0;
}
#ifndef SCHACH_H
#define SCHACH_H

#include <string>
#include <vector>

using namespace std;

typedef struct 
{
    string name;
    string color;
} figur;

struct SPIELZUG_STATUS {
    vector<vector<figur>> schachbrett;
    int spielzug_rueckmeldung;
};

class ChessPiece;

class ChessBoard {
private:
    vector<vector<ChessPiece*>> board;

public:
    ChessBoard();

    vector<vector<ChessPiece*>> getBoard();

    ~ChessBoard();

    void initializeBoard();

    void printBoard() const;

    bool isKingInCheck(string color);

    vector<vector<figur>> build_register(vector<vector<ChessPiece*>> board);

    bool deathfigur(vector<vector<ChessPiece*>> board, ChessPiece* dest);

    bool simulateMoveAndCheck(string start, string end, string color);

    int movePiece(string start, string end);
};

#endif
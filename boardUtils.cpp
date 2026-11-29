#include "typedefs.h"
#include <cstring>
void mutateBoard(piece board[8][8], pieceMove m) {
    board[m.destY][m.destX].type = board[m.originY][m.originX].type;
    board[m.destY][m.destX].color = board[m.originY][m.originX].color;
    board[m.originY][m.originX].type = pieceTypes.empty;
    board[m.originY][m.originX].color = 2;
    if((m.destY == 0 || m.destY == 7) && board[m.destY][m.destX].type == pieceTypes.pawn)
        board[m.destY][m.destX].type = pieceTypes.queen;
}
void defaultBoard(piece board[8][8]) { //resets the board back to the starting position
    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            if(i == 0) {
                if(j == 0 || j == 7) {
                    board[i][j].type = pieceTypes.rook;
                    board[i][j].color = 0;
                }
                if(j == 1 || j == 6) {
                    board[i][j].color = 0;
                    board[i][j].type = pieceTypes.knight;;
                }
                if(j == 2 || j == 5) {
                    board[i][j].type = pieceTypes.bishop;
                    board[i][j].color = 0;
                }
                if(j == 3) {
                    piece* queen = new piece();
                    board[i][j].type = pieceTypes.queen;
                    board[i][j].color = 0;
                }
                if(j == 4) {
                    board[i][j].type = pieceTypes.king;
                    board[i][j].color = 0;
                }
            }
            if(i == 1) {
                board[i][j].type = pieceTypes.pawn;
                board[i][j].color = 0;
            }
            if(i>1 && i < 6) {
                board[i][j].type = pieceTypes.empty;
                board[i][j].color = 2;
            }
            if(i == 7) {
                if(j == 0 || j == 7) {
                    board[i][j].type = pieceTypes.rook;
                    board[i][j].color = 1;
                }
                if(j == 1 || j == 6) {
                    board[i][j].type = pieceTypes.knight;
                    board[i][j].color = 1;
                }
                if(j == 2 || j == 5) {
                    board[i][j].type = pieceTypes.bishop;
                    board[i][j].color = 1;
                }
                if(j == 3) {
                    board[i][j].type = pieceTypes.queen;
                    board[i][j].color = 1;
                }
                if(j == 4) {
                    board[i][j].type = pieceTypes.king;
                    board[i][j].color = 1;
                }
            }
            if(i == 6) {
                board[i][j].type = pieceTypes.pawn;
                    board[i][j].color = 1;
            }
        }
    }
}
void printBoard(piece board[8][8]) {
    string pieceNames[8] = {" ", "\u2659", "\u2658", "\u2657", "\u2656", "\u2655", "\u2654", " "};
    for(int i = 0; i < 8; i++) {
            for(int j = 0; j < 8; j++) {
                cerr << ((i+j)%2 == 0 ? "\x1b[107m" : "\x1b[100m" ); //background color for the squares.
                cerr << (board[i][j].color == 0 ? "\x1b[91m" : "\x1b[94m");
                cerr << pieceNames[board[i][j].type];
                cerr << " "; //height > char width, so print two spaces.
            }
            cerr << "\x1b[0m" << endl;
        }
}
void copyBoard(piece board[8][8], piece newBoard[8][8]) {
    memcpy(newBoard, board, sizeof(piece) * 64);
}

struct scoreMap {int score[3][8][8];};
static constexpr int pieceScores[3][8] = {{0, -10, -30, -30, -50, -90, -9000000, 0}, {0, 10, 30, 30, 50, 90, 9000000, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
constexpr scoreMap createScoreMap() {
    scoreMap map{};
    for(uint8_t color = 0; color < 3; color++)
        for(uint8_t row = 0; row < 8; row++)
            for(uint8_t type = 0; type < 8; type++) {
                map.score[color][row][type] = pieceScores[color][type] + (color == 0 ? -row : color == 1 ? (7 - row) : 0);
                if(type == pieceTypes.king)
                    map.score[color][row][type] += (color == 2 ? 0 : color == 0 ? 30 * row : -30 * (7 - row));
            }
    return map;
}
static constexpr scoreMap sm = createScoreMap();

int scorePosition(piece board[8][8]) {
    int score = 0;
    for(int i = 0; i < 8; i++)
        for(int j = 0; j < 8; j++)
            score += sm.score[board[i][j].color][i][board[i][j].type];
    return score;
}
bool inCheck(piece board[8][8], int turn) {
    int kingPosX = -1;
    int kingPosY = -1;
    if(turn == 0) {
        for(int i = 0; i < 8; i++)
            for(int j = 0; j < 8; j++)
                if(board[i][j].type == pieceTypes.king && board[i][j].color == turn) {
                    kingPosX = j;
                    kingPosY = i;
                    goto kingfound;
                }
    } else {
        for(int i = 7; i > -1; i--)
            for(int j = 0; j < 8; j++)
                if(board[i][j].type == pieceTypes.king && board[i][j].color == turn) {
                    kingPosX = j;
                    kingPosY = i;
                    goto kingfound;
                }

    }
    kingfound:
    if(kingPosX == -1 || kingPosY == -1)
        return true;
    int i;
    for(i = kingPosY - 1; i > -1 && board[i][kingPosX].type == pieceTypes.empty; i--)
        continue;
    if( i > -1 && board[i][kingPosX].color != turn && (board[i][kingPosX].type == pieceTypes.rook || board[i][kingPosX].type == pieceTypes.queen))
        return true;
    for(i = kingPosY + 1; i < 8 && board[i][kingPosX].type == pieceTypes.empty; i++)
        continue;
    if(i < 8 && board[i][kingPosX].color != turn && (board[i][kingPosX].type == pieceTypes.rook || board[i][kingPosX].type == pieceTypes.queen))
        return true;
    int j;
    for(j = kingPosX - 1; j > -1 && board[kingPosY][j].type == pieceTypes.empty; j--)
        continue;
    if(j > -1 && board[kingPosY][j].color != turn && (board[kingPosY][j].type == pieceTypes.rook || board[kingPosY][j].type == pieceTypes.queen))
        return true;
    for(j = kingPosX + 1; j < 8 && board[kingPosY][j].type == pieceTypes.empty; j++)
        continue;
    if(j < 8 && board[kingPosY][j].color != turn && (board[kingPosY][j].type == pieceTypes.rook || board[kingPosY][j].type == pieceTypes.queen))
        return true;
    int k;
    for(k = 1; kingPosY - k > -1 && kingPosX - k > -1 && board[kingPosY - k][kingPosX - k].type == pieceTypes.empty; k++)
        continue;
    if(kingPosY - k > -1 && kingPosX - k > -1 && board[kingPosY - k][kingPosX - k].color != turn && (board[kingPosY - k][kingPosX - k].type == pieceTypes.bishop || board[kingPosY - k][kingPosX - k].type == pieceTypes.queen))
        return true;
    for(k = 1; kingPosY + k < 8 && kingPosX + k < 8 && board[kingPosY + k][kingPosX + k].type == pieceTypes.empty; k++)
        continue;
    if(kingPosY + k < 8 && kingPosX + k < 8 && board[kingPosY + k][kingPosX + k].color != turn && (board[kingPosY + k][kingPosX + k].type == pieceTypes.bishop || board[kingPosY + k][kingPosX + k].type == pieceTypes.queen))
        return true;
    for(k = 1; kingPosY - k > -1 && kingPosX + k < 8 && board[kingPosY - k][kingPosX + k].type == pieceTypes.empty; k++)
        continue;
    if(kingPosY - k > -1 && kingPosX + k < 8 && board[kingPosY - k][kingPosX + k].color != turn && (board[kingPosY - k][kingPosX + k].type == pieceTypes.bishop || board[kingPosY - k][kingPosX + k].type == pieceTypes.queen))
        return true;
    for(k = 1; kingPosY + k < 8 && kingPosX - k > -1 && board[kingPosY + k][kingPosX - k].type == pieceTypes.empty; k++)
        continue;
    if(kingPosY + k < 8 && kingPosX - k > -1 && board[kingPosY + k][kingPosX - k].color != turn && (board[kingPosY + k][kingPosX - k].type == pieceTypes.bishop || board[kingPosY + k][kingPosX - k].type == pieceTypes.queen))
        return true;

    //knights
    int t = kingPosY + 1;
    int u = kingPosX + 2;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.knight && board[t][u].color != turn))
        return true;
    t = kingPosY + 2;
    u = kingPosX + 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.knight && board[t][u].color != turn))
        return true;
    t = kingPosY - 1;
    u = kingPosX + 2;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.knight && board[t][u].color != turn))
        return true;
    t = kingPosY - 2;
    u = kingPosX + 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.knight && board[t][u].color != turn))
        return true;
    t = kingPosY + 1;
    u = kingPosX - 2;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.knight && board[t][u].color != turn))
        return true;
    t = kingPosY + 2;
    u = kingPosX - 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.knight && board[t][u].color != turn))
        return true;
    t = kingPosY - 1;
    u = kingPosX - 2;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.knight && board[t][u].color != turn))
        return true;
    t = kingPosY - 2;
    u = kingPosX - 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.knight && board[t][u].color != turn))
        return true;

    //king vs king
    t = kingPosY - 1;
    u = kingPosX - 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.king && board[t][u].color != turn))
        return true;
    t = kingPosY - 1;
    u = kingPosX + 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.king && board[t][u].color != turn))
        return true;
    t = kingPosY + 1;
    u = kingPosX - 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.king && board[t][u].color != turn))
        return true;
    t = kingPosY + 1;
    u = kingPosX + 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.king && board[t][u].color != turn))
        return true;
    t = kingPosY - 1;
    u = kingPosX;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.king && board[t][u].color != turn))
        return true;
    t = kingPosY + 1;
    u = kingPosX;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.king && board[t][u].color != turn))
        return true;
    t = kingPosY;
    u = kingPosX - 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.king && board[t][u].color != turn))
        return true;
    t = kingPosY;
    u = kingPosX + 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.king && board[t][u].color != turn))
        return true;
    
    //pawns
    if(turn == 0) {
    t = kingPosY + 1;
    u = kingPosX + 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.pawn && board[t][u].color != turn))
        return true;
    t = kingPosY + 1;
    u = kingPosX - 1;
    if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.pawn && board[t][u].color != turn))
        return true;
    } else {
        t = kingPosY - 1;
        u = kingPosX + 1;
        if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.pawn && board[t][u].color != turn))
            return true;
        t = kingPosY - 1;
        u = kingPosX - 1;
        if(t > -1 && t < 8 && u > -1 && u < 8 && (board[t][u].type == pieceTypes.pawn && board[t][u].color != turn))
            return true;
    }
    return false;
}
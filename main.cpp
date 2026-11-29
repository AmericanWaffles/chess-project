#include "typedefs.h"
#include <regex>
#include <sstream>
int main() {
    piece board[8][8];
    defaultBoard(board);
    printBoard(board);
    cerr << endl;
    string ucicommand;
    int moveCount = 0;
    while(true) {
        getline(cin, ucicommand);
        if(ucicommand == "uci")
            cout << "id name catfish" << endl << "uciok" << endl;
        if(ucicommand == "isready")
            cout << "readyok" << endl;
        if(ucicommand == "quit")
            break;
        if(ucicommand == "ucinewgame") {
            defaultBoard(board);
            moveCount = 0;
        }
        regex depthregex(R"(go depth [0-9]+.*)");
        smatch depthmatch;
        if(regex_search(ucicommand, depthmatch, depthregex)) {
            regex depth(R"([0-9]+)");
            smatch depthcountmatch;
            regex_search(ucicommand, depthcountmatch, depth);
            pieceMove best = bestMove(board, stoi(depthcountmatch[0].str()), (moveCount % 2 == 0 ? 1 : 0));
            if(best.originX == best.destX && best.originY == best.destY) {
                cout << "bestmove 0000" << endl;
            } else {
                cout << "bestmove ";
                printFEN(board, best);
            }
        }
        if(ucicommand == "position startpos") {
            defaultBoard(board);
            moveCount = 0;
        }
        cerr << ".";
        // cerr << "[" << ucicommand << "]" << endl;
        regex positionregex(R"(position startpos moves (.+))");
        smatch positionregexmatch;
        if(regex_search(ucicommand, positionregexmatch, positionregex)) {
            defaultBoard(board);
            moveCount = 0;
            istringstream moveStream(positionregexmatch[1].str());
            string move;
            while(moveStream >> move) {
                moveCount++;
                parseFEN(board, move);
            }
        }
            
    }
    return 0;
}

pieceMove parseFEN(piece board[8][8], string fen) {
    if(fen == "e1g1" && board[7][4].type == pieceTypes.king) {
        mutateBoard(board, pieceMove{4,7,6,7});
        mutateBoard(board, pieceMove{7,7,5,7});
        return pieceMove{0,0,0,0};
    }
    if(fen == "e1c1" && board[7][4].type == pieceTypes.king) {
        mutateBoard(board, pieceMove{4,7,2,7});
        mutateBoard(board, pieceMove{0,7,3,7});
        return pieceMove{0,0,0,0};
    }
    if(fen == "e8g8" && board[0][4].type == pieceTypes.king) {
        mutateBoard(board, pieceMove{4,0,6,0});
        mutateBoard(board, pieceMove{7,0,5,0});
        return pieceMove{0,0,0,0};
    }
    if(fen == "e8c8" && board[0][4].type == pieceTypes.king) {
        mutateBoard(board, pieceMove{4,0,2,0});
        mutateBoard(board, pieceMove{0,0,3,0});
        return pieceMove{0,0,0,0};
    }

    pieceMove m;
    if(fen.length() == 4) {
        m.originX = fen[0] - 97;
        m.originY = 7 - (fen[1] - 49);
        m.destX = fen[2] - 97;
        m.destY = 7 - (fen[3] - 49);
        mutateBoard(board, m);
        // printBoard(board);
        // cerr << endl;
        return m;
    }
    if(fen.length() == 5) {
        m.originX = fen[0] - 97;
        m.originY = 7 - (fen[1] - 49);
        m.destX = fen[2] - 97;
        m.destY = 7 - (fen[3] - 49);
        mutateBoard(board, m);
        board[m.destY][m.destX].type = (fen[4]=='r'?pieceTypes.rook:fen[4]=='b'?pieceTypes.bishop:fen[4]=='q'?pieceTypes.queen:pieceTypes.knight);
        // printBoard(board);
        // cerr << endl;
        return m;
    }
    return pieceMove{0,0,0,0};
}

void printFEN(piece board[8][8], pieceMove m) {
    if(board[m.originY][m.originX].type == pieceTypes.pawn && (m.destY == 0 || m.destY == 7)) { //pawn is promoting
        cout << (char) (m.originX + 97) << (char) ((7-m.originY) + 49) << (char) (m.destX + 97) << (char) ((7-m.destY) + 49) << "q" << endl;
    } else {cout << (char) (m.originX + 97) << (char) ((7-m.originY) + 49) << (char) (m.destX + 97) << (char) ((7-m.destY) + 49) << endl;}
}

pieceMove bestMove(piece board[8][8], int depth, int turn) {
    pieceMove m;
    moveAndScore a;
    a.m = m;
    a.score = -100000000;
    moveAndScore b;
    b.m = m;
    b.score = 100000000;
    moveAndScore bestMove = minimax(board, m, depth, turn, a, b);
    if(bestMove.m.originX == bestMove.m.destX && bestMove.m.originY == bestMove.m.destY)
        return pieceMove{0,0,0,0};
    return bestMove.m;
}

moveAndScore minimax(piece board[8][8], pieceMove last, int depth, int isMaximizing, moveAndScore alpha, moveAndScore beta) {
    if(depth == 0) {
        moveAndScore best;
        best.m = last;
        best.score = scorePosition(board);
        return best;
    }
    if(isMaximizing) {
        moveAndScore best;
        bool bestExists = false;
        best.score = -1000000000;
        best.m = pieceMove{0,0,0,0};

        vector<pieceMove> moves;
        moves.reserve(256);
        validMoves(board, 1, moves);
        for(pieceMove m : moves) {
            piece newBoard[8][8];
            copyBoard(board, newBoard);
            mutateBoard(newBoard, m);
            if (inCheck(newBoard, 1)) continue;
            moveAndScore value = minimax(newBoard, m, depth - 1, 0, alpha, beta);
            if(!bestExists || value.score > best.score) {
                best.score = value.score;
                best.m = m;
                bestExists = true;
            }
            alpha = (alpha.score > best.score ? alpha : best);
            if(beta.score <= alpha.score)
                break;
        }
        if(!bestExists) {
            best.score = inCheck(board, 1) ? -1000000000 : 0;
        }
        return best;

    } else {
        moveAndScore best;
        bool bestExists = false;
        best.score = 1000000000;
        best.m = pieceMove{0,0,0,0};

        vector<pieceMove> moves;
        moves.reserve(256);
        validMoves(board, 0, moves);
        for(pieceMove m : moves) {
            piece newBoard[8][8];
            copyBoard(board, newBoard);
            mutateBoard(newBoard, m);
            if (inCheck(newBoard, 0)) continue;
            moveAndScore value = minimax(newBoard, m, depth - 1, 1, alpha, beta);
            if(!bestExists || value.score < best.score) {
                best.score = value.score;
                best.m = m;
                bestExists = true;
            }
            beta = (beta.score <= best.score ? beta : best);
            if(beta.score <= alpha.score)
                break;
        }
        if(!bestExists) {
            best.score = inCheck(board, 0) ? 1000000000 : 0;
        }
        return best;
    }
}
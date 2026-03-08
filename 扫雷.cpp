#include <iostream>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <limits>
using namespace std;

class Cell {
public:
    bool isMine;
    bool isRevealed;
    bool isFlagged;
    int count_surround;

    Cell() : isMine(false), isRevealed(false), isFlagged(false), count_surround(0) {}
};

ostream& operator<<(ostream& os, const Cell& cell) {
    if (cell.isFlagged)
        os << 'F';
    else if (!cell.isRevealed)
        os << '#';
    else if (cell.isMine)
        os << '*';
    else
        os << char('0' + cell.count_surround);
    return os;
}

class Board {
public:
    int rows;
    int cols;
    int totalMines;
    vector<vector<Cell>> grid;

    void initialize(int r, int c, int m) {
        rows = r;
        cols = c;
        totalMines = m;
        grid.assign(r, vector<Cell>(c));
    }

    void show() const {

        cout << "   ";
        for (int col = 1; col <= cols; col++) {
            cout << col << " ";
            if (col < 10) cout << " ";
        }
        cout << endl;

        int rowNum = 1;
        for (const auto& row : grid) {
            if (rowNum < 10) cout << " ";
            cout << rowNum << " ";
            for (const auto& cell : row) {
                cout << cell << "  ";
            }
            cout << endl;
            rowNum++;
        }
    }

    void revealAll() {
        for (auto& row : grid) {
            for (auto& cell : row) {
                cell.isRevealed = true;
            }
        }
    }

    bool click() {
        cout << "输入坐标(英文逗号隔开)：(行,列) ：";
        int x, y;
        char comma;
        cin >> x >> comma >> y;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入无效，请检查格式！" << endl;
            return false;
        }

        if (x < 1 || x > rows || y < 1 || y > cols) {
            cout << "坐标超出范围！" << endl;
            return false;
        }             

        if (grid[x-1][y-1].isRevealed) {
            cout << "该格子已经摸过了！" << endl;
            return false;
        }
        if (grid[x-1][y-1].isFlagged) {
            cout << "该格子已被插旗，请先取消旗子！" << endl;
            return false;
        }

        if (grid[x - 1][y - 1].isMine) {
            grid[x - 1][y - 1].isRevealed = true;
            return true;
        }
        else {
            expand(x - 1, y - 1);
            return false;
        }
       
        return false;
    }

    bool isWin() const {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (!grid[i][j].isMine && !grid[i][j].isRevealed)
                    return false;
            }
        }
        return true;
    }

    void calculateNeighbors() {
        int dx[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
        int dy[] = { -1, 0, 1, -1, 1, -1, 0, 1 };

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j].isMine) {                  
                    continue;
                }
                int mineCount = 0;
                for (int k = 0; k < 8; k++) {
                    int ni = i + dx[k];
                    int nj = j + dy[k];
                    if (ni >= 0 && ni < rows && nj >= 0 && nj < cols) {
                        if (grid[ni][nj].isMine) {
                            mineCount++;
                        }
                    }
                }
                grid[i][j].count_surround = mineCount;
            }
        }
    }

    void expand(int x, int y) {
        if (x < 0 || x >= rows || y < 0 || y >= cols) return;
        if (grid[x][y].isRevealed) return;
        if (grid[x][y].isMine) return;      
        if (grid[x][y].isFlagged) return;   

        grid[x][y].isRevealed = true;

        if (grid[x][y].count_surround == 0) {
            int dx[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
            int dy[] = { -1, 0, 1, -1, 1, -1, 0, 1 };
            for (int k = 0; k < 8; ++k) {
                int nx = x + dx[k];
                int ny = y + dy[k];
                expand(nx, ny); 
            }
        }
    }
};

class Game {
public:
    bool gameOver;
    Board board;

    Game() : gameOver(false) {}

    void run() {
        while (!gameOver) {
            cout << "欢迎游玩扫雷游戏！----作者WZC----" << endl << endl;
            cout << "******************菜单******************" << endl;
            cout << "****************************************" << endl;
            cout << "***** ① 开始游戏 ****** ② 退出游戏 *****" << endl;
            cout << "****************************************" << endl;
            cout << endl << "请输入对应的数字！" << endl;

            int opt;
            cin >> opt;
            if (cin.fail()) {
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                cout << "输入无效，请输入数字！" << endl;
                continue;
            }

            switch (opt) {
            case 1: {
                cout << "游戏开始！" << endl
                    << "请选择难度：① 简单(9*9+10) ----- ② 中等(16*16+40) ----- ③ 困难(30*16)+99 -----" << endl;
                int choice;
                cin >> choice;
                if (cin.fail()) {
                    cin.clear(); 
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "输入无效，请输入数字！" << endl;
                    continue; 
                }
                switch (choice) {
                case 1:
                    board.totalMines = 10;
                    board.initialize(9, 9, 10);
                    board.show();
                    break;
                case 2:
                    board.totalMines = 40;
                    board.initialize(16, 16, 40);
                    board.show();
                    break;
                case 3:
                    board.totalMines = 99;
                    board.initialize(30, 16, 99);
                    board.show();
                    break;
                default:
                    cout << "无效输入！" << endl;
                }
                ////////////////////////////////////////
                for (int i = 1; i <= board.totalMines; i++) {
                    int x = rand() % board.rows ;
                    int y = rand() % board.cols ;
                    if (!board.grid[x][y].isMine) {
                        board.grid[x][y].isMine = true;
                    }
                    else i--; 
                }

                board.calculateNeighbors();

                while (!gameOver) {
                    cout << "----- ① 摸雷 ----- ② 插旗 -----" << endl;
                    int op;
                    cin >> op;
                    if (cin.fail()) {
                        cin.clear(); 
                        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                        cout << "输入无效，请输入数字！" << endl;
                        continue; 
                    }
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    switch (op) {
                    case 1:
                        if (board.click()) {
                            gameOver = true;
                            cout << "你踩到雷了！游戏结束。" << endl;
                            board.revealAll();
                            board.show();
                        }
                        else {
                            board.show(); 
                        }
                        break;
                    case 2: {
                        cout << "输入要插旗的坐标(行,列)：";
                        int x, y;
                        char comma;
                        cin >> x >> comma >> y;
                        if (cin.fail()) {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "输入无效！" << endl;
                            break;
                        }
                        if (x >= 1 && x <= board.rows && y >= 1 && y <= board.cols) {
                            if (board.grid[x - 1][y - 1].isRevealed) {
                                cout << "该格子已揭开，不能插旗！" << endl;
                            }
                            else {
                                board.grid[x - 1][y - 1].isFlagged = !board.grid[x - 1][y - 1].isFlagged;
                                board.show();
                                if (board.isWin()) {
                                    gameOver = true;
                                    cout << "恭喜你！所有雷都已标记，游戏胜利！" << endl;
                                    board.revealAll();
                                    board.show();
                                }
                            }
                        }
                        else {
                            cout << "坐标超出范围！" << endl;
                        }
                        break;
                    }
                    default:
                        cout << "输入无效！" << endl;
                    }
                }
                ///////////////////////////////////////
                break;
            }
            case 2:
                gameOver = true;
                cout << "再见！" << endl;
                break;
            default:
                cout << "无效输入！" << endl;
                break;
            }
        }
    }
};

int main() {

    srand((unsigned int)time(nullptr));
    Game game;
    game.run();

    return 0;
}
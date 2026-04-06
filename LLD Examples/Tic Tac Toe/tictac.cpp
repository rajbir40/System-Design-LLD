#include<bits/stdc++.h>
using namespace std;

class Symbol{
private:
    char mark;
public:
    Symbol() : mark('_'){}
    Symbol(char mark){
        this->mark = mark;
    }
    char getMark(){
        return mark;
    }
    void setMark(char c){
        this->mark = c;
    }
};

class Board{
private:
    vector<vector<Symbol>> grid;
    int size;
    Symbol emptyMark;

public:
    Board(int size){
        Symbol s = Symbol('_');
        this->size = size;
        emptyMark = s;
        grid = vector<vector<Symbol>> (size,vector<Symbol> (size,emptyMark));
    }
    void printBoard(){
        for(int i=0 ; i<size ; i++){
            for(int j=0 ; j<size ; j++){
                cout<<grid[i][j].getMark()<<" ";
            }
            cout<<endl;
        }
    }
    bool isCellEmpty(int row,int col){
        if(row<0 || row>=size || col<0 || col>=size){
            return false;
        }
        return grid[row][col].getMark() == emptyMark.getMark();
    }
    bool placeMark(Symbol s,int row,int col){
        if(row<0 || row>=size || col<0 || col>=size){
            return false;
        }
        if(!isCellEmpty(row,col)){
            return false;
        }
        grid[row][col].setMark(s.getMark());
        return true;
    }
    Symbol getCell(int row,int col){
        return grid[row][col];
    }
    int getSize(){
        return size;
    }
    Symbol getEmptyCell(){
        return emptyMark;
    }
};

class Player{
private:
    string name;
    int id;
    int score;
    Symbol mark;
public:
    Player(string name,int id,Symbol s){
        this->name = name;
        this->id = id;
        score = 0;
        mark = s;
    }
    string getName(){
        return name;
    }
    Symbol getSymbol(){
        return mark;
    }
    int getScore(){
        return score;
    }
    void incrimentScore(){
        this->score++;
    }
};

class IRules{
public:
    virtual bool isValidMove(Board* board,int row,int col) = 0;
    virtual bool checkWin(Board* board,Symbol s) = 0;
    virtual bool checkDraw(Board* board) = 0;
};

class StandardRules : public IRules{
public:
    bool isValidMove(Board* board,int row,int col) override {
        return board->isCellEmpty(row,col);
    }
    bool checkWin(Board* board,Symbol s) override {
        char c = s.getMark();
        int size = board->getSize();
        for(int i=0 ; i<size ; i++){
            bool win = true;
            for(int j=0 ; j<size ; j++){
                if(board->getCell(i,j).getMark()!=c){
                    win = false;
                    break;
                }
            }
            if(win) return true;
        }
        for(int i=0 ; i<size ; i++){
            bool win = true;
            for(int j=0 ; j<size ; j++){
                if(board->getCell(j,i).getMark()!=c){
                    win = false;
                    break;
                }
            }
            if(win) return true;
        }
        bool win = true;
        for(int i=0 ; i<size ; i++){
            if(board->getCell(i,i).getMark()!=c){
                win = false;
                break;
            }
        }
        if(win) return true;
        win = true;
        for(int i = 0; i < size; i++) {
            if(board->getCell(i, size-1-i).getMark() != c) {
                win = false;
                break;
            }
        }
        return win;
    }
    bool checkDraw(Board* board) override {
        int size = board->getSize();
        for(int i=0 ; i<size ; i++){
            for(int j=0 ; j<size ; j++){
                if(board->getCell(i,j).getMark()==board->getEmptyCell().getMark()){
                    return false;
                }
            }
        }
        return true;
    }
};

class TicTacToeGame{
private:
    Board* board;
    IRules* rules;
    deque<Player*> players;
    bool gameOver;
public:
    TicTacToeGame(int size){
        board = new Board(size);
        rules = new StandardRules();
        gameOver = false;
    }
    void addPlayer(Player* p){
        players.push_back(p);
    }
    void play(){
        while(!gameOver){
            board->printBoard();
            Player* currentPlayer = players.front();
            cout << currentPlayer->getName() << " (" << currentPlayer->getSymbol().getMark() << ") - Enter row and column: ";
            int row,col;
            cin>>row>>col;
            if(rules->isValidMove(board,row,col)){
                board->placeMark(currentPlayer->getSymbol(),row,col);
                if(rules->checkWin(board,currentPlayer->getSymbol())){
                    board->printBoard();
                    cout<<currentPlayer->getName()+"WINS!!"<<endl;
                    currentPlayer->incrimentScore();
                    gameOver = true;
                }
                else if(rules->checkDraw(board)){
                    board->printBoard();
                    cout<<"GAME DRAW"<<endl;
                    gameOver = true;
                }
                else{
                    players.pop_front();
                    players.push_back(currentPlayer);
                }
            }
            else{
                cout<<"Invalid Move"<<endl;
            }
        }
    }
};

int main(){

    int size;
    cout<<"Enter Size of board"<<" ";
    cin>>size;

    TicTacToeGame* game = new TicTacToeGame(size);

    Player* player1 = new Player("Rajbir",1,Symbol('X'));
    Player* player2 = new Player("Rahul",2,Symbol('O'));

    game->addPlayer(player1);
    game->addPlayer(player2);

    game->play();



}
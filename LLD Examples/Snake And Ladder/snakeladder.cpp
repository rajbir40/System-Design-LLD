#include<bits/stdc++.h>
using namespace std;

class Entity{
public:
    virtual void display() = 0;
    virtual int getFinalPosition() = 0;
    virtual int getStart() = 0;
};

class Snake : public Entity{
private:
    int start;
    int end;
public:
    Snake(int s,int e){
        start = s;
        end = e;
    }
    int getFinalPosition() override {
        return end;
    }
    int getStart() override {
        return start;
    }
    void display() override {

    }
};

class Ladder : public Entity{
private:
    int start;
    int end;
public:
    Ladder(int s,int e){
        start = s;
        end = e;
    }
    int getFinalPosition() override {
        return end;
    }
    int getStart() override {
        return start;
    }
    void display() override {

    }
};

class Board{
private:
    int size;
    vector<Entity*> entities;
    map<int,Entity*> entityPosition;
    vector<int> grid;

public:
    Board(int size){
        grid = vector<int> (size);
        this->size = size;
    }
    void addEntity(Entity* e){
        entities.push_back(e);
        entityPosition[e->getStart()] = e;
    }
    int getSize(){
        return size;
    }
    int makeMove(int steps,int curr){
        int next = curr + steps;
        if(entityPosition.find(next)!=entityPosition.end()){
            next = entityPosition[next]->getFinalPosition();
        }
        return next;
    }
};

class Dice{
private:
    int faces;
public:
    Dice(int f){
        faces = f;
    }
    int rollDice(){
        int x = rand()%faces+1;
        return x;
    }
};

class Player{
private:
    string name;
    int id;
    int position;
public:
    Player(string name,int id){
        this->name = name;
        this->id = id;
        position = 0;
    }
    string getName(){
        return name;
    }
    int getPosition(){
        return position;
    }
    void updatePosition(int newPosition){
        position = newPosition;
    }
};

class BoardSetupStrategy{
public:
    virtual void setupBoard(Board* board) = 0;
};

class StandardBoard : public BoardSetupStrategy{
public:
    void setupBoard(Board* board) override {
        Entity* snake1 = new Snake(8,4);
        Entity* snake2 = new Snake(20,12);
        Entity* ladder1 = new Ladder(2,10);
        Entity* ladder2 = new Ladder(5,12);
        board->addEntity(snake1);
        board->addEntity(snake2);
        board->addEntity(ladder1);
        board->addEntity(ladder2);
    }
};

class SnakeAndLadderRules {
public:
    virtual bool isValidMove(int currentPos, int diceValue, int boardSize) = 0;
    virtual int calculateNewPosition(int currentPos, int diceValue, Board* board) = 0;
    virtual bool checkWinCondition(int position, int boardSize) = 0;
};

class StandardRules : public SnakeAndLadderRules{
public:
    bool isValidMove(int currentPos, int diceValue, int boardSize) override {
        return currentPos+diceValue<=boardSize;
    }
    int calculateNewPosition(int currentPos, int diceValue, Board* board) override{
        return board->makeMove(diceValue,currentPos);
    }
    bool checkWinCondition(int position, int boardSize) override{
        return position==boardSize;
    }
};

class Game{
private:
    Board* board;
    Dice* dice;
    deque<Player*> players;
    SnakeAndLadderRules* rules;
    bool gameover;

public:
    Game(Board* b,Dice* d){
        board = b;
        dice = d;
        rules = new StandardRules();
        gameover = false;
    }
    void addPlayer(Player* p){
        players.push_back(p);
    }
    void play() {
    while (!gameover) {
        Player* currentPlayer = players.front();
        cout << "\n" << currentPlayer->getName() << "'s turn" << endl;
        int diceValue = dice->rollDice();
        cout << "Rolled : " << diceValue << endl;
        int currPos = currentPlayer->getPosition();
        if (rules->isValidMove(currPos, diceValue, board->getSize())) {
            int newPosition = board->makeMove(diceValue, currPos);
            currentPlayer->updatePosition(newPosition);
            cout << "New Position : " << newPosition << endl;
            if (rules->checkWinCondition(newPosition, board->getSize())) {
                cout << "\n" << currentPlayer->getName() << " WINS!! 🎉" << endl;
                gameover = true;
                break;
            }
        } else {
            cout << "Invalid Move (cannot exceed board)" << endl;
        }
        players.pop_front();
        players.push_back(currentPlayer);
    }
}

};

int main() {

    srand(time(0));  // Seed the random generator

    int boardSize;
    cout << "Enter board size: ";
    cin >> boardSize;

    // Create board
    Board* board = new Board(boardSize);

    // Setup standard snakes & ladders
    BoardSetupStrategy* setup = new StandardBoard();
    setup->setupBoard(board);

    // Create dice
    Dice* dice = new Dice(6);

    // Create game
    Game* game = new Game(board, dice);

    // Add players
    Player* p1 = new Player("Rajbir", 1);
    Player* p2 = new Player("Rahul", 2);

    game->addPlayer(p1);
    game->addPlayer(p2);

    // Start game
    game->play();

    return 0;
}

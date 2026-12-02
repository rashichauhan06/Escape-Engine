#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Puzzle{
protected:
    string question;
    string hint;
public:
    Puzzle(string puzzleText, string puzzleHint){
        question=puzzleText;
        hint=puzzleHint;
    }
    virtual ~Puzzle(){}
    virtual void show()=0;
    virtual bool check(string input)=0;
};

class RiddlePuzzle:public Puzzle{
    string answer;
public:
    RiddlePuzzle(string riddleText, string riddleHint, string riddleAnswer):Puzzle(riddleText, riddleHint){
        answer=riddleAnswer;
    }
    void show(){
        cout<<"\nRiddle: "<<question<<endl;
        cout<<"Hint: "<<hint<<endl;
    }
    bool check(string input){
        return input==answer;
    }
};

class CipherPuzzle:public Puzzle{
    string answer;
public:
    CipherPuzzle(string codedText, string cipherHint, string decodedText):Puzzle(codedText, cipherHint){
        answer=decodedText;
    }
    void show(){
        cout<<"\nCipher: decode this message: "<<question<<endl;
        cout<<"Hint: "<<hint<<endl;
    }
    bool check(string input){
        return input==answer;
    }
};

class MathPuzzle:public Puzzle{
    int answer;
public:
    MathPuzzle(string mathText, string mathHint, int mathAnswer):Puzzle(mathText, mathHint){
        answer=mathAnswer;
    }
    void show(){
        cout<<"\nMath: "<<question<<endl;
        cout<<"Hint: "<<hint<<endl;
    }
    bool check(string input){
        return input==to_string(answer);
    }
};

class Player{
    string name;
    int attempts;
public:
    Player(string playerName){
        name=playerName;
        attempts=0;
    }
    void addAttempt(){attempts++;}
    void showStats(){
        cout<<"\nPlayer: "<<name<<endl;
        cout<<"Total attempts: "<<attempts<<endl;
    }
};

int main(){
    string name;
    cout<<"Enter your name: ";
    getline(cin, name);

    Player player(name);
    ofstream log("log.txt");

    Puzzle* puzzles[3];
    puzzles[0]=new RiddlePuzzle("What has keys but opens no locks?", "A musical instrument", "piano");
    puzzles[1]=new CipherPuzzle("KHOOR ZRUOG", "Shift letters back by 3", "HELLO WORLD");
    puzzles[2]=new MathPuzzle("12 * 8 = ?", "Multiply the numbers", 96);

    bool escaped=true;

    for(int i=0;i<3;i++){
        bool solved=false;

        for(int tries=0;tries<3;tries++){
            puzzles[i]->show();
            cout<<"Your answer: ";
            string input;
            getline(cin, input);

            player.addAttempt();
            log<<"Puzzle "<<i+1<<": "<<input<<endl;

            if(puzzles[i]->check(input)){
                cout<<"Correct!"<<endl;
                solved=true;
                break;
            }
            cout<<"Wrong, try again."<<endl;
        }

        if(!solved){
            escaped=false;
            break;
        }
    }

    if(escaped){
        cout<<"\nYou escaped! Well done "<<name<<"!"<<endl;
    }else{
        cout<<"\nGame over!"<<endl;
    }

    player.showStats();

    for(int i=0;i<3;i++){
        delete puzzles[i];
    }
    log.close();
    return 0;
}

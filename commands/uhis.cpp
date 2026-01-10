
#include<vector>
#include<string>
#include<ncurses.h>
#include<fstream>
#include<iostream>
#include<unistd.h>
#include<termios.h>
#include"../globals.h"
using namespace std;
#include"../systate.h"

vector<string> uhis(){
  

    vector<string> content;
    string line;
    ifstream fin("/home/kushagra-gupta/Documents/projects/kln/.myshell_user_history");
    if(!fin.is_open()) return content ;
    while ( getline(fin,line)){
       
        if(! line.empty()){
            
            content.push_back(line);

        }
        
    }
    fin.close();
    return content;





}

string cselect(){
    
    vector<string> commands=uhis();
    if (commands.empty()) return "";
    /*initscr();
    cbreak();
    noecho();
    keypad(stdscr,TRUE);
    curs_set(0);
    int highlight=0, choice=-1,c;
    while(true){
        printw("Select a saved command\n\n");
        for(int i=0;i<commands.size();i++){
            if(i==highlight){
                attron(A_REVERSE);
            }
            printw("%s\n",commands[i].c_str());
            attron(A_REVERSE);


        }
        refresh();
        c=getch();
        switch (c){
            case KEY_UP:
            if(highlight>0) highlight--;
            break;
            case KEY_DOWN:
            if(highlight<commands.size()) highlight++;
            break;
            case 10:
            choice=highlight;
            break;

        }
        if(choice!=-1) break;


    }
    endwin();
    return commands[choice];*/

enableRaw();
    int highlight=0,choice=-1;
    char c;
    cout << "\033[?25l";
    cout<<"\033[s";
    while(true){
        cout<<"\033[u";
        cout<<"\033[J";
        cout<<"Select a command"<<endl;
        for(int i=0;i<commands.size();i++){
            if (i==highlight){
                cout<<"\033[7m"<<commands[i]<<"\033[0m"<<endl;
            }
            else {
                cout<<commands[i]<<endl;

            }
        }
        if(read(STDIN_FILENO,&c,1)==1){
        if ( c==10){
            choice =highlight;
            break;
        }
        else if( c=='\033'){
            char s[2];
            if(read(STDIN_FILENO,&s[0],1)==1&&read(STDIN_FILENO,&s[1],1)==1){
                if(s[0]=='['){
                switch(s[1]){
                    case 'A':
                    if(highlight>0){
                        highlight--;
                    }
                    break;
                    case 'B':
                    if (highlight<commands.size()-1) highlight++;
                    break;
                }
            }}
        }}
        if (choice!=-1) break;



    }
    disableRaw();
    std::cout << "\033[?25h";
    return commands[choice];


}
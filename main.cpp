#include<iostream>
#include"globals.h"
#include"exec.h"
#include"promptmsg.h"
#include"input.h"
#include<ncurses.h>
#include<unistd.h>
#include<poll.h>
#include"systate.h"
#include<fstream>
string uin="";

int main(){
    while(true){
        cout<<usernm();
        cout<<'@';
        hostnm();
        cout<<":[";
        cwd();
        cout<<"]";

        cout<<"!) ";
        

        
       
        vector<vector<string>> parsedin;
        int check;

    cout<<uin<<flush;

    enableRaw();

    cur();
    disableRaw();
        
        check=takeinput(parsedin);
         
    uin="";

    
 if(check==2){
    continue;
 }
        else if(check){
            cout<<"Invalid Input"<<endl;
             
            continue;
        }
        if(parsedin.size()!=0){
        if(parsedin[0][0]=="close"&&parsedin.size()==1&&parsedin[0].size()==1){
            
            break;

        }
        else{
            execute(parsedin);
        }
        
    }
        
       /* for(int i=0;i<parsedin.size();i++){
            cout<<parsedin[i]<<' ';

        }
        cout<<endl;*/

    }
}


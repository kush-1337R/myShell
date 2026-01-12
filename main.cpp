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
if(uin.substr(0,11)=="suggested: "){
    
    cout<<"\033[32m"<<"suggested: "<<"\033[0m"<<uin.substr(11)<<flush;
    uin=uin.substr(11);
   
}
   else cout<<uin<<flush;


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


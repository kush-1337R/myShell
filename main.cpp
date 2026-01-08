#include<iostream>
#include<string>
#include<vector>
#include"exec.h"
#include"promptmsg.h"
#include"input.h"





int main(){
    while(true){
        cout<<usernm();
        cout<<'@';
        hostnm();
        cout<<":[";
        cwd();
        cout<<"]";

        cout<<"!) ";


        
       
        vector<string> parsedin;
        
        takeinput(parsedin);
        if(parsedin[0]=="close"&&parsedin.size()==1){
            break;

        }
        else{
            execute(parsedin);
        }

        
        /*for(int i=0;i<parsedin.size();i++){
            cout<<parsedin[i]<<' ';

        }
        cout<<endl;*/

    }
}
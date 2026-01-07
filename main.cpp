#include<iostream>
#include<string>
#include<vector>
#include"inputParser.h"
//#include<execute.h>




int main(){
    while(true){
        cout<<"*>";


        
       
        vector<string> parsedin;
        int count=0;
        count=takeinput(parsedin);
        
        for(int i=0;i<count;i++){
            cout<<parsedin[i]<<' ';

        }
        cout<<endl;

    }
}
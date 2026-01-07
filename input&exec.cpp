#include"input&exec.h"
#include<iostream>
#include<sstream>
#include<unistd.h>
#include <sys/wait.h>
using namespace std;
void takeinput(vector<string> &sp){
     
     string input,word;
     getline(cin,input);
     stringstream in(input);

     while(in>>word){
        sp.push_back(word);
       
     }
   }

void execute(vector<string> input){
   if(input.size()==0) return;
   
   pid_t pid;
   pid=fork();
   if(pid!=-1){
      if(pid){

      }
      else {
         char** inargs=new char*[input.size()];
         for(int i=0;i<input.size();i++){
            *(inargs[i])=const_cast<char*>(input[i].c_str());
         }


      }
   }




}
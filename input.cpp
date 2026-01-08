#include"input.h"
#include<iostream>
#include<sstream>

using namespace std;
void takeinput(vector<string> &sp){
     
     string input,word;
     getline(cin,input);
     stringstream in(input);

     while(in>>word){
        sp.push_back(word);
       
     }
   }
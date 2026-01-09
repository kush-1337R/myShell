#include"input.h"
#include<iostream>
#include<sstream>
#include<algorithm>
#include<iterator>

using namespace std;

int takeinput(vector<string> &sp){
   string input,word="";
   bool single_quote=false, double_quote=false;
   
   getline(cin,input);
   char delims[]={'>','<','~',' ','\'','\"','|'};
   int l=input.length();
   for(int i=0;i<l;i++){
      char c=input[i];
      if (c=='\'' && !single_quote){
         single_quote=true;
         for(int j=i+1;j<l;j++){
            if(input[j]=='\'') {
              
               word=input.substr(i+1,j-i-1);
               sp.push_back(word);
               i=j;
               single_quote=false;
               break;}

         }
         if(single_quote) return 1;
         

      }
   else if (c=='\"' && !double_quote){
         double_quote=true;
         for(int j=i+1;j<l;j++){
            if(input[j]=='\"') {
              word=input.substr(i+1,j-i-1);
               sp.push_back(word);
               i=j;
               double_quote=false;
               break;}

         }
         if(double_quote) return 1;

      }
   else if(c==' '){
      continue;
   }
   else if (find(begin(delims),end(delims),c)!=end(delims)){
      if(c=='>'&& i+1<l&&input[i+1]=='>'){
         sp.push_back(">>");
         i+=1;
      }
      else{
         sp.push_back(string(1,c));

      }




   }
   else{
      for(int j=i;j<l;j++){
         char t=input[j];
         if (find(begin(delims),end(delims),t)!=end(delims)|| j==l-1){
            if(j==l-1){
               word=input.substr(i,j-i+1);
               i=j;
            }
            else {word=input.substr(i,j-i);
            i=j-1;}
            sp.push_back(word);
            
            break;


         }
      }
   }

   }
return 0;

}
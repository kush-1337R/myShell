#include"input.h"
#include<iostream>
#include<sstream>
#include<algorithm>
#include<iterator>
#include<fstream>
#include"globals.h"
#include<unistd.h>
#include<poll.h>
#include"commands.h"
#include"systate.h"
#include<regex>
#include<filesystem>
using namespace std;
void writehis(string in){
   ofstream hfout("/home/kushagra-gupta/Documents/projects/kln/.myshell_history",ios::app|ios::out);
   hfout<<in+'\n';
   hfout.close();
}
void write_u_his(vector<string> his){
   ofstream fout("/home/kushagra-gupta/Documents/projects/kln/.myshell_user_history",ios::app|ios::out);
   for ( int i =0 ; i < his.size();i++){
      fout<<his[i]+'\n';

   }
   fout.close();
   
}
int takeinput(vector<vector<string>> &in){
   if(uin==""){
      return 2;
   }
  
   vector<string> sp={};
   
   
   string input,word="";
   bool single_quote=false, double_quote=false;
   
      input=uin;
      vector<string> u_hist={};
      
     
   
   input+="&&";
   char delims[]={'>','<','~',' ','\'','\"','|','&'};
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
         if(single_quote){
            writehis(input);
             return 1;
         }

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
         if(double_quote) {
            
            writehis(input);
            return 1;}

      }
   else if(c==' '){
      continue;
   }
   else if (find(begin(delims),end(delims),c)!=end(delims)){
      if(c=='>'&& i+1<l&&input[i+1]=='>'){
         sp.push_back(">>");
         i+=1;
      }
      else if(c=='&'&& i+1<l&&input[i+1]=='&'){
         i+=2;
         in.push_back(sp);
         sp.clear();
      }
      else if(c=='~'){
         string uhis;
         uhis=input.substr(0,i);
        
         u_hist.push_back(uhis);
         input=uhis+" "+input.substr(i+1);
        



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
if(u_hist.size()!=0){
   write_u_his(u_hist);
}
 writehis(input.substr(0,input.length()-2));

 
return 0;

}


void cur(){
   regex dir_pattern(R"(((~|\/|\.\/|\.\.\/)|([\w\.-]+\/))+[\w\.-]*)"); 
   smatch dir_match;
   int prev_dir_end;

   vector<string> cmds_history=show_hist();
   cmds_history.push_back("");
   int hist_point=cmds_history.size()-1;
    char buf;
   int cur_pos=uin.length();
    while(read(STDIN_FILENO,&buf,1)){
    
     

       if(buf==27){
                 char s[3];
                 char next_char;
                pollfd watch1,watch2;
                watch1.fd=STDIN_FILENO;
                watch1.events=POLLIN;
                int result1=poll(&watch1,1,200);
                if(result1>0){
                  
                    if(read(STDIN_FILENO,&next_char,1)){
                        if(next_char=='h'){

                uin="shis";           
                cout<<'\n';
                break;}
                else{
                  s[0]=next_char;
                }
            }
       
             if(s[0]=='['){
             if(read(STDIN_FILENO,&s[1],1)==1){
                if(s[0]=='['){
                switch(s[1]){
                  case 'A':
                  if(hist_point>0){
                     cmds_history[hist_point]=uin;
                     hist_point--;
                     if(cur_pos!=0)
                     cout<<"\033["+to_string(cur_pos)+"D";
                     cur_pos=0;
                     

                     uin=cmds_history[hist_point];
                     cur_pos=uin.length();
                     
                     cout<<uin<<"\033[K"<<flush;
                     
                  }
                  break;
                  case 'B':
                  if(hist_point<cmds_history.size()-1){
                      cmds_history[hist_point]=uin;

                     hist_point++;
                    if(cur_pos!=0)
                     cout<<"\033["+to_string(cur_pos)+"D";
                     cur_pos=0;
                       
                     uin=cmds_history[hist_point];
                     cur_pos=uin.length();
                   
                     cout<<uin<<"\033[K"<<flush;
                  }
                 
                  break;

                    case 'D':
                if(cur_pos>0){
                cout<<"\033[D"<<flush;
                cur_pos-=1;

            }
            break;
            case 'C':

            
                if(cur_pos<uin.length()){
                    cout<<"\033[C"<<flush;
                    cur_pos+=1;

                }
                break;
            case '3':
            if(read(STDIN_FILENO,&s[2],1)&&s[2]=='~'){
                uin.erase(cur_pos,1);
                cout<<"\033[s"<<flush;
                cout<<uin.substr(cur_pos)+" "<<flush;
                cout<<"\033[u"<<flush;

            }
            }
        }
      }
        
    continue;
      }
      else buf=s[0];
       }else {
        continue;

        }}
           
        if(buf=='\n'||buf=='\r'){
                cout<<'\n';
                
                break;
            }
            
            else if (buf==3){
               uin.clear();
               cout<<"^C\n";
               break;

            }
            else if(buf==8||buf==127){
                if(cur_pos>0){
                    uin.erase(cur_pos-1,1);
                    cout<<"\b \b"<<flush;
                    cur_pos-=1;
                   cout<<"\033[s"<<flush;
                    cout<<uin.substr(cur_pos)+" "<<flush;
                    cout<<"\033[u"<<flush;                    

                }

            }
           
          
          else if(buf>31&&buf<127){
                uin.insert(cur_pos,1,buf);
                 
                cur_pos+=1;
                cout<<buf<<flush;
               
                cout<<"\033[s"<<flush;
                cout<<uin.substr(cur_pos)<<flush;
                cout<<"\033[u"<<flush;
                
                
            }
       if (regex_search(uin,dir_match,dir_pattern)){
          auto begin = std::sregex_iterator(uin.begin(), uin.end(), dir_pattern);
    auto end = std::sregex_iterator();
     for (std::sregex_iterator i = begin; i != end; ++i) {
        std::smatch match = *i;
         
        string  path=match.str();
        int dir_pos=uin.find(path);
        
        cout<<"\033["+to_string(uin.length()-dir_pos)<<"D"<<flush;

         if(filesystem::exists(path)){
            cout<<"\033[32m";
            cout<<path;
            cout<<"\033[0m";







         }
         else {
               cout<<"\033[31m";
               cout<<path;
               cout<<"\033[0m";



         }
         if(dir_pos+path.length()<=uin.length()){
            cout<<uin.substr(dir_pos+path.length())<<flush;


         }
         
         
         
         cur_pos=uin.length();
        

      }

      }

            

        
}}
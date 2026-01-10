#include<fstream>
#include<vector>
#include<string>
#include<iostream>
using namespace std;
vector<string> show_hist(){
    string cmd;
    vector<string> cmds_hist;
    ifstream fin("/home/kushagra-gupta/Documents/projects/kln/.myshell_history");
    if(!fin.is_open()) return cmds_hist ;
    while(getline(fin,cmd)){
        if(cmd.length()!=0){
            
                cmds_hist.push_back(cmd);


            
           
        }
    }
    
fin.close();
    return cmds_hist;
  


}

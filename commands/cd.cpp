#include<filesystem>
#include<unistd.h>
#include<string>
#include<iostream>
using namespace std;
void changePath(string enteredPath){
    filesystem::path npath;
    error_code ecc,eccp;
    if(enteredPath=="." || enteredPath=="./"){
        return;
    }
    else if(enteredPath==".." || enteredPath=="../"){
        npath= filesystem::current_path().parent_path();
    }
    else {
        npath= filesystem::canonical(enteredPath,ecc);
        if(ecc){
            cerr<<"Error: Could not resolve path\n";
            return;
            
        }
    }
    
    filesystem::current_path(npath,eccp);
    if(eccp){
        cerr<<"cd error: error chaning path\n";
    }


}
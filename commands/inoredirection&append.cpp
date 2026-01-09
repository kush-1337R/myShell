#include<vector>
#include<string>
#include<algorithm>
#include<fcntl.h>
#include<unistd.h>
#include<iostream>
using namespace std;

void inputredirection(vector<string> &in){
    vector<string>::iterator it=find(in.begin(),in.end(),"<");
    if(it+1!=in.end()){
       
        string fname=*(it+1);
        in.erase(it,it+2);
        int input_fd=open(fname.c_str(),O_RDONLY);
        if (input_fd<0){
            perror("Failed to open input file");
            exit(1);
        }
        if(dup2(input_fd,STDIN_FILENO)<0){
            perror("dup2 failed");
            exit(1);

        }
        close(input_fd);
        


    }
    else{
        cerr<<"Invalid Input"<<endl;;
        exit(1);
    }


}

void outputredirection(vector<string> &in){
    vector<string>::iterator it= find(in.begin(),in.end(),">");
    if(it+1!=in.end()){
        string fname=*(it+1);
        in.erase(it,it+2);
        int output_fd=open(fname.c_str(),O_WRONLY|O_TRUNC|O_CREAT,0644);
        if(output_fd<0){
            perror("failed to open input file");
            exit(1);
        }
        if(dup2(output_fd,STDOUT_FILENO)<0){
            perror("dup2 failed");
            exit(1);

        }
        close(output_fd);



    }
    else{
        cerr<<"Invalid Input"<<endl;
        exit(1);
    }
}

void fappend(vector<string> &in){
    vector<string>::iterator it =find(in.begin(),in.end(),">>");
    if(it+1!=in.end()){
        string fname=*(it+1);
        in.erase(it,it+2);
        int append_fd=open(fname.c_str(),O_WRONLY|O_APPEND|O_CREAT,0644);
        if(append_fd<0){
            perror("failed to open input file");
            exit(1);
        }
        if(dup2(append_fd,STDOUT_FILENO)<0){
            perror("dup2 failed");
            exit(1);
        }
        close(append_fd);
    }

}
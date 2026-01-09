#include<unistd.h>
#include<sys/wait.h>
#include<string>
#include<algorithm>
#include"exec.h"
#include"commands.h"
#include "promptmsg.h"

#include<iostream>
void pipe_call(vector<string> &input);
void executecmd(vector<string> &input);

void execute(vector<string> input){

   if(input.size()==0) return;
   
   else if(find(input.begin(),input.end(),"|")!=input.end()){
         pipe_call(input);
         
        }
   else if(input[0]=="cd"){
      if(input.size()==1){
         
         changePath(userdir());


      }
      else{
        
         changePath(input[1]);


      }
   }
   else{
       pid_t pid;
   pid=fork();
   if(pid!=-1){
      if(pid==0){
      executecmd(input);}
      int exitstatus;
         waitpid(pid,&exitstatus,0);}
   else perror("error creating child process");

   
  



}}


void pipe_call(vector<string> &input){
   
   int c=count(input.begin(),input.end(),"|");
   pid_t* pids=new pid_t[c+1];
   
   int prev_pipe=-1;
   int j=0;
  
   for(int i=0;i<c+1;i++){
      vector<string> cmd;
      vector<string>::iterator pipe_num;
       int curr_pipe[2];
      if(i!=c){
       pipe_num=find(input.begin(),input.end(),"|");
      cmd.assign(input.begin(),pipe_num);
      
      if(pipe(curr_pipe)==-1){
         perror("pipe");
         return;
      }   
   }
      else{
         cmd.assign(input.begin(),input.end());
      }
    if(cmd[0]=="cd"){
      if(cmd.size()==1){
         
         changePath(userdir());


      }
      else{
        
         changePath(cmd[1]);


      }
   }
   else{

      pids[j]=fork();
      if (pids[j]!=-1){
         if(pids[j]==0){
            if(i!=c){
            dup2(curr_pipe[1],STDOUT_FILENO);
         close(curr_pipe[0]);
         close(curr_pipe[1]);

      }
            if(prev_pipe!=-1){
               dup2(prev_pipe,STDIN_FILENO);
               close(prev_pipe);
            
         }
        

        

            executecmd(cmd);

         }
         
         
          j++;

      }
      else{
         perror("Error creating child process");
         return;
      }

   }
   if(prev_pipe!=-1) close(prev_pipe);
         
          if(i!=c){
            close(curr_pipe[1]);
            input.erase(input.begin(),pipe_num+1);
             prev_pipe=curr_pipe[0];
          }

   }
   int exitstats[j];
for(int i=0;i<j;i++){
   waitpid(pids[i],&exitstats[i],0);
}



}

void executecmd(vector<string> &input){
    
  
      
      
         /*vector<string> cmd_args=input;
         for(int i=0;i<input.size();i++){
            if(input[i]==">"||input[i]=="<"||input[i]==">>"){
               cmd_args.assign(input.begin(),input.begin()+i);
            }
         }

         */
        
         if(find(input.begin(),input.end(),"<")!=input.end()){
            
             inputredirection(input);
         }


         auto it_out=find(input.begin(),input.end(),">");
         auto it_append=find(input.begin(),input.end(),">>");
         bool out=it_out!=input.end();
         bool append=it_append!=input.end();
         
         if(out&&append){

            /*if(out&&append){
               vector<string> cmd_args=input;
         for(int i=0;i<input.size();i++){
            if(input[i]==">"||input[i]=="<"||input[i]==">>"){
               cmd_args.assign(input.begin(),input.begin()+i);
            }
         }
         outputredirection(input);
         


               pid_t pid_nested=fork();
               
               if(pid_nested==0){
                  
                   char** inargs=new char*[cmd_args.size()+1];
         for(int i=0;i<cmd_args.size();i++){
            inargs[i]=const_cast<char*>(cmd_args[i].c_str());

         }
         inargs[cmd_args.size()]=nullptr;
         execvp(inargs[0],inargs);
         perror("Error executing the command");
         exit(1);


               }
               else if(pid_nested==-1){
                  perror("Error creating child process");
                  exit(1);


               }
               int es;
               waitpid(pid_nested,&es,0);
               fappend(input);

               

            }*/
          if(it_out<it_append){
            outputredirection(input);
            fappend(input);
         }
         else{
            fappend(input);
            outputredirection(input);
         }
      }
      else if(out){
         outputredirection(input);
      }
      else if(append){
         fappend(input);
      }

         //cout<<input.size();
         /*for(int i=0;i<input.size();i++){

            cout<<input[i]<<"  ";
         }*/
         char** inargs=new char*[input.size()+1];
         for(int i=0;i<input.size();i++){
            inargs[i]=const_cast<char*>(input[i].c_str());
         }
         inargs[input.size()]=nullptr;
         execvp(inargs[0],inargs);
         perror("error executing the command");
         exit(1);




      
     
         
         



   }
   
      
   






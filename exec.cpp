#include<unistd.h>
#include<sys/wait.h>
#include<filesystem>
#include<algorithm>
#include"exec.h"
#include"commands.h"
#include "promptmsg.h"
#include"globals.h"
#include<iostream>
void pipe_call(vector<string> &input);
void executecmd(vector<string> &input);
void cd_cmd(vector<string> cd_input);
void shis(vector<string> shis_input);
void history_cmd(vector<string> history_input);
void check_cmds(vector<string> check_input);
vector<string> built_in_cmds={"cd","shis","history"};


void execute(vector<vector<string>> cmds){
   
   if(cmds.size()==0) return;
   vector<string>input;
   for(int cmd_num=0;cmd_num<cmds.size();cmd_num++){
      input=cmds[cmd_num];
   
  // if(find(input.begin(),input.end(),"|")!=input.end()){
         pipe_call(input);
         
      // }
    /*   if (find(built_in_cmds.begin(),built_in_cmds.end(),input[0])!=built_in_cmds.end()){
         check_cmds(input);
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

   cout<<endl;
  

}*/}}


void pipe_call(vector<string> &input){
   
   int c=count(input.begin(),input.end(),"|");
   pid_t* pids=new pid_t[c+1];
   
   int prev_pipe=-1;
   int j=0;
   vector<vector<string>> cmd_list;
    vector<string> cmd;
   for(int i=0;i<c+1;i++){
    
      vector<string>::iterator pipe_num;
       int curr_pipe[2];
      if(i!=c){
       pipe_num=find(input.begin(),input.end(),"|");
      cmd.assign(input.begin(),pipe_num);
      cmd_list.push_back(cmd);
      if(pipe(curr_pipe)==-1){
         perror("pipe");
         return;
      }   
   }
      else{
         cmd.assign(input.begin(),input.end());
               cmd_list.push_back(cmd);

               

      }
     if (find(built_in_cmds.begin(),built_in_cmds.end(),input[0])!=built_in_cmds.end()){
         check_cmds(input);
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
   if(WIFEXITED(exitstats[i])){
      if(WEXITSTATUS(exitstats[i])==1){
         string recommended=return_suggested(cmd_list[i]);
         cout<<recommended<<12<<flush;;
         if(recommended!=cmd_list[i][0]|| recommended==""){
            string rem_command;
         for(int j=1;j<cmd_list[i].size();j++){
            rem_command+=cmd_list[i][j];
 

         }
        uin="suggested: "+recommended+rem_command;}

      }

   }
}



}

void executecmd(vector<string> &input){
   signal(SIGINT, SIG_DFL);
    
  
      
      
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
         if(filesystem::is_directory(input[0])){
         perror("Given path is a directory");
         exit(2);
        }
         perror("error executing the command");
        
     
         exit(1);




      
     
         
         



   }
void check_cmds(vector<string> check_input){
   if(check_input[0]=="cd"){
      cd_cmd(check_input);
   }
   else if(check_input[0]=="shis"){
       shis(check_input);
     }
   else if (check_input[0]=="history"){
      history_cmd(check_input);
      
   }
}


   void cd_cmd(vector<string> cd_input){
   if(cd_input.size()==1){
         
         changePath(userdir());


      }
      else{
        
         changePath(cd_input[1]);


      }
   }



void shis(vector<string> shis_input){
    if(shis_input.size()==1){
         
      string userinput=cselect();
      
      uin=userinput;
   }
}

void history_cmd(vector<string> history_input){
   if (history_input.size()==1){
         vector<string> cmd_history=show_hist();

         for (int i=0;i<cmd_history.size();i++){
            cout<<cmd_history[i]<<endl;
         }
      }
}
#include<unistd.h>
#include<sys/wait.h>
#include<string>
#include<algorithm>
#include"exec.h"
#include"commands.h"
#include "promptmsg.h"

void execute(vector<string> input){

   if(input.size()==0) return;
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
      if(pid){
         int exitstatus;
         waitpid(pid,&exitstatus,0);
         


      }
      else {
         //if(find(input.begin(),input.end(),'>')!=input.end()){
            
            // outputredirection();
        // }
         char** inargs=new char*[input.size()+1];
         for(int i=0;i<input.size();i++){
            inargs[i]=const_cast<char*>(input[i].c_str());
         }
         inargs[input.size()]=nullptr;
         execvp(inargs[0],inargs);
         perror("error executing the command");
         exit(1);




      }}
      else perror("error creating child process");
   
      
   




}}
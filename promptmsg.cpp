#include<unistd.h>
#include<pwd.h>
#include<iostream>
#include<limits.h>
#include<filesystem>
#include"promptmsg.h"
#include<sstream>
#include<string>
using namespace std;
string usernm(){
    stringstream us;
    uid_t uid=geteuid();
    passwd *upw=getpwuid(uid);
    us<< upw->pw_name;
    return us.str();

}
string userdir(){
    stringstream ud;
    uid_t uid=geteuid();
    passwd *upw=getpwuid(uid);
    ud<<upw->pw_dir;
    return ud.str();
}
void hostnm(){
    char host[HOST_NAME_MAX+1];
    if(!gethostname(host,sizeof(host))){
        cout<<host;


    }
    
}
void cwd(){
    string ud=userdir();
    int l=0,j=-1;




    string currentPath=filesystem::current_path();
    for(int i=0;i<2;i++){
        j=currentPath.find('/',j+1);
    }
    l=j+1+usernm().length();

    if(currentPath.substr(0,l)==ud){
        cout<<'#';
        cout<<currentPath.substr(l);
    }
    else {
        cout<<currentPath;
    }

    


}

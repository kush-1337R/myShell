#include<string>
#include<vector>
using namespace std;

void changePath(string enteredPath);
void inputredirection( vector<string> &in);
void outputredirection(vector<string> &in);
void fappend(vector<string> &in);
vector<string> uhis();
string cselect();
vector<string> show_hist();
int get_edit_distance(const std::string& s1, const std::string& s2);
string return_suggested(vector<string> inp);
vector<string> get_all_commands();
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <filesystem>
#include <sstream>
using namespace std;
/*int get_edit_distance(const string& s1, const string& s2) {
    const size_t m = s1.length();
    const size_t n = s2.length();

    // dp[i][j] stores the distance between first i chars of s1 and first j chars of s2
    vector<vector<int>> dp(m + 1, vector<int>(n + 1));

    // Base cases
    for (size_t i = 0; i <= m; ++i) dp[i][0] = i; // Deleting all chars from s1
    for (size_t j = 0; j <= n; ++j) dp[0][j] = j; // Inserting all chars into s1

    for (size_t i = 1; i <= m; ++i) {
        for (size_t j = 1; j <= n; ++j) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1]; // No change needed
            } else {
                dp[i][j] = 1 + min({
                    dp[i - 1][j],    // Deletion
                    dp[i][j - 1],    // Insertion
                    dp[i - 1][j - 1] // Substitution
                });
            }
        }
    }

    return dp[m][n];
}
*/
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>

int get_edit_distance(const std::string& s1, const std::string& s2) {
    int n = s1.length();
    int m = s2.length();
    
    // DP table
    // d[i][j] is distance between s1[0..i-1] and s2[0..j-1]
    std::vector<std::vector<int>> d(n + 1, std::vector<int>(m + 1));

    // Initialize base cases
    for (int i = 0; i <= n; i++) d[i][0] = i;
    for (int j = 0; j <= m; j++) d[0][j] = j;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;

            d[i][j] = std::min({
                d[i - 1][j] + 1,       // Deletion
                d[i][j - 1] + 1,       // Insertion
                d[i - 1][j - 1] + cost // Substitution
            });

            // --- The "Transposition" Magic ---
            // Check if we can swap adjacent characters
            if (i > 1 && j > 1 && 
                s1[i - 1] == s2[j - 2] && 
                s1[i - 2] == s2[j - 1]) 
            {
                d[i][j] = std::min(d[i][j], d[i - 2][j - 2] + cost); // Transposition
            }
        }
    }
    return d[n][m];
}

/* int main() {
    string word1 = "execution";
    string word2 = "intention";

    int dist = get_edit_distance(word1, word2);
    cout << "Number of differences (edits): " << dist << endl;

    return 0;
}*/




vector<string> get_all_commands() {
    vector<string> commands={"cd", "close", "shis", "history"}; 

   
    const char* path_env=getenv("PATH");
    if (!path_env) return commands;

    stringstream ss(path_env);
    string dir;

    
    while (getline(ss,dir,':')) {
        if (filesystem::exists(dir) &&filesystem::is_directory(dir)) {
            for (const auto& entry: filesystem::directory_iterator(dir)) {
                
                if (filesystem::is_regular_file(entry.status()) && (entry.status().permissions() &filesystem::perms::owner_exec)!=filesystem::perms::none) {
                    commands.push_back(entry.path().filename().string());
                } }}
    }
    return commands;
}

string return_suggested(vector<string> inp){
    vector<string> cmds=get_all_commands();
    int similarity,min_dist=1000,j=-1;
    
    for (int i=0; i<cmds.size();i++){
        similarity=get_edit_distance(cmds[i],inp[0]);
        if (similarity<=2){
            if(similarity<min_dist){
                min_dist=similarity;
                j=i;
            }
            
        }


    }
    if(j!=-1){
        return cmds[j];
    } 
    else
    return "";
}
#include <iostream>
#include <sstream>
#include <string>
#include "graph.h"
using namespace std;
string toUpper(const string& s) {
    string res = s;
    transform(res.begin(), res.end(), res.begin(), ::toupper);
    return res;
}
int main() {
    graph system;
    string line;
    
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string command;
        ss >> command;

        if (command == "ADD_USER") {
            string username;
            ss >> username;
            username = toUpper(username);
            if (username == "") cout << " --- Please enter valid username ---" << endl << endl;
            else system.insert(username);
        }

        else if (command == "ADD_FRIEND") {
            string name1, name2;
            ss >> name1 >> name2;
            name1 = toUpper(name1);
            name2 = toUpper(name2);
            if (name1 == "" || name2 == "") cout << "---Please enter valid usernames ---" << endl;
            else if (name1 == name2) cout << "--- Same users ---" << endl;
            else system.add_friend(name1, name2);
            cout << endl;
        }

        else if (command == "LIST_FRIENDS") {
            string username;
            ss >> username;
            username = toUpper(username);
            if (username == "") cout << "---Please enter valid usernames ---" << endl;
            else system.list_friends(username);
        }

        else if (command == "SUGGEST_FRIENDS") {
            string username;
            int N = -1; 
            ss >> username;
            username = toUpper(username);
            if (ss >> N) {
                if (username == "") cout << "---Please enter valid username ---" << endl;
                else system.suggest_friends(username, N);
            }
            else {
                cout << "--- Invalid or missing number of suggestions (N) ---" << endl;
            }
            cout << endl;
        }

        else if (command == "DEGREE_OF_SEPERATION") {
            string name1, name2;
            ss >> name1 >> name2;
            name1 = toUpper(name1);
            name2 = toUpper(name2);
            if (name1 == "" || name2 == "") cout << "---Please enter valid usernames ---" << endl;
            if(name1 == name2){
                cout << "--- Degree of seperation is 0 ---" << endl;
            } else {
                system.dos(name1, name2);
                cout << endl;
            }
        }

        else if (command == "ADD_POST") {
            string username;
            ss >> username;
            string content;
            getline(ss, content);
            username = toUpper(username);
            if (username == "") cout << "---Please enter valid usernames ---" << endl;
            else if (content.empty()) cout << "---Please enter valid content ---" << endl;
            else {
                if (!content.empty() && content[0] == ' ') content = content.substr(1);
                system.add_post(username, content);
            }
            cout << endl;
        }

        else if (command == "OUTPUT_POSTS") {
            string username;
            int n;
            ss >> username;
            username = toUpper(username);
            if (username == "") cout << "---Please enter valid usernames ---" << endl;
            else if (ss >> n) system.outpost(username, n);
            else cout << "--- Please enter the number of posts to output ---" << endl;
            cout << endl;
        }

        else if (command == "EXIT") {
            cout << "---Program ends---" << endl;
            break;
        }

        else cout << "INVALID COMMAND: " << command << endl << endl;
    }
    return 0;
}
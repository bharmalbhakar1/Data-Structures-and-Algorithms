#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
#include <ostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include "avltree.h"
using namespace std;
class g_node {
public:
    string name;
    int m;
    g_node* next;
    g_node(string name) {
        this->name = name;
        next = NULL;
        m = 0;
    }
};
class graph {
private:
    vector<g_node*> list;
    vector<AVLTree> post_v;
    unordered_map<string, int> map;
    int getCurrentTimeInt() {
        return static_cast<int>(time(0)); 
    }
public:
    graph() { list = {}; }
    void checker() {
        for (int i = 0; i < list.size(); i++) {
            g_node* temp = list[i];
            while (temp != NULL) {
                cout << temp->name << " ";
                temp = temp->next;
            }
            cout << endl;
        }
    }
    void insert(string name) {
        if (map.find(name) != map.end()) {
            cout << " --- Username already exists ---" << endl;
            return;
        }
        g_node* newnode = new g_node(name);
        list.push_back(newnode);
        AVLTree posts;
        post_v.push_back(posts);
        map[name] = list.size() - 1;
        cout << " ---Username " << name << " created successfully ---" << endl;
        cout << endl;
    }
    string compare_ascii(string a, string b) {
        int i = 0;
        int k = min(a.size(), b.size());
        while (i < k && a[i] == b[i]) i++;
        if (i == k) {
            if (a.size() == b.size()) return "same";
            else if (a.size() > b.size()) return "big";
            else return "small";
        } else if (a[i] < b[i]) return "small";
        else return "big";
    }
    void put(g_node* root, g_node* leaf) {
        g_node* papa = root;
        g_node* temp = root->next;
        while (temp != NULL && compare_ascii(leaf->name, temp->name) == "big") {
            papa = temp;
            temp = temp->next;
        }
        if (temp == NULL) papa->next = leaf;
        else if (compare_ascii(leaf->name, temp->name) == "small") {
            papa->next = leaf;
            leaf->next = temp;
        }
    }
    void add_friend(string name1, string name2) {
        if (map.find(name1) == map.end() && map.find(name2) == map.end()) {
            cout << "---Both of the username does not exist.---" << endl;
            return;
        }
        if (map.find(name1) == map.end()) {
            cout << "---Username " << name1 << " does not exist.---" << endl;
            return;
        }
        if (map.find(name2) == map.end()) {
            cout << "---Username " << name2 << " does not exist.---" << endl;
            return;
        }
        int a = map[name1];
        int b = map[name2];
        g_node* leafa = new g_node(name2);
        g_node* leafb = new g_node(name1);
        put(list[a], leafa);
        put(list[b], leafb);
        cout << "---Both are friends now ---" << endl;
    }
    void list_friends(string name) {
        if (map.find(name) == map.end()) {
            cout << " --- Username does not exist ---" << endl;
            return;
        }
        cout << " ---Friends of " << name << " are - ";
        int a = map[name];
        g_node* temp = list[a]->next;
        while (temp != NULL) {
            cout << temp->name << "  ";
            temp = temp->next;
        }
        cout << endl;
    }
    void suggest_friends(string name, int N) {
        if (map.find(name) == map.end()) {
            cout << " --- Username does not exist ---" << endl;
            return;
        }
        if (N <= 0) {
            cout << "--- No friend suggested ---" << endl;
            return;
        }
        int user_idx = map[name];
        queue<g_node*> q;
        unordered_map<string, int> mutual_friends_count;
        unordered_map<string, bool> excluded;
        excluded[name] = true;
        g_node* temp = list[user_idx]->next;
        while (temp != NULL) {
            excluded[temp->name] = true;
            int friend_idx = map[temp->name];
            q.push(list[friend_idx]);
            temp = temp->next;
        }

        while (!q.empty()) {
            g_node* current_friend_head = q.front();
            q.pop();
            g_node* fof_node = current_friend_head->next;
            while (fof_node != NULL) {
                if (excluded.find(fof_node->name) == excluded.end()) {
                    mutual_friends_count[fof_node->name]++;
                }
                fof_node = fof_node->next;
            }
        }

        vector<pair<int, string>> suggestions;
        // for (auto const& [username, count] : mutual_friends_count) {
        //     suggestions.push_back({count, username});
        // }
        for (auto const& pair : mutual_friends_count) {
            string username = pair.first;
            int count = pair.second;
            suggestions.push_back({count, username});
        }
        sort(suggestions.begin(), suggestions.end(), [](const pair<int, string>& a, const pair<int, string>& b) {
            if (a.first != b.first) {
                return a.first > b.first; 
            }
            return a.second < b.second; 
        });
        cout << " --- Suggested friends for " << name << ": ";
        cout.flush();
        int count = 0;
        for (const auto& suggestion : suggestions) {
            if (count >= N) break;
            cout << suggestion.second << " (" << suggestion.first << " mutual friends) ";
            count++;
        }
        if (count == 0) {
            cout << "None";
        }
        cout << endl;
    }
    void dos(string name1, string name2) {
        if (map.find(name1) == map.end() || map.find(name2) == map.end()) {
            cout << " --- Username does not exist ---" << endl;
            return;
        }

        g_node* divider = NULL;
        int a = map[name1];
        int i = 1;
        queue<g_node*> q;
        unordered_map<string, int> done;
        g_node* temp = list[a]->next;

        while (temp != NULL) {
            if (temp->name == name2) {
                cout << "--- Degree of separation is " << i << " ---" << endl;
                return;
            }
            int a = map[temp->name];
            q.push(list[a]);
            done[temp->name] = 1;
            temp = temp->next;
        }
        q.push(divider);
        i++;
        while (!q.empty()) {
            if (q.front() == divider) {
                i++;
                q.pop();
                if (q.size() != 0) q.push(divider);
                else break;
            } else {
                g_node* f = q.front()->next;
                while (f != NULL) {
                    if (f->name == name2) {
                        cout << "--- Degree of separation is " << i << " ---" << endl;
                        return;
                    } else if (done.find(f->name) == done.end()) {
                        int b = map[f->name];
                        q.push(list[b]);
                        done[f->name] = 1;
                    }
                    f = f->next;
                }
                q.pop();
            }
        }
        cout << "--- There does not exist any type of connection between them ---" << endl;
    }
    void add_post(string name, string content) {
        if (map.find(name) == map.end()) {
            cout << " --- Username does not exist ---" << endl;
            return;
        }
        int a = map[name];
        int timestamp = getCurrentTimeInt();
        post_v[a].insert(timestamp, content);
        cout << "--- Content uploaded successfully---" << endl;
    }
    void outpost(string name, int n) {
        if(n == -1){
            n = list.size();
        }
        if (map.find(name) == map.end()) {
            cout << " --- Username does not exist ---" << endl;
            return;
        }
        int a = map[name];
        cout << "--- Recently uploaded contents are ---" << endl;
        Node* root = post_v[a].r();
        post_v[a].postorderTraversal(root, n);
        cout << "---Done---" << endl;
    }
};

#endif
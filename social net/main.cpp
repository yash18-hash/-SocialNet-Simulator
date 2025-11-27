#include "LA2.cpp"
#include <sstream>
using namespace std;

int main() {
    network net;
    string line;

    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);

        string cmd;
        ss >> cmd;

        if (cmd == "ADD_USER") {
            string username;
            ss>>username;
            transform(username.begin(), username.end(), username.begin(), ::tolower);
            net.add_user(username);
        }
        else if (cmd == "ADD_FRIEND") {
            string u1, u2;
            ss >> u1 >> u2;
            transform(u1.begin(), u1.end(), u1.begin(), ::tolower);
            transform(u2.begin(), u2.end(), u2.begin(), ::tolower);
            net.add_friend(u1, u2);
        }
        else if (cmd == "ADD_POST") {
            string username;
            ss >> username;
            transform(username.begin(), username.end(), username.begin(), ::tolower);
            string rest;
            getline(ss, rest);

            if (!rest.empty() && rest[0] == ' ')
                rest.erase(0, 1);

            size_t q1 = rest.find('"'), q2 = rest.rfind('"');
            string post_content;
            transform(post_content.begin(), post_content.end(), post_content.begin(), ::tolower);

            if (q1 != string::npos && q2 != string::npos && q2 > q1) {
                post_content = rest.substr(q1 + 1, q2 - q1 - 1);
            } else {
                post_content = rest;
            }
            net.add_post(username, post_content);
        }
        
        else if (cmd == "LIST_FRIENDS") {
            string username;
            ss >> username;
            transform(username.begin(), username.end(), username.begin(), ::tolower);
            net.list_friends(username);
        }
        else if (cmd == "DEGREES_OF_SEPARATION") {
            string u1, u2;
            ss>>u1>>u2;
            transform(u1.begin(), u1.end(), u1.begin(), ::tolower);
            transform(u2.begin(), u2.end(), u2.begin(), ::tolower);
            cout<<net.degree_of_seperation(u1, u2) << endl;
        }
        else if(cmd=="SUGGEST_FRIENDS"){
            string username;
            int n;
            ss>>username>>n;
            transform(username.begin(), username.end(), username.begin(), ::tolower);
            net.suggest_friends(username,n);
        }
        else if (cmd == "OUTPUT_POSTS") {
            string username;
            int n;
            ss >> username >> n;
            transform(username.begin(), username.end(), username.begin(), ::tolower);
            net.output_posts(username, n);
            cout<<endl;
        }
        else if(cmd=="EXIT"){
            return 0;
        }
    }
}
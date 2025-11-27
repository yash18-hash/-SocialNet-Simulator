#include<iostream>
#include <unordered_map>
#include <vector>
#include<string>
#include <algorithm>
#include <queue>
#include <ctime>
#include <climits>

using namespace std;

class Node{
    public:
    int height;
    time_t t;
    string content;
    Node *left, *right;
    public:
    Node(time_t t,string content){
        height=0;
        this->t=t;
        this->content=content;
        left=right=nullptr;
    }
    Node(string content){
        height=0;
        this->t=time(0);
        this->content=content;
        left=right=nullptr;
    }
};


class avl{
    public:
    Node* root;
    avl(){
        root=nullptr;
    }
    int height(Node* node){
        if(node){
            return node->height;
        }
        return -1;
    }
    Node* rightrotate(Node* node){
        Node* x=node->left;
        Node* y=x->right;

        x->right=node;
        node->left=y;

        node->height=1+max(height(node->left),height(node->right));
        x->height=1+max(height(x->left),height(x->right));
        
        return x;
    }

    Node* leftrotate(Node* node){
        Node* x=node->right;
        Node* y=x->left;

        x->left=node;
        node->right=y;

        node->height=1+max(height(node->left),height(node->right));
        x->height=1+max(height(x->left),height(x->right));

        return x;
    }

    int balance(Node* node){
        return height(node->left)-height(node->right);
    }

    Node* insert(Node* node,time_t time,string content){
        if(node==nullptr){
            return new Node(time,content);
        }
        else if(time>node->t){
            node->right=insert(node->right,time,content);
        }
        else if(time<node->t){
            node->left=insert(node->left,time,content);
        }
        else{
            return node;
        }

        node->height=1+max(height(node->left),height(node->right));

        int b=balance(node);

        if(b>1 and time<node->left->t){
            return rightrotate(node);
        }
        if(b>1 and time>node->left->t){
            node->left=leftrotate(node->left);
            return rightrotate(node);
        }
        if(b<-1 and time>node->right->t){
            return leftrotate(node);
        }
        if(b<-1 and time<node->right->t){
            node->right=rightrotate(node->right);
            return leftrotate(node);
        }

        return node;
    }

    void output(Node* node,int N,int& count){
        if(node==nullptr || count >= N){
            return;
        }
        output(node->right,N,count);
        if(count>=N){
            return;
        }
        cout<<node->content<<" ";
        count++;
        output(node->left,N,count);
    }
};


class user{
    public:
    avl* post;
    string username;
    vector<string> friends;
    user(string username){
        this->username=username;
        post=new avl();
    }
};


class network{
    private:
    
    unordered_map<string,user*> mp;
    public:
    void add_user(string username){
        if(mp.count(username)){
            cout<<"User already exists"<<endl;
            return;
        }
        mp[username]=new user(username);
        cout<<"User added"<<endl;
    }
    void add_friend(string username1,string username2){
        if(username1==username2){
            cout<<"invalid"<<endl;
            return;
        }
        if(!mp.count(username1) or !mp.count(username2)){
            cout<<"invalid"<<endl;
            return;
        }
        mp[username1]->friends.push_back(username2);
        mp[username2]->friends.push_back(username1);
        cout<<"Friend added"<<endl;
    }
    void list_friends(string username){
        if(!mp.count(username)){
            return;
        }
        vector<string> s;
        for(auto &x:mp[username]->friends){
            s.push_back(x);
        }
        sort(s.begin(),s.end());
        for(auto &x:s){
            cout<<x<<" ";
        }
        cout<<endl;
    }
    int degree_of_seperation(string username1,string username2){
        queue<string> visit;
        unordered_map<string,int> visited;
        visit.push(username1);
        visited[username1]=0;
        while(!visit.empty()){
            string f=visit.front();
            visit.pop();
            for(auto &x:mp[f]->friends){
                if(!visited.count(x)){
                    visit.push(x);
                    visited[x]=visited[f]+1;
                    if(x==username2){
                        return visited[x];
                    }
                }
            }
        }
        return -1;
    }
    void suggest_friends(string username, int n) {
        if(!mp.count(username)){
            cout<<"User doesnt exits"<<endl;
            return;
        }
        if(n==0) return;
        unordered_map<string, int> fof; 
        unordered_map<string, int> f;   

       
        for (auto &x : mp[username]->friends)
            f[x]++;

       
        for (auto &friend_name : mp[username]->friends) {
            for (auto &y : mp[friend_name]->friends) {
                if (y != username && !f.count(y)) {
                    fof[y]++;
                }
            }
        }

        
        vector<pair<string, int>> v(fof.begin(), fof.end());

        sort(v.begin(), v.end(), [](const auto &a, const auto &b) {
            if (a.second == b.second)
                return a.first < b.first;
            return a.second > b.second;
        });

        int count = 0;
        for (auto &p : v) {
            if (n != -1 && count >= n) break;
            cout << p.first << " ";
            count++;
        }
        cout << endl;
    }

    void add_post(string username,string post_content){
        if(!mp.count(username)){
            cout<<"User doesnt exits"<<endl;
            return;
        }
        time_t t= time(0);
        mp[username]->post->root=mp[username]->post->insert(mp[username]->post->root,t,post_content);
        cout<<"Post added"<<endl;
    }
    void output_posts(string username,int n){
        if(!mp.count(username)){
            cout<<"User doesnt exits"<<endl;
            return;
        }
        int count=0;
        if(n==-1){
            mp[username]->post->output(mp[username]->post->root,INT_MAX,count);
        }
        else{
            mp[username]->post->output(mp[username]->post->root,n,count);
        }
    }

};
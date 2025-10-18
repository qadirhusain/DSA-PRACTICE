#include<bits/stdc++.h>
using namespace std;

void print(set<string> &s){
    cout << "Printing all the values of the set : " << endl;
    for(string val : s){
        cout << val << " ";
    }
    cout << endl;
}

int main(){
    set<string> s;
    s.insert("Qadir");
    s.insert("Abbas");
    s.insert("Nimra");

    print(s);

    auto it = s.find("Qadir");

    if (it != s.end())
    {
        cout << (*it);
    }
    

    return 0;
}
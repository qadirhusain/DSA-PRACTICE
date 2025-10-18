#include <iostream>
#include<string>
#include <map>
using namespace std;

int main()
{
    map<char, int> m;
    cout << "Enter the string : " << endl;
    string str;
    getline(cin, str);

    cout << "Enter the strings to be executed " << endl;
    for (char ch : str)
    {
        m[ch]++;
    }

    map<char, int>::iterator it;

    for(it = m.begin(); it != m.end(); ++it){
        cout << it->first << " " << it->second << endl;
    }

    auto it2 = m.find('Q');

    if (it2 != m.end())
    {
        cout << "Value of " << it2->first << " is : " << it2->second << endl;
    }
    

    return 0;
}
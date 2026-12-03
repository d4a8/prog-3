#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>
#include <sstream>

using namespace std;

bool isoperator(string c)
{
    if (c=="+" || c=="-" || c=="*" || c=="/") return true;
    return false;
}

int main()
{
    string x;
    getline (cin, x);

    stringstream ss(x);
    vector<string> ops;
    string op;

    while (ss >> op) ops.push_back(op);
    reverse(ops.begin(), ops.end());

    stack<int> s;

    for (int i=0; i<ops.size(); i++)
    {
        if (!isoperator(ops[i])) s.push(stoi(ops[i]));
        else if (isoperator(ops[i]))
        {
            int b=s.top();
            s.pop();
            int a=s.top();
            s.pop();

            if (ops[i] == "+") b += a;
            if (ops[i] == "-") b -= a;
            if (ops[i] == "*") b *= a;
            if (ops[i] == "/") b /= a;

            s.push(b);
        }
    }

    cout << s.top();

    return 0;
}
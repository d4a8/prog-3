#include <iostream>
#include <stack>

using namespace std;

bool isoperator(char c)
{
    if (c=='+' || c=='-' || c=='*' || c=='/') return true;
    return false;
}

int main()
{
    string x;
    cin >> x;

    stack<int> brackets;
    stack<int> operations;

    string a, b;
    for (int i=0; i<x.size(); i++)
    {
        if (x[i]=='(' || x[i]==')') a.push_back(x[i]);
        else
        {
            if (isoperator(x[i])) b.push_back(x[i]);
            else if (i == 0 || x[i-1] == '(' || isoperator(x[i-1])) b.push_back(x[i]);
        }
    }
    
    for (int i=0; i<a.size(); i++)
    {
        if (a[i]=='(') brackets.push(1);
        else if (brackets.empty())
        {
            cout << "Greska";
            return 0;
        }
        else brackets.pop();
    }

    for (int i=0.; i<b.size(); i++)
    {
        if (i==0)
        {
            if (isoperator(b[i]))
            {
                cout << "Greska";
                return 0;
            }
        }
        else
        {
            if (isoperator(b[i])) operations.push(1);
            else if (operations.empty())
            {
                cout << "Greska";
                return 0;
            }
            else operations.pop();
        }
    }



    if (!brackets.empty() || !operations.empty())
    {
        cout << "Greska 4";
        return 0;
    }

    cout << "Tocno";

    return 0;
}
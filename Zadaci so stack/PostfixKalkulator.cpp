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
    getline(cin, x);

    stack<int> s;

    for (int i=0; i<x.size(); i++)
    {
        if (!isoperator(x[i]))
        {
            int a=0;
            while (i<x.size() && x[i]!=' ')
            {
                a=a*10+(x[i]-'0');
                i++;
            }

            s.push(a);
        }
        else if (isoperator(x[i]))
        {
            int a=s.top();
            s.pop();
            int b=s.top();
            s.pop();

            if (x[i] == '+') b += a;
            if (x[i] == '-') b -= a;
            if (x[i] == '*') b *= a;
            if (x[i] == '/') b /= a;

            s.push(b);
        }
    }

    cout << s.top();

    return 0;
}
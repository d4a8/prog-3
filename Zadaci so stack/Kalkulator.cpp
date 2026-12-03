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

    stack<int> s;
    char op='p';
    int a=0;

    for (int i=0; i<x.size(); i++)
    {
        if (isoperator(x[i]))
        {
            if (op == 'p') s.push(a);
            op=x[i];
            a=0;
        }
        else
        {
            a=a*10+(x[i]-'0');

            if (op != 'p' && i+1<x.size() && isoperator(x[i+1]))
            {
                if (op=='*' || op=='/')
                {
                    int b=s.top();
                    s.pop();

                    if (op=='*') b *= a;
                    if (op=='/') b /= a;

                    s.push(b);
                }
                else
                {
                    if (op=='+') s.push(a);
                    if (op=='-') s.push(-a);
                }
                a=0;
            }
        }
    }

    if (op != 'p')
    {
        if (op=='*' || op=='/')
        {
            int b=s.top();
            s.pop();

            if (op=='*') b *= a;
            if (op=='/') b /= a;

            s.push(b);
        }
        else
        {
            if (op=='+') s.push(a);
            if (op=='-') s.push(-a);
        }
    }

    int result=0;

    while (!s.empty())
    {
        result+=s.top();
        s.pop();
    }

    cout << result;

    return 0;
}
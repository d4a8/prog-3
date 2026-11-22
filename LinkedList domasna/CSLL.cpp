#include <climits>
#include <iostream>

using namespace std;

struct SLLNode
{
    int data;
    SLLNode* next = nullptr;

    SLLNode(int d, SLLNode* n = nullptr):data(d),next(n){}
};

struct CSLL
{
    SLLNode *start;

    CSLL():start(nullptr){}

    ~CSLL()
    {
        if (!start) return;

        if (start -> next == start)
        {
            delete start;
            return;
        }

        SLLNode *p = start;

        while (p -> next != start) p = p -> next;
        p -> next = nullptr;

        while (start)
        {
            SLLNode *temp = start;
            start = start -> next;
            delete temp;
        }
    }

    void print()
    {
        if (!start)
        {
            cout << "Empty";
            return;
        }

        SLLNode *p = start;
        do
        {
            cout << p->data << "->";
            p = p->next;
        }while (p != start);

        cout << "Start";
    }

    bool addNode(int data, int index = INT_MAX)
    {
        if (index < 0) return false;

        SLLNode *n = new SLLNode(data);

        if(!start)
        {
            start = n;
            n -> next = n;
            return true;
        }

        if (!index)
        {
            SLLNode *p = start;
            while (p -> next != start) p = p -> next;

            n -> next = start;
            p -> next = n;
            start = n;

            return true;
        }

        SLLNode *p = start;
        int c= 0;

        while (c < index && p -> next != start) {p = p -> next; c++;}
        n -> next = p -> next;
        p -> next = n;

        return true;
    }

    bool removeNode(int index)
    {
        if (!start || index < 0) return false;

        if (!index)
        {
            SLLNode *p = start;
            if (p -> next == p)
            {
                delete p;
                start = nullptr;
                return true;
            }

            while (p -> next != start) p = p -> next;

            SLLNode *temp = p -> next;
            p -> next = temp -> next;
            start = temp -> next;
            delete temp;

            return true;
        }

        SLLNode *p = start;
        int c = 0;
        while (c < index - 1 && p -> next !=start)
        {
            p = p -> next;
            c++;
        }
        if ( c< index - 1 || p -> next == start) return false;

        SLLNode *temp = p -> next;
        p -> next = temp -> next;
        delete temp;

        return true;
    }

    int removeValue(int n, bool removeAll=false)
    {
        if (!start) return 0;

        int c = 0;
        while (start -> data == n)
        {
            SLLNode *p = start;
            if (p -> next == p)
            {
                delete p;
                start = nullptr;
                c++;

                if (!removeAll) return 1;
                return c;
            }

            while (p -> next != start) p = p -> next;

            SLLNode *temp = p -> next;
            p -> next = temp -> next;
            start = temp -> next;
            delete temp;
            c++;

            if (!removeAll) return 1;
        }

        if (!start) return c;

        SLLNode *prev = start;
        SLLNode *p = start -> next;

        while (p != start)
        {
            if (p -> data == n)
            {
                prev -> next = p -> next;
                SLLNode *temp = p;
                p = p -> next;
                delete temp;
                c++;

                if (!removeAll) return 1;
            }
            else
            {
                prev = p;
                p = p -> next;
            }
        }

        return c;
    }

    SLLNode* findIndex(int index)
    {
        if (index < 0 || !start) return nullptr;
        if (index == 0) return start;

        int c = 0;
        SLLNode *p = start;

        do
        {
            c++;
            p = p -> next;
        } while (c != index && p != start);
        if (p == start) return nullptr;

        return p;
    }

    SLLNode* findValue(int n)
    {
        if (!start) return nullptr;
        if (start -> data == n) return start;

        SLLNode *p = start;

        do p = p -> next;
        while (p -> data != n && p != start);
        if (p == start) return nullptr;

        return p;
    }
};

int main (int argc, char *argv[])
{
    int d, sizex;
    cout << "Number of elements in the array: ";
    cin >> sizex;

    CSLL x;
    cout << "Elements of the array: ";
    for (int i = 0; i < sizex; i++)
    {
        int temp;
        cin >> temp;
        x.addNode(temp);
    }

    cout << "Value of d: ";
    cin >> d;
    while (d < 0)
    {
        cout << "Positive value of d: ";
        cin >> d;
    }
    d %= sizex;

    if (!d) {x.print(); return 0;}

    x.start = x.findIndex(sizex - d);
    x.print();

    return 0;
}
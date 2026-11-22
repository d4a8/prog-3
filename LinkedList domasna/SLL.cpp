#include <climits>
#include <iostream>

using namespace std;

struct SLLNode
{
    int data;
    SLLNode* next = nullptr;

    SLLNode(int d, SLLNode* n = nullptr):data(d),next(n){}
};

struct SLL
{
    SLLNode *start;

    SLL():start(nullptr){}

    ~SLL()
    {
        while (start)
        {
            SLLNode *p = start;
            start = start -> next;
            delete p;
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
        while (p)
        {
            cout << p->data << "->";
            p = p->next;
        }
        cout << "Null";
    }

    bool addNode(int data, int index = INT_MAX)
    {
        if (index < 0) return false;

        SLLNode *n = new SLLNode(data);

        if (!index || !start)
        {
            n -> next = start;
            start = n;
            return true;
        }

        SLLNode *p = start;
        int counter = 0;
        while (p->next && counter<index)
        {
            p = p->next;
            counter++;
        }

        n->next = p->next;
        p->next = n;
        return true;
    }

    bool removeNode(int index)
    {
        if (!start || index < 0) return false;

        if (!index)
        {
            SLLNode *temp = start;
            start = start -> next;
            delete temp;

            return true;
        }

        SLLNode *p = start;
        int counter = 0;

        while (p->next && counter<index - 1)
        {
            p = p->next;
            counter++;
        }

        if (!p -> next) return false;

        SLLNode *temp = p -> next;
        p->next = p->next->next;
        delete temp;

        return true;
    }

    int removeValue(int n, bool removeAll=false)
    {
        int c = 0;
        while (start && start -> data == n)
        {
            SLLNode *temp = start;
            start = start -> next;
            delete temp;
            c++;

            if (!removeAll) return 1;
        }

        if (!start) return c;

        SLLNode *prev = start;
        SLLNode *p = start -> next;

        while (p)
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

        int c = 0;
        SLLNode *p = start;

        while (c != index)
        {
            c++;
            p = p -> next;

            if (!p) return p;
        }

        return p;
    }

    SLLNode* findValue(int n)
    {
        if (!start) return nullptr;
        SLLNode *p = start;
        while (p -> data != n)
        {
            p = p -> next;
            if (!p) return nullptr;
        }

        return p;
    }
};

int main (int argc, char *argv[])
{
    int d, sizex;
    cout << "Number of elements in the array: ";
    cin >> sizex;

    SLL x;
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


    SLLNode* start = x.findIndex(0);
    SLLNode* last = x.findIndex(sizex - 1);
    SLLNode* newstart = x.findIndex(sizex - d);
    SLLNode* newlast = x.findIndex(sizex - d - 1);

    last -> next = start;
    newlast -> next = nullptr;
    x.start = newstart;

    x.print();

    return 0;
}
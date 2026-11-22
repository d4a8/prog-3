#include <climits>
#include <iostream>

using namespace std;

struct DLLNode
{
    int data;
    DLLNode* next = nullptr;
    DLLNode* prev = nullptr;

    DLLNode(int d, DLLNode* n = nullptr, DLLNode* p = nullptr):data(d), next(n), prev(p){}
};

struct DLL
{
    DLLNode *start;

    DLL():start(nullptr){}

    ~DLL()
    {
        while (start)
        {
            DLLNode *p = start;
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

        DLLNode *p = start;
        cout << "Null<->";
        while (p)
        {
            cout << p->data << "<->";
            p = p->next;
        }
        cout << "Null";
    }

    bool addNode(int data, int index = INT_MAX)
    {
        if (index < 0) return false;

        DLLNode *n = new DLLNode(data);

        if (!index || !start)
        {
            n -> next = start;
            n -> prev = nullptr;
            if (start) n -> next -> prev = n;
            start = n;
            return true;
        }

        DLLNode *p = start;
        int counter = 0;
        while (p->next && counter<index)
        {
            p = p->next;
            counter++;
        }

        if (!p -> next)
        {
            n -> next = nullptr;
            p -> next = n;
            n -> prev = p;

            return true;
        }

        n -> next = p -> next;
        p -> next -> prev = n;
        n -> prev = p;
        p -> next = n;

        return true;
    }

    bool removeNode(int index)
    {
        if (!start || index < 0) return false;

        if (!index)
        {
            DLLNode *temp = start;

            if (!start -> next)
            {
                start = nullptr;
                delete temp;
                return true;
            }

            start = start -> next;
            start -> prev = nullptr;
            delete temp;

            return true;
        }

        DLLNode *p = start;
        int counter = 0;

        while (p->next && counter<index - 1)
        {
            p = p->next;
            counter++;
        }

        if (!p -> next) return false;

        DLLNode *temp = p -> next;

        if (!temp -> next)
        {
            p -> next = nullptr;
            delete temp;
            return true;
        }

        p -> next = p -> next -> next;
        p -> next -> prev = p;
        delete temp;

        return true;
    }

    int removeValue(int n, bool removeAll=false)
    {
        int c = 0;
        while (start && start -> data == n)
        {
            DLLNode *temp = start;
            if (!start -> next)
            {
                start = nullptr;
                delete temp;
                c++;

                if (!removeAll) return 1;
                return c;
            }

            start = start -> next;
            start -> prev = nullptr;
            delete temp;
            c++;

            if (!removeAll) return 1;
        }

        if (!start) return c;

        DLLNode *prev = start;
        DLLNode *p = start -> next;

        while (p)
        {
            if (p -> data == n)
            {
                prev -> next = p -> next;
                if (p -> next) p -> next -> prev = prev;

                DLLNode *temp = p;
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

    DLLNode* findIndex(int index)
    {
        if (index < 0 || !start) return nullptr;

        int c = 0;
        DLLNode *p = start;

        while (c != index)
        {
            c++;
            p = p -> next;

            if (!p) return p;
        }

        return p;
    }

    DLLNode* findValue(int n)
    {
        if (!start) return nullptr;
        DLLNode *p = start;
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

    DLL x;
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

    DLLNode* start = x.findIndex(0);
    DLLNode* last = x.findIndex(sizex - 1);
    DLLNode* newstart = x.findIndex(sizex - d);
    DLLNode* newlast = x.findIndex(sizex - d - 1);

    last->next = start;
    start->prev = last;

    newlast->next = nullptr;
    newstart->prev = nullptr;

    x.start = newstart;

    x.print();

    return 0;
}
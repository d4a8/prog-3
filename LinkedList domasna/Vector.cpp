#include <iostream>
#include <vector>

using namespace std;

int main()
{
    int d, sizex;
    cout << "Number of elements in the array: ";
    cin >> sizex;

    vector <int> x(sizex);
    cout << "Elements of the array: ";
    for (int i = 0; i < sizex; i++) cin >> x[i];

    cout << "Value of d: ";
    cin >> d;
    while (d < 0)
    {
        cout << "Positive value of d: ";
        cin >> d;
    }
    d %= sizex;

    vector <int> a(d);
    for (int i = sizex - d, j = 0; i < sizex; i++, j++) a[j] = x[i];
    for (int i = sizex - 1; i >= d; --i) x[i] = x[i-d];
    for (int i = 0; i < d; i++) x[i] = a[i];

    cout << "Result: ";
    for (int i = 0; i < sizex; i++) cout << x[i] << " ";

    return 0;
}
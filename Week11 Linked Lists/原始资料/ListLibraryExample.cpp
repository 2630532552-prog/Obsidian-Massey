#include <iostream>
#include <list>
using namespace std;

void displaylist(list<int> l);

list<int> mylist;

int main()
{
    for (int i = 0; i < 10; i++)
    {
        mylist.push_back(i);
    }

    displaylist(mylist);
}

void displaylist(list<int> l)
{

    /// approach 1: ranged for loop
    for (int n : l)
    {
        cout << n << ", ";
    }

    /// approach 2: using iterator to traverse throuth the list
    // list<int>::iterator ptr;
    // for (ptr = l.begin(); ptr != l.end(); ptr++) {
    //   cout << *ptr << ", ";
    // }

    cout << endl;
}
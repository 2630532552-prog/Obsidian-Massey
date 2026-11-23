#include <iostream>
#include <stack>
#include <vector>
#include <string>
using namespace std;

//// create our own customized stack class
class stack_class
{
private:
    // for array
    //  WARNING: this stack cannot hold more than 1000 items
    int total;
    string items[1000];

    // for vector
    // vector<string> items;

public:
    void push(string num);
    void pop();
    string top();
    bool empty();
    // include some other methods here
};

void displayandempty();
stack_class mystack; // using stack_class to create a stack
stack<string> mystack; // using stack in <stack> library

int main()
{
    string ch;
    while (ch != "?")
    {
        cout << "Enter a string (? to stop) ";
        getline(cin, ch);
        if (ch != "?")
        {
            mystack.push(ch);
        }
    }
    displayandempty();
}

void displayandempty()
{
    string k;
    cout << "\nThe data in reverse order:\n";
    while (mystack.empty() != true)
    {
        k = mystack.top();
        cout << k << ", ";
        mystack.pop();
    }
    cout << endl;
    cout << "All items have now been removed from the stack\n";
}

void stack_class::push(string num)
{
    // for array
    items[total] = num;
    total++;

    // for vector
    // items.push_back(num);
}

void stack_class::pop()
{
    // for array
    total = total - 1;

    // for vector
    // items.pop_back();
}

string stack_class::top()
{
    // for array
    string topv = items[total - 1];

    // for vector
    //  int i = items.size();
    //  string topv = items.at(i-1); // or string topv = items[i-1];

    return topv;
}

bool stack_class::empty()
{
    // for array
    if (total > 0)
    {
        return false;
    }
    else
    {
        return true;
    }

    // for vector
    //  int s = items.size();
    //  if(s>0){ return false;}
    //  else{ return true;}
}
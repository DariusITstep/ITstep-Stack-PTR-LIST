#include <iostream>
#include "Stack.h"

using namespace std;

int main()
{
    // DEFAULT STACK
    Stack<int> s1;

    cout << "EMPTY STACK:\n";
    s1.show();

    // PUSH
    s1.push(10);
    s1.push(20);
    s1.push(30);

    cout << "\nAFTER PUSH:\n";
    s1.show();

    // TOP
    cout << "\nTOP ELEMENT: "
        << s1.top() << endl;

    // POP
    s1.pop();

    cout << "\nAFTER POP:\n";
    s1.show();

    // SIZE
    cout << "\nSIZE: " << s1.getSize() << endl;

    // EMPTY CHECK
    cout << "\nISEMPTY: " << (s1.isEmpty() ? "YES" : "NO") << endl;

    // COPY CONSTRUCTOR
    Stack<int> s2(s1);

    cout << "\nCOPY CONSTRUCTOR STACK:\n";
    s2.show();

    // CHANGE ORIGINAL
    s1.push(999);

    cout << "\nORIGINAL AFTER CHANGE:\n";
    s1.show();

    cout << "\nCOPY MUST STAY SAME:\n";
    s2.show();

    // COPY ASSIGNMENT
    Stack<int> s3;

    s3 = s1;

    cout << "\nCOPY ASSIGNMENT STACK:\n";
    s3.show();

    // MOVE CONSTRUCTOR
    Stack<int> s4(std::move(s1));

    cout << "\nMOVE CONSTRUCTOR STACK:\n";
    s4.show();

    cout << "\nOLD STACK AFTER MOVE:\n";
    s1.show();

    // MOVE ASSIGNMENT
    Stack<int> s5;

    s5.push(1);
    s5.push(2);

    cout << "\nBEFORE MOVE ASSIGNMENT:\n";
    s5.show();

    s5 = std::move(s4);

    cout << "\nAFTER MOVE ASSIGNMENT:\n";
    s5.show();

    cout << "\nMOVED-FROM STACK:\n";
    s4.show();

    // CLEAR
    s5.clear();

    cout << "\nAFTER CLEAR:\n";
    s5.show();

    return 0;
}
#include <iostream>
#include "polynomial.h"
using namespace std;

int main() {
    Polynomial p1;
    p1.insertTerm(3, 4);
    p1.insertTerm(2, 2);
    p1.insertTerm(-1, 1);
    p1.insertTerm(5, 0);
    cout << "p1: " << p1.toString() << endl;

    Polynomial p2;
    p2.insertTerm(1, 4);
    p2.insertTerm(1, 0);
    cout << "p2: " << p2.toString() << endl;
    Polynomial p3;
    p3.insertTerm(2, 1);
    cout << "p3: " << p3.toString() << endl;

    Polynomial sum   = p1.add(p2);
    Polynomial prod  = sum.multiply(p3);
    Polynomial deriv = p1.derivative();


    cout << "sum of p1 and p2: "      << sum.toString()   << endl;
    cout << "product of sum and p3: " << prod.toString()  << endl;
    cout << "derivative of p1: "      << deriv.toString() << endl;

 
    return 0;
}
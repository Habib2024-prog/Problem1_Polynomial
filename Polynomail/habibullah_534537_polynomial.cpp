#include <iostream>
#include "polynomial.h"
#include <map>
#include <sstream>
#include <string>
using namespace std;

// Term structure for linked list
struct Term {
    int coefficient;
    int exponent;
    Term* next;
    Term(int c, int e) : coefficient(c), exponent(e), next(nullptr) {}
};


// Implementation class to hold the linked list of terms
class Polynomial_imp {
public:

    Term* head;
     Polynomial_imp() : head(nullptr) {}

    ~Polynomial_imp()  { 
        while (head) {
            Term* tmp = head;
            head = head->next;
            delete tmp;
        }
     }


    };


    // Static map to hold the implementation details
    static std::map<const Polynomial*, Polynomial_imp*> impl;


    // Factory function to create a Polynomial instance
    void Polynomial::insertTerm(int coeff, int exp)  {
          if (!impl[this]) impl[this] = new Polynomial_imp();
          Term*& head = impl[this]->head;

        if (coeff == 0) return;

        if (!head || exp > head->exponent) {
            Term* newTerm = new Term(coeff, exp);
            newTerm->next = head;
            head = newTerm;
            return;
        }
        Term* loc = head;
        Term* pre = nullptr;
        while (loc && loc->exponent > exp) {
            pre = loc;
            loc = loc->next;
        }
        if (loc && loc->exponent == exp) {
            loc->coefficient += coeff;
            if (loc->coefficient == 0) {
                if (pre) pre->next = loc->next;
                else head = loc->next;
                delete loc;
            }
        } else {
            Term* newTerm = new Term(coeff, exp);
            newTerm->next = loc;
            if (pre) pre->next = newTerm;
            else head = newTerm;
        }
    }
    // Convert polynomial to string
    std::string Polynomial::toString() const {

        if (!impl.at(this) || !impl.at(this)->head)
        {
             return "0";
        }

        Term* head = impl.at(this)->head;
       
        std::ostringstream out;
        bool first = true;
        for (Term* cur = head; cur; cur = cur->next) {
            int coef = cur->coefficient;
            int exp = cur->exponent;
            if (coef > 0 && !first) out << "+";
            if (coef < 0) out << "-";
            int absCoef = std::abs(coef);
            if (exp == 0) out << absCoef;
            else {
                if (absCoef != 1) out << absCoef;
                out << "x";
                if (exp != 1) out << "^" << exp;
            }
            first = false;
        }
        return out.str();
    }
    // Add two polynomials
    Polynomial Polynomial::add(const Polynomial& other) const  {

         Polynomial result;
         Term* p1 = impl.at(this)->head;
         Term* p2 = impl.at(&other)->head;
      
        while (p1 || p2) {
            if (p2 == nullptr || (p1 && p1->exponent > p2->exponent)) {
                result.insertTerm(p1->coefficient, p1->exponent);
                p1 = p1->next;
            } else if (p1 == nullptr || (p2 && p2->exponent > p1->exponent)) {
                result.insertTerm(p2->coefficient, p2->exponent);
                p2 = p2->next;
            } else {
                int sum = p1->coefficient + p2->coefficient;
                result.insertTerm(sum, p1->exponent);
                p1 = p1->next;
                p2 = p2->next;
            }
        }
        return result;
    }
    // Multiply two polynomials
    Polynomial Polynomial::multiply(const Polynomial& other) const {

        Polynomial result;
        for (Term* p = impl.at(this)->head; p; p = p->next) {
            for (Term* q = impl.at(&other)->head; q; q = q->next) {
                result.insertTerm(p->coefficient * q->coefficient, p->exponent + q->exponent);
            }
        }
        return result;
    }

    // Derivative of the polynomial
    Polynomial Polynomial::derivative() const  {
        Polynomial result;
        Term* head = impl.at(this)->head;

        for (Term* p = head; p; p = p->next) {
            if (p->exponent > 0) {
                result.insertTerm(p->coefficient * p->exponent, p->exponent - 1);
            }
        }
        return result;
       
    }





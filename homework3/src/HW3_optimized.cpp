#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class CircularListWithHeader;
template <class T> class Polynomial;

template <class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
    friend class CircularListWithHeader<T>;
    template <class U> friend class Polynomial;
public:
    ChainNode() : data(), link(NULL) {}
    ChainNode(const T& element, ChainNode<T>* next = NULL)
        : data(element), link(next) {}
private:
    T data;
    ChainNode<T>* link;
};

template <class T>
class ChainIterator {
public:
    ChainIterator(ChainNode<T>* startNode = NULL) : current(startNode) {}

    T& operator*() const { return current->data; }
    T* operator->() const { return &current->data; }

    ChainIterator& operator++() {
        if (current != NULL) current = current->link;
        return *this;
    }

    ChainIterator operator++(int) {
        ChainIterator old(*this);
        ++(*this);
        return old;
    }

    bool operator==(const ChainIterator& right) const {
        return current == right.current;
    }
    bool operator!=(const ChainIterator& right) const {
        return current != right.current;
    }
    operator bool() const { return current != NULL; }

private:
    ChainNode<T>* current;
};

template <class T>
class Chain {
public:
    typedef ChainIterator<T> iterator;

    Chain() : first(NULL), last(NULL) {}
    Chain(const Chain&) = delete;
    Chain& operator=(const Chain&) = delete;

    ~Chain() { Clear(); }

    void Clear() {
        while (first != NULL) {
            ChainNode<T>* node = first;
            first = first->link;
            delete node;
        }
        last = NULL;
    }

    void InsertBack(const T& element) {
        ChainNode<T>* node = new ChainNode<T>(element);
        if (first == NULL) first = last = node;
        else {
            last->link = node;
            last = node;
        }
    }

    iterator Begin() const { return iterator(first); }
    iterator End() const { return iterator(NULL); }

private:
    ChainNode<T>* first;
    ChainNode<T>* last;
};

template <class T>
class CircularListWithHeader {
    template <class U> friend class Polynomial;
public:
    typedef ChainIterator<T> iterator;

    CircularListWithHeader() : head(GetNode()), last(head) {
        head->link = head;
    }

    CircularListWithHeader(const CircularListWithHeader&) = delete;
    CircularListWithHeader& operator=(const CircularListWithHeader&) = delete;

    ~CircularListWithHeader() {
        Clear();
        RetNode(head);
        last = NULL;
    }

    void SetHeaderData(const T& element) { head->data = element; }

    static ChainNode<T>* GetNode() {
        if (av == NULL) return new ChainNode<T>();
        ChainNode<T>* node = av;
        av = av->link;
        node->link = NULL;
        return node;
    }

    static void RetNode(ChainNode<T>*& node) {
        if (node != NULL) {
            node->link = av;
            av = node;
            node = NULL;
        }
    }

    void Clear() {
        if (head->link == head) return;
        last->link = av;
        av = head->link;
        head->link = head;
        last = head;
    }

    void InsertBack(const T& element) {
        ChainNode<T>* node = GetNode();
        node->data = element;
        node->link = head;
        last->link = node;
        last = node;
    }

    int Size() const {
        int count = 0;
        for (ChainNode<T>* p = head->link; p != head; p = p->link) ++count;
        return count;
    }

    iterator Begin() const { return iterator(head->link); }
    iterator End() const { return iterator(head); }

    static void FreeAvailableList() {
        while (av != NULL) {
            ChainNode<T>* node = av;
            av = av->link;
            delete node;
        }
    }

private:
    ChainNode<T>* head;
    ChainNode<T>* last;
    static ChainNode<T>* av;
};

template <class T>
ChainNode<T>* CircularListWithHeader<T>::av = NULL;

template <class T>
struct Term {
    T coef;
    int exp;

    Term() : coef(), exp(0) {}
    Term(const T& c, int e) : coef(c), exp(e) {}
    Term& Set(const T& c, int e) {
        coef = c;
        exp = e;
        return *this;
    }
};

template <class T>
class Polynomial {
public:
    Polynomial() {
        poly.head->data.Set(T(), -1);
    }

    Polynomial(const Polynomial<T>& other) : poly() {
        poly.head->data.Set(T(), -1);
        for (ChainIterator<Term<T> > it = other.poly.Begin();
             it != other.poly.End(); ++it) {
            poly.InsertBack(*it);
        }
    }

    Polynomial<T>& operator=(const Polynomial<T>& other) {
        if (this != &other) {
            poly.Clear();
            poly.head->data.Set(T(), -1);
            for (ChainIterator<Term<T> > it = other.poly.Begin();
                 it != other.poly.End(); ++it) {
                poly.InsertBack(*it);
            }
        }
        return *this;
    }

    ~Polynomial() {}

    Polynomial<T> operator+(const Polynomial<T>& other) const {
        Polynomial<T> result;
        ChainIterator<Term<T> > a = poly.Begin();
        ChainIterator<Term<T> > b = other.poly.Begin();
        const ChainIterator<Term<T> > aEnd = poly.End();
        const ChainIterator<Term<T> > bEnd = other.poly.End();

        while (a != aEnd && b != bEnd) {
            if (a->exp == b->exp) {
                T sum = a->coef + b->coef;
                if (sum != 0) result.poly.InsertBack(Term<T>(sum, a->exp));
                ++a;
                ++b;
            } else if (a->exp > b->exp) {
                result.poly.InsertBack(*a++);
            } else {
                result.poly.InsertBack(*b++);
            }
        }
        while (a != aEnd) result.poly.InsertBack(*a++);
        while (b != bEnd) result.poly.InsertBack(*b++);
        return result;
    }

    Polynomial<T> operator-(const Polynomial<T>& other) const {
        Polynomial<T> result;
        ChainIterator<Term<T> > a = poly.Begin();
        ChainIterator<Term<T> > b = other.poly.Begin();
        const ChainIterator<Term<T> > aEnd = poly.End();
        const ChainIterator<Term<T> > bEnd = other.poly.End();

        while (a != aEnd && b != bEnd) {
            if (a->exp == b->exp) {
                T difference = a->coef - b->coef;
                if (difference != 0)
                    result.poly.InsertBack(Term<T>(difference, a->exp));
                ++a;
                ++b;
            } else if (a->exp > b->exp) {
                result.poly.InsertBack(*a++);
            } else {
                result.poly.InsertBack(Term<T>(-b->coef, b->exp));
                ++b;
            }
        }
        while (a != aEnd) result.poly.InsertBack(*a++);
        while (b != bEnd) {
            result.poly.InsertBack(Term<T>(-b->coef, b->exp));
            ++b;
        }
        return result;
    }

    Polynomial<T> operator*(const Polynomial<T>& other) const {
        Polynomial<T> result;
        const ChainIterator<Term<T> > aEnd = poly.End();
        const ChainIterator<Term<T> > bEnd = other.poly.End();

        for (ChainIterator<Term<T> > a = poly.Begin(); a != aEnd; ++a) {
            for (ChainIterator<Term<T> > b = other.poly.Begin(); b != bEnd; ++b) {
                T coefficient = a->coef * b->coef;
                if (coefficient != 0)
                    result.AddTerm(coefficient, a->exp + b->exp);
            }
        }
        return result;
    }

    float Evaluate(float x) const {
        float answer = 0.0f;
        for (ChainIterator<Term<T> > it = poly.Begin();
             it != poly.End(); ++it) {
            answer += static_cast<float>(it->coef) *
                      static_cast<float>(pow(x, it->exp));
        }
        return answer;
    }

    friend istream& operator>>(istream& is, Polynomial<T>& value) {
        int termCount;
        if (!(is >> termCount)) return is;
        if (termCount < 0) {
            is.setstate(ios::failbit);
            return is;
        }

        Polynomial<T> input;
        int previousExponent = 2147483647;
        for (int i = 0; i < termCount; ++i) {
            T coefficient;
            int exponent;
            if (!(is >> coefficient >> exponent)) return is;
            // The header uses exponent -1 as its sentinel; valid powers are nonnegative.
            // Terms must be supplied in strictly descending exponent order.
            if (exponent < 0 || exponent >= previousExponent) {
                is.setstate(ios::failbit);
                return is;
            }
            if (coefficient != 0)
                input.poly.InsertBack(Term<T>(coefficient, exponent));
            previousExponent = exponent;
        }
        value = input;
        return is;
    }

    friend ostream& operator<<(ostream& os, const Polynomial<T>& value) {
        if (value.poly.head->link == value.poly.head) return os << '0';

        bool first = true;
        for (ChainIterator<Term<T> > it = value.poly.Begin();
             it != value.poly.End(); ++it) {
            const T coefficient = it->coef;
            const int exponent = it->exp;
            if (first) {
                if (coefficient < 0) os << '-';
            } else {
                os << (coefficient < 0 ? " - " : " + ");
            }

            const T absoluteCoefficient =
                coefficient < 0 ? -coefficient : coefficient;
            if (exponent == 0) {
                os << absoluteCoefficient;
            } else {
                if (absoluteCoefficient != 1) os << absoluteCoefficient;
                os << 'X';
                if (exponent != 1) os << '^' << exponent;
            }
            first = false;
        }
        return os;
    }

private:
    // Insert one term while keeping descending exponents and combining like terms.
    void AddTerm(const T& coefficient, int exponent) {
        if (coefficient == 0) return;
        ChainNode<Term<T> >* previous = poly.head;
        ChainNode<Term<T> >* current = poly.head->link;

        while (current != poly.head && current->data.exp > exponent) {
            previous = current;
            current = current->link;
        }

        if (current != poly.head && current->data.exp == exponent) {
            current->data.coef += coefficient;
            if (current->data.coef == 0) {
                previous->link = current->link;
                if (poly.last == current) poly.last = previous;
                CircularListWithHeader<Term<T> >::RetNode(current);
            }
            return;
        }

        ChainNode<Term<T> >* node =
            CircularListWithHeader<Term<T> >::GetNode();
        node->data.Set(coefficient, exponent);
        node->link = current;
        previous->link = node;
        if (current == poly.head) poly.last = node;
    }

    CircularListWithHeader<Term<T> > poly;
};

int main() {
    {
        Polynomial<int> p1, p2;
        bool inputValid = true;

        cout << "Enter P1 (format: n c1 e1 c2 e2 ...): ";
        if (!(cin >> p1)) {
            cerr << "Invalid P1 input. Use nonnegative, strictly descending exponents.\n";
            inputValid = false;
        }

        if (inputValid) {
            cout << "Enter P2 (format: n c1 e1 c2 e2 ...): ";
            if (!(cin >> p2)) {
                cerr << "Invalid P2 input. Use nonnegative, strictly descending exponents.\n";
                inputValid = false;
            }
        }

        if (inputValid) {
            cout << "P1 = " << p1 << '\n';
            cout << "P2 = " << p2 << '\n';

            int choice = -1;
            do {
                cout << "\n1. P1 + P2\n2. P1 - P2\n3. P1 * P2\n"
                     << "4. Evaluate both polynomials\n0. Exit\nChoice: ";
                if (!(cin >> choice)) break;

                switch (choice) {
                case 1:
                    cout << "P1 + P2 = " << p1 + p2 << '\n';
                    break;
                case 2:
                    cout << "P1 - P2 = " << p1 - p2 << '\n';
                    break;
                case 3:
                    cout << "P1 * P2 = " << p1 * p2 << '\n';
                    break;
                case 4: {
                    float x;
                    cout << "x = ";
                    if (!(cin >> x)) break;
                    cout << "P1(" << x << ") = " << p1.Evaluate(x) << '\n';
                    cout << "P2(" << x << ") = " << p2.Evaluate(x) << '\n';
                    break;
                }
                case 0:
                    cout << "Program ended.\n";
                    break;
                default:
                    cout << "Invalid choice.\n";
                }
            } while (choice != 0);
        }
    }

    // All Polynomial objects have been destroyed; it is now safe to free the pool.
    CircularListWithHeader<Term<int> >::FreeAvailableList();
    return 0;
}

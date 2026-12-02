#include <iostream>
#include <cmath>
using namespace std;

template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class Polynomial;

template <class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
    template <class U> friend class Polynomial;
    template <class U> friend istream& operator>>(istream& is, Polynomial<U>& x);
    template <class U> friend ostream& operator<<(ostream& os, const Polynomial<U>& x);
private:
    T data;
    ChainNode<T>* link;
public:
    ChainNode(const T& element = T(), ChainNode<T>* next = nullptr)
        : data(element), link(next) {
    }
};

template <class T>
class ChainIterator {
private:
    ChainNode<T>* current;
public:
    ChainIterator(ChainNode<T>* startNode = nullptr) : current(startNode) {}

    T& operator*() const { return current->data; }
    T* operator->() const { return &current->data; }

    ChainIterator<T>& operator++() {
        current = current->link;
        return *this;
    }

    ChainIterator<T> operator++(int) {
        ChainIterator<T> old = *this;
        current = current->link;
        return old;
    }

    bool operator!=(const ChainIterator<T>& right) const {
        return current != right.current;
    }

    bool operator==(const ChainIterator<T>& right) const {
        return current == right.current;
    }
};

template <class T>
class Chain {
    template <class U> friend class Polynomial;
    template <class U> friend istream& operator>>(istream& is, Polynomial<U>& x);
    template <class U> friend ostream& operator<<(ostream& os, const Polynomial<U>& x);
public:
    typedef ChainIterator<T> iterator;

private:
    ChainNode<T>* header;
    static ChainNode<T>* av;

public:
    static ChainNode<T>* GetNode(const T& element = T(), ChainNode<T>* next = nullptr) {
        ChainNode<T>* x;
        if (av) {
            x = av;
            av = av->link;
            x->data = element;
            x->link = next;
        }
        else {
            x = new ChainNode<T>(element, next);
        }
        return x;
    }

    static void RetNode(ChainNode<T>*& x) {
        x->link = av;
        av = x;
        x = nullptr;
    }

    Chain() {
        header = GetNode();
        header->link = header;
    }

    ~Chain() {
        Clear();
        RetNode(header);
    }

    void Clear() {
        if (header->link != header) {
            ChainNode<T>* last = header->link;
            while (last->link != header) {
                last = last->link;
            }
            last->link = av;
            av = header->link;
            header->link = header;
        }
    }

    iterator Begin() const { return iterator(header->link); }
    iterator End() const { return iterator(header); }

    void InsertBack(const T& element) {
        ChainNode<T>* newNode = GetNode(element, header);
        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        last->link = newNode;
    }
};

template <class T>
ChainNode<T>* Chain<T>::av = nullptr;

struct Term {
    int coef;
    int exp;
    Term(int c = 0, int e = 0) : coef(c), exp(e) {}
};

template <class T>
class Polynomial {
private:
    Chain<Term> poly;

public:
    Polynomial() {
        poly.header->data.exp = -1;
    }

    Polynomial(const Polynomial<T>& a) {
        poly.header->data.exp = -1;
        ChainNode<Term>* last = poly.header;
        for (typename Chain<Term>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
            ChainNode<Term>* newNode = Chain<Term>::GetNode(*it, poly.header);
            last->link = newNode;
            last = newNode;
        }
    }

    ~Polynomial() {}

    const Polynomial<T>& operator=(const Polynomial<T>& a) {
        if (this != &a) {
            poly.Clear();
            ChainNode<Term>* last = poly.header;
            for (typename Chain<Term>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
                ChainNode<Term>* newNode = Chain<Term>::GetNode(*it, poly.header);
                last->link = newNode;
                last = newNode;
            }
        }
        return *this;
    }

    Polynomial<T> operator+(const Polynomial<T>& b) const {
        Polynomial<T> c;
        ChainNode<Term>* last = c.poly.header;
        typename Chain<Term>::iterator aIt = poly.Begin();
        typename Chain<Term>::iterator bIt = b.poly.Begin();

        while (aIt != poly.End() && bIt != b.poly.End()) {
            if (aIt->exp == bIt->exp) {
                int sum = aIt->coef + bIt->coef;
                if (sum != 0) {
                    last->link = Chain<Term>::GetNode(Term(sum, aIt->exp), c.poly.header);
                    last = last->link;
                }
                ++aIt;
                ++bIt;
            }
            else if (aIt->exp > bIt->exp) {
                last->link = Chain<Term>::GetNode(Term(aIt->coef, aIt->exp), c.poly.header);
                last = last->link;
                ++aIt;
            }
            else {
                last->link = Chain<Term>::GetNode(Term(bIt->coef, bIt->exp), c.poly.header);
                last = last->link;
                ++bIt;
            }
        }
        while (aIt != poly.End()) {
            last->link = Chain<Term>::GetNode(Term(aIt->coef, aIt->exp), c.poly.header);
            last = last->link;
            ++aIt;
        }
        while (bIt != b.poly.End()) {
            last->link = Chain<Term>::GetNode(Term(bIt->coef, bIt->exp), c.poly.header);
            last = last->link;
            ++bIt;
        }
        return c;
    }

    Polynomial<T> operator-(const Polynomial<T>& b) const {
        Polynomial<T> c;
        ChainNode<Term>* last = c.poly.header;
        typename Chain<Term>::iterator aIt = poly.Begin();
        typename Chain<Term>::iterator bIt = b.poly.Begin();

        while (aIt != poly.End() && bIt != b.poly.End()) {
            if (aIt->exp == bIt->exp) {
                int diff = aIt->coef - bIt->coef;
                if (diff != 0) {
                    last->link = Chain<Term>::GetNode(Term(diff, aIt->exp), c.poly.header);
                    last = last->link;
                }
                ++aIt;
                ++bIt;
            }
            else if (aIt->exp > bIt->exp) {
                last->link = Chain<Term>::GetNode(Term(aIt->coef, aIt->exp), c.poly.header);
                last = last->link;
                ++aIt;
            }
            else {
                last->link = Chain<Term>::GetNode(Term(-bIt->coef, bIt->exp), c.poly.header);
                last = last->link;
                ++bIt;
            }
        }
        while (aIt != poly.End()) {
            last->link = Chain<Term>::GetNode(Term(aIt->coef, aIt->exp), c.poly.header);
            last = last->link;
            ++aIt;
        }
        while (bIt != b.poly.End()) {
            last->link = Chain<Term>::GetNode(Term(-bIt->coef, bIt->exp), c.poly.header);
            last = last->link;
            ++bIt;
        }
        return c;
    }

    Polynomial<T> operator*(const Polynomial<T>& b) const {
        Polynomial<T> result;
        for (typename Chain<Term>::iterator aIt = poly.Begin(); aIt != poly.End(); ++aIt) {
            Polynomial<T> temp;
            ChainNode<Term>* last = temp.poly.header;
            for (typename Chain<Term>::iterator bIt = b.poly.Begin(); bIt != b.poly.End(); ++bIt) {
                int newCoef = aIt->coef * bIt->coef;
                int newExp = aIt->exp + bIt->exp;
                if (newCoef != 0) {
                    last->link = Chain<Term>::GetNode(Term(newCoef, newExp), temp.poly.header);
                    last = last->link;
                }
            }
            result = result + temp;
        }
        return result;
    }

    float Evaluate(float x) const {
        float sum = 0.0f;
        for (typename Chain<Term>::iterator it = poly.Begin(); it != poly.End(); ++it) {
            sum += it->coef * pow(x, it->exp);
        }
        return sum;
    }

    template <class U>
    friend istream& operator>>(istream& is, Polynomial<U>& x);

    template <class U>
    friend ostream& operator<<(ostream& os, const Polynomial<U>& x);
};

template <class T>
istream& operator>>(istream& is, Polynomial<T>& x) {
    x.poly.Clear();
    int n;
    if (!(is >> n)) return is;
    ChainNode<Term>* last = x.poly.header;
    for (int i = 0; i < n; ++i) {
        int c, e;
        is >> c >> e;
        if (c != 0) {
            ChainNode<Term>* newNode = Chain<Term>::GetNode(Term(c, e), x.poly.header);
            last->link = newNode;
            last = newNode;
        }
    }
    return is;
}

template <class T>
ostream& operator<<(ostream& os, const Polynomial<T>& x) {
    int count = 0;
    for (typename Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
        count++;
    }
    os << count;
    for (typename Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
        os << " " << it->coef << " " << it->exp;
    }
    return os;
}

int main() {
    Chain<int> x;
    x.InsertBack(10);
    x.InsertBack(20);
    Chain<int>::iterator xHere = x.Begin();
    Chain<int>::iterator xEnd = x.End();
    cout << "Chain<int> elements: ";
    for (; xHere != xEnd; ++xHere) {
        cout << *xHere << " ";
    }
    cout << "\n\n";

    Polynomial<int> p1, p2;
    cout << "請輸入多項式 P1 (格式: n c1 e1 c2 e2 ...): ";
    cin >> p1;
    cout << "請輸入多項式 P2 (格式: n c1 e1 c2 e2 ...): ";
    cin >> p2;

    cout << "\nP1 = " << p1 << endl;
    cout << "P2 = " << p2 << endl;

    Polynomial<int> sum = p1 + p2;
    Polynomial<int> diff = p1 - p2;
    Polynomial<int> prod = p1 * p2;

    cout << "P1 + P2 = " << sum << endl;
    cout << "P1 - P2 = " << diff << endl;
    cout << "P1 * P2 = " << prod << endl;

    float val;
    cout << "\n請輸入欲代入 P1 的 x 值: ";
    cin >> val;
    cout << "P1(" << val << ") = " << p1.Evaluate(val) << endl;

    return 0;
}

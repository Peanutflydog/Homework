# 41143142
### Problem1  
## 解題說明  

實作一個 C++ 類別 Polynomial，使用帶有標頭節點的環狀鏈結串列來表示與操作單變數整數係數多項式  
每個節點有三個資料：coef、exp與 link  
依序建構以下結構與功能：
1.基礎鏈結串列架構：實作 ChainNode<T>、Chain<T> 與 ChainIterator<T>  
2.可用空間串列（Available-Space List）：透過靜態指標 av 管理回收的節點，達成 $O(1)$ 時間複雜度的環狀串列刪除與節點重複利用，提升記憶體管理效率  
3.多項式運算功能：
• 輸入與輸出運算子多載（>> 、 <<），依題目格式 $n, c_1, e_1, c_2, e_2, dots, c_n, e_n$ 進行讀寫（指數由大到小排列）  
• 複製建構子、指派運算子與解構子  
• 多項式四則運算與求值：加法（+）、減法（-）、乘法（*）以及代入求值  
## 程式實作  
```cpp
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
```

## 效能分析  
假設多項式 $A$ 有 $m$ 個非零項，多項式 $B$ 有 $n$ 個非零項：

1. **輸入與輸出**
   - 時間複雜度：O(m)，只需線性走訪並建立或讀取 m 個節點
   - 空間複雜度：O(m)，配置 m 個鏈結節點與 1 個 Header 節點
2. **複製建構子與指派運算子**
   - 時間複雜度：O(m)，逐一複製來源多項式的每個節點
   - 空間複雜度：O(m)
3. **解構子與清除**
   - 時間複雜度：若直接將環狀串列頭尾相接至可用空間串列 `av`，僅需調整指標即可在 O(1) 完成整條串列的節點回收
   - 空間複雜度：O(1)
4. **多項式加法與減法**
   - 時間複雜度：O(m + n)，利用雙指標同步走訪兩個已依指數遞減排序的環狀串列，每個節點最多比較一次。
   - 空間複雜度：O(m + n)，最壞情況下所有指數皆不相同，產生 m + n 個節點。
5. **多項式乘法**
   - 時間複雜度：O(m^2 n)，A 的每一項需與 B 的所有項相乘共 (m ● n) 次，並透過加法逐步合併同類項。
   - 空間複雜度：O(mn)，最多產生 (m ● n) 個不同指數的項。
6. **多項式求值**
   - 時間複雜度：O(m (\log E))
   - 空間複雜度：O(1)


## 測試與驗證  
<img width="674" height="292" alt="image" src="https://github.com/user-attachments/assets/5c850e78-ec74-401d-ab65-31fe7fc1405c" />


## 申論及開發報告  
1. 標頭節點與環狀串列的優勢：  
在一般單向鏈結串列中，插入第一個節點或刪除串列時，需要額外判斷 head == nullptr 的邊界條件  
加入 Header Node（指數設為 -1）並讓尾節點指回 Header 形成環狀結構後，空串列與非空串列的操作一致，簡化了走訪與插入的程式碼複雜度  
2. 可用空間串列的記憶體管理：  
多項式在進行乘法或多次指派運算時，會持續建立和銷毀暫存的 Polynomial 物件
若每次都呼叫系統的 new 與 delete，會產生較高的系統呼叫開銷與記憶體碎片
透過 $av$ 作為資源池，解構子能將整條環狀串列串接回 av，下次需要節點時直接從 av 取出重複使用，有效提升程式的執行效能  
3. 迭代器的封裝設計：  
透過 ChainIterator<T>，將指標操作封裝成標準的 Begin()、End()、++ 與 * 運算子，使 Polynomial 類別在進行加減乘與輸出時，無需直接暴露底層 ChainNode 的指標細節，提升了程式碼的可讀性與模組化程度  

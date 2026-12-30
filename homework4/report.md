# 41143142
### Problem1  
## 解題說明  
本作業要求使用課本章節的鏈結串列表示法，實作一個完整的稀疏矩陣（Sparse Matrix）運算系統，並包含 Exercise 6 所列出的所有函式    

**(1)節點結構：**  

每個非零元素由一個節點表示，包含資料成員：row、col、value，以及兩個指標 right與down
  
**(2)雙環狀鏈結串列：**  

列串列：透過 right 指標將節點依「列優先、同列內依行遞增」的順序串接成環狀串列  
行串列：透過 down 指標將節點依「行優先、同行內依列遞增」的順序串接成環狀串列  
共用首節點：列串列與行串列共用同一個首節點 head（存放矩陣維度資訊 row = rows, col = cols, value = terms）
若矩陣全為零，  
則 head->right = head 且 head->down = head  
**(3)可用空間串列：**  
透過靜態指標 av 維護回收的節點鏈結，解構子或清除節點時將節點歸還至 av，配置新節點時優先從 av 取得，以提升記憶體重複使用效率  

**必須包含以下函式**  
(a) operator>>  
(b) operator<<  
(c) Matrix(const Matrix& a)  
(d) operator=  
(e) ~Matrix()  
(f) operator+  
(g) operator-  
(h) operator*  
(i) Transpose()  

## 程式實作  
```cpp
#include <iostream>
#include <stdexcept>
using namespace std;

class Matrix;

class MatrixNode {
    friend class Matrix;
    friend istream& operator>>(istream& is, Matrix& m);
    friend ostream& operator<<(ostream& os, const Matrix& m);
private:
    int row, col;
    double value;
    MatrixNode* right; 
    MatrixNode* down;  
public:
    MatrixNode(int r = 0, int c = 0, double v = 0.0)
        : row(r), col(c), value(v), right(nullptr), down(nullptr) {
    }
};

class Matrix {
    friend istream& operator>>(istream& is, Matrix& m);
    friend ostream& operator<<(ostream& os, const Matrix& m);
private:
    MatrixNode* head;
    static MatrixNode* av;

    static MatrixNode* GetNode(int r = 0, int c = 0, double v = 0.0) {
        if (av) {
            MatrixNode* p = av;
            av = av->right;
            p->row = r;
            p->col = c;
            p->value = v;
            p->right = p->down = nullptr;
            return p;
        }
        return new MatrixNode(r, c, v);
    }

    static void RetNode(MatrixNode* p) {
        if (!p) return;
        p->right = av;
        av = p;
    }

    void InitEmpty(int rows = 0, int cols = 0) {
        head = GetNode(rows, cols, 0);
        head->right = head;
        head->down = head;
    }

    void Clear() {
        if (!head) return;
        MatrixNode* curr = head->right;
        while (curr != head) {
            MatrixNode* next = curr->right;
            RetNode(curr);
            curr = next;
        }
        RetNode(head);
        head = nullptr;
    }

    void InsertNode(MatrixNode* node, MatrixNode*& rowTail) {
        node->right = head;
        rowTail->right = node;
        rowTail = node;

        MatrixNode* prev = head;
        MatrixNode* curr = head->down;
        while (curr != head && (curr->col < node->col || (curr->col == node->col && curr->row < node->row))) {
            prev = curr;
            curr = curr->down;
        }
        node->down = curr;
        prev->down = node;

        head->value += 1; 
    }

public:
    Matrix(int rows = 0, int cols = 0) {
        InitEmpty(rows, cols);
    }

    Matrix(const Matrix& a) {
        InitEmpty(a.head->row, a.head->col);
        MatrixNode* rowTail = head;
        for (MatrixNode* p = a.head->right; p != a.head; p = p->right) {
            MatrixNode* node = GetNode(p->row, p->col, p->value);
            InsertNode(node, rowTail);
        }
    }

    const Matrix& operator=(const Matrix& a) {
        if (this != &a) {
            Clear();
            InitEmpty(a.head->row, a.head->col);
            MatrixNode* rowTail = head;
            for (MatrixNode* p = a.head->right; p != a.head; p = p->right) {
                MatrixNode* node = GetNode(p->row, p->col, p->value);
                InsertNode(node, rowTail);
            }
        }
        return *this;
    }

    ~Matrix() {
        Clear();
    }

    Matrix operator+(const Matrix& b) const {
        if (head->row != b.head->row || head->col != b.head->col) {
            throw invalid_argument("Matrix dimensions do not match for addition.");
        }
        Matrix result(head->row, head->col);
        MatrixNode* rowTail = result.head;
        MatrixNode* pa = head->right;
        MatrixNode* pb = b.head->right;

        while (pa != head && pb != b.head) {
            if (pa->row < pb->row || (pa->row == pb->row && pa->col < pb->col)) {
                result.InsertNode(GetNode(pa->row, pa->col, pa->value), rowTail);
                pa = pa->right;
            }
            else if (pb->row < pa->row || (pb->row == pa->row && pb->col < pa->col)) {
                result.InsertNode(GetNode(pb->row, pb->col, pb->value), rowTail);
                pb = pb->right;
            }
            else {
                double sum = pa->value + pb->value;
                if (sum != 0.0) {
                    result.InsertNode(GetNode(pa->row, pa->col, sum), rowTail);
                }
                pa = pa->right;
                pb = pb->right;
            }
        }
        while (pa != head) {
            result.InsertNode(GetNode(pa->row, pa->col, pa->value), rowTail);
            pa = pa->right;
        }
        while (pb != b.head) {
            result.InsertNode(GetNode(pb->row, pb->col, pb->value), rowTail);
            pb = pb->right;
        }
        return result;
    }

    Matrix operator-(const Matrix& b) const {
        if (head->row != b.head->row || head->col != b.head->col) {
            throw invalid_argument("Matrix dimensions do not match for subtraction.");
        }
        Matrix result(head->row, head->col);
        MatrixNode* rowTail = result.head;
        MatrixNode* pa = head->right;
        MatrixNode* pb = b.head->right;

        while (pa != head && pb != b.head) {
            if (pa->row < pb->row || (pa->row == pb->row && pa->col < pb->col)) {
                result.InsertNode(GetNode(pa->row, pa->col, pa->value), rowTail);
                pa = pa->right;
            }
            else if (pb->row < pa->row || (pb->row == pa->row && pb->col < pa->col)) {
                result.InsertNode(GetNode(pb->row, pb->col, -pb->value), rowTail);
                pb = pb->right;
            }
            else {
                double diff = pa->value - pb->value;
                if (diff != 0.0) {
                    result.InsertNode(GetNode(pa->row, pa->col, diff), rowTail);
                }
                pa = pa->right;
                pb = pb->right;
            }
        }
        while (pa != head) {
            result.InsertNode(GetNode(pa->row, pa->col, pa->value), rowTail);
            pa = pa->right;
        }
        while (pb != b.head) {
            result.InsertNode(GetNode(pb->row, pb->col, -pb->value), rowTail);
            pb = pb->right;
        }
        return result;
    }

    Matrix Transpose() const {
        Matrix result(head->col, head->row);
        MatrixNode* rowTail = result.head;
        for (MatrixNode* p = head->down; p != head; p = p->down) {
            result.InsertNode(GetNode(p->col, p->row, p->value), rowTail);
        }
        return result;
    }


    Matrix operator*(const Matrix& b) const {
        if (head->col != b.head->row) {
            throw invalid_argument("Matrix dimensions do not match for multiplication.");
        }
        Matrix result(head->row, b.head->col);
        MatrixNode* rowTail = result.head;

        MatrixNode* aRowStart = head->right;
        while (aRowStart != head) {
            int currRow = aRowStart->row;
            MatrixNode* aRowEnd = aRowStart;
            while (aRowEnd != head && aRowEnd->row == currRow) {
                aRowEnd = aRowEnd->right;
            }

            MatrixNode* bColStart = b.head->down;
            while (bColStart != b.head) {
                int currCol = bColStart->col;
                MatrixNode* bColEnd = bColStart;
                while (bColEnd != b.head && bColEnd->col == currCol) {
                    bColEnd = bColEnd->down;
                }

                double sum = 0.0;
                MatrixNode* pa = aRowStart;
                MatrixNode* pb = bColStart;
                while (pa != aRowEnd && pb != bColEnd) {
                    if (pa->col < pb->row) {
                        pa = pa->right;
                    }
                    else if (pb->row < pa->col) {
                        pb = pb->down;
                    }
                    else {
                        sum += pa->value * pb->value;
                        pa = pa->right;
                        pb = pb->down;
                    }
                }

                if (sum != 0.0) {
                    result.InsertNode(GetNode(currRow, currCol, sum), rowTail);
                }
                bColStart = bColEnd;
            }
            aRowStart = aRowEnd;
        }
        return result;
    }
};

MatrixNode* Matrix::av = nullptr;

istream& operator>>(istream& is, Matrix& m) {
    int rows, cols, terms;
    if (!(is >> rows >> cols >> terms)) return is;

    m.Clear();
    m.InitEmpty(rows, cols);
    MatrixNode* rowTail = m.head;

    for (int i = 0; i < terms; ++i) {
        int r, c;
        double val;
        is >> r >> c >> val;
        if (val != 0.0) {
            m.InsertNode(Matrix::GetNode(r, c, val), rowTail);
        }
    }
    return is;
}

ostream& operator<<(ostream& os, const Matrix& m) {
    os << "Dimensions: " << m.head->row << " x " << m.head->col
        << ", Non-zero terms: " << static_cast<int>(m.head->value) << "\n";
    for (MatrixNode* p = m.head->right; p != m.head; p = p->right) {
        os << "(" << p->row << ", " << p->col << ", " << p->value << ")\n";
    }
    return os;
}

int main() {
    Matrix A, B;
    cout << "請輸入矩陣 A (rows cols terms，接著每行輸入 row col value)：\n";
    cin >> A;
    cout << "請輸入矩陣 B (rows cols terms，接著每行輸入 row col value)：\n";
    cin >> B;

    cout << "\n--- 矩陣 A ---\n" << A;
    cout << "\n--- 矩陣 B ---\n" << B;

    cout << "\n--- A 的轉置矩陣 (A^T) ---\n" << A.Transpose();

    try {
        cout << "\n--- A + B ---\n" << (A + B);
        cout << "\n--- A - B ---\n" << (A - B);
    }
    catch (const exception& e) {
        cout << "\n加減法錯誤: " << e.what() << "\n";
    }

    try {
        cout << "\n--- A * B ---\n" << (A * B);
    }
    catch (const exception& e) {
        cout << "\n乘法錯誤: " << e.what() << "\n";
    }
    return 0;
}
```
## 效能分析

令 $r_A, c_A, t_A$ 分別代表矩陣 $A$ 的列數、行數與非零元素個數；$r_B, c_B, t_B$ 分別代表矩陣 $B$ 的列數、行數與非零元素個數。

**各函式時間複雜度**

| 函式 | 時間複雜度 | 說明 |
| :--- | :--- | :--- |
| **(a) `operator>>`** | $O(t_A^2)$ | 讀取 $t_A$ 筆資料，每次插入行串列時需走訪找尋插入點|
| **(b) `operator<<`** | $O(t_A)$ | 沿著 `right` 指標走訪所有非零節點一次即可輸出|
| **(c) `Copy Constructor`** | $O(t_A^2)$ | 走訪來源矩陣 $t_A$ 個節點並重建雙環狀連結|
| **(d) `operator=`** | $O(t_{this} + t_A^2)$ | 先回收原矩陣 $t_{this}$ 個節點，再複製矩陣 $A$|
| **(e) `~Matrix()`** | $O(t_A)$ | 沿著 `right` 指標逐一將 $t_A + 1$ 個節點接回 `av` 串列|
| **(f) `operator+`** | $O((t_A + t_B)^2)$ | 雙指標線性合併兩串列需 $O(t_A + t_B)$，加上結果矩陣建立行串列的時間|
| **(g) `operator-`** | $O((t_A + t_B)^2)$ | 同加法，依序比對列與行索引並相減|
| **(h) `operator*`** | $O(r_A \cdot t_B + c_B \cdot t_A + t_{res}^2)$ | 對 $A$ 的每一非零列與 $B$ 的每一非零行進行雙指標內積運算|
| **(i) `Transpose()`** | $O(t_A^2)$ | 沿著 `down` 指標走訪即為轉置後的列序，再重建行串列|

1. **空間複雜度**：
   原表示法需額外配置 $\max(rows, cols)$ 個 `HeadNode`，空間為 $O(\max(rows, cols) + t)$。
   不需額外的表頭陣列，空間複雜度精簡為 $O(t)$

2. **運算時間比較**：
   在不建立輔助表頭陣列的情況下，插入節點維護行串列順序時需要搜尋 `down` 串列，因此插入成本較高
   因為所有非零節點直接串成單一環狀串列，走訪所有非零元素時不需跳過空列，在極度稀疏的矩陣中反而比課本原表示法更快


## 測試與驗證  
<img width="620" height="552" alt="image" src="https://github.com/user-attachments/assets/2c99f0fb-4b8e-458d-8e06-3d784d334c26" />  
<img width="525" height="546" alt="image" src="https://github.com/user-attachments/assets/5fc4bfb3-e7c6-433f-8d7b-b3390b2ae1b8" />  
<img width="991" height="203" alt="image" src="https://github.com/user-attachments/assets/98949ba2-93e1-4a71-b64a-50b2d380f37c" />

## 申論及開發報告  
1. 雙環狀結構與單一首節點的優勢：  
採用單一共用 head 節點串聯列環狀串列與行環狀串列，相較於原本使用 union 與表頭陣列的設計，大幅降低指標操作的複雜度  
2.可用空間串列（av）記憶體管理：  
透過靜態指標 av 實作節點回收機制，在進行矩陣加法、減法、乘法與賦值運算產生暫時性物件並呼叫解構子時，能直接重複利用已配置的記憶體空間，減少頻繁呼叫 new 與 delete 所帶來的系統負擔  
3.矩陣乘法演算法設計：  
在實作 operator* 時，直接利用本資料結構同時具備「列串列」與「行串列」的特性，外層迴圈逐列取得 \(A\) 的非零區間，內層迴圈逐行取得 \(B\) 的非零區間，並透過雙指標比對 \(A\) 的行索引與 \(B\) 的列索引計算內積，不需額外建立二維陣列即可完成稀疏矩陣乘法  

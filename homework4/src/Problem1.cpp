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

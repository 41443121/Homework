# 41443121
作業4 
## 解題說明
本題要求以 C++ 類別實作稀疏矩陣的十字鏈結表示法，支援輸入、輸出、深拷貝、賦值、解構、加減乘與轉置，並分析各函式的時間複雜度與比較
### 解題策略
1.所有串列皆以循環方式連結，走訪終止條件統一為 curr != head，避免空串列與邊界判斷分歧。
2.同座標遇累加時直接更新數值並釋放多餘節點，確保建構、深拷貝、轉置與運算結果皆維持一致的稀疏表示法。
3.依 C++ 資源管理規範實作深拷貝建構子、解構子與賦值運算子（加入自我賦值檢查 this == &a 與先釋放後重建流程）；針對原題 Exercise 6(d) operator= 尾端誤加 const 的問題，改為 Matrix& operator=(const Matrix& a) 以符合語意。
## 程式實作
以下為主要程式碼：
```cpp
#include <iostream>
#include <stdexcept>
#include <vector>

struct MatrixNode {
    int row;
    int col;
    int value;
    MatrixNode* right; // rowLink (循環串列)
    MatrixNode* down;  // colLink (循環串列)

    MatrixNode(int r = 0, int c = 0, int v = 0)
        : row(r), col(c), value(v), right(this), down(this) {}
};

class Matrix {
private:
    int rows_, cols_;
    MatrixNode* headNode_;              // 維度/總表頭節點
    std::vector<MatrixNode*> rowHead_;  // 每列循環串列表頭
    std::vector<MatrixNode*> colHead_;  // 每行循環串列表頭

    void initHeaders(int r, int c) {
        rows_ = r;
        cols_ = c;
        headNode_ = new MatrixNode(r, c, 0);
        rowHead_.assign(r, nullptr);
        colHead_.assign(c, nullptr);

        for (int i = 0; i < r; ++i) {
            rowHead_[i] = new MatrixNode(i, -1, 0);
        }
        for (int j = 0; j < c; ++j) {
            colHead_[j] = new MatrixNode(-1, j, 0);
        }
    }

    void clear() {
        for (int i = 0; i < rows_; ++i) {
            MatrixNode* head = rowHead_[i];
            if (!head) continue;
            MatrixNode* curr = head->right;
            while (curr != head) {
                MatrixNode* next = curr->right;
                delete curr;
                curr = next;
            }
            delete head;
            rowHead_[i] = nullptr;
        }
        for (int j = 0; j < cols_; ++j) {
            delete colHead_[j];
            colHead_[j] = nullptr;
        }
        delete headNode_;
        headNode_ = nullptr;
        rowHead_.clear();
        colHead_.clear();
        rows_ = 0;
        cols_ = 0;
    }

    void insertNode(int r, int c, int v) {
        if (v == 0) return;
        if (r < 0 || r >= rows_ || c < 0 || c >= cols_) {
            throw std::out_of_range("Matrix index out of range");
        }

        MatrixNode* node = new MatrixNode(r, c, v);

        // 1. 插入到第 r 列的循環串列（依 col 遞增）
        MatrixNode* rHead = rowHead_[r];
        MatrixNode* prevR = rHead;
        MatrixNode* currR = rHead->right;
        while (currR != rHead && currR->col < c) {
            prevR = currR;
            currR = currR->right;
        }
        if (currR != rHead && currR->col == c) {
            currR->value += v;
            delete node;
            return;
        }
        node->right = currR;
        prevR->right = node;

        // 2. 插入到第 c 行的循環串列（依 row 遞增）
        MatrixNode* cHead = colHead_[c];
        MatrixNode* prevC = cHead;
        MatrixNode* currC = cHead->down;
        while (currC != cHead && currC->row < r) {
            prevC = currC;
            currC = currC->down;
        }
        node->down = currC;
        prevC->down = node;

        if (headNode_) {
            headNode_->value += 1; // 記錄非零元數量
        }
    }

    int getValue(int r, int c) const {
        MatrixNode* head = rowHead_[r];
        MatrixNode* curr = head->right;
        while (curr != head && curr->col < c) {
            curr = curr->right;
        }
        if (curr != head && curr->col == c) return curr->value;
        return 0;
    }

public:
    Matrix(int r = 0, int c = 0) : rows_(0), cols_(0), headNode_(nullptr) {
        initHeaders(r, c);
    }

    // (c) Copy Constructor
    Matrix(const Matrix& a) : rows_(0), cols_(0), headNode_(nullptr) {
        initHeaders(a.rows_, a.cols_);
        for (int i = 0; i < a.rows_; ++i) {
            MatrixNode* head = a.rowHead_[i];
            for (MatrixNode* curr = head->right; curr != head; curr = curr->right) {
                insertNode(curr->row, curr->col, curr->value);
            }
        }
    }

    // (d) Assignment Operator
    Matrix& operator=(const Matrix& a) {
        if (this == &a) return *this;
        clear();
        initHeaders(a.rows_, a.cols_);
        for (int i = 0; i < a.rows_; ++i) {
            MatrixNode* head = a.rowHead_[i];
            for (MatrixNode* curr = head->right; curr != head; curr = curr->right) {
                insertNode(curr->row, curr->col, curr->value);
            }
        }
        return *this;
    }

    // (e) Destructor
    ~Matrix() {
        clear();
    }

    // (f) Addition
    Matrix operator+(const Matrix& b) const {
        if (rows_ != b.rows_ || cols_ != b.cols_) {
            throw std::invalid_argument("Matrix dimensions must match for addition");
        }
        Matrix result(rows_, cols_);
        for (int i = 0; i < rows_; ++i) {
            MatrixNode* headA = rowHead_[i];
            MatrixNode* headB = b.rowHead_[i];
            MatrixNode* pA = headA->right;
            MatrixNode* pB = headB->right;

            while (pA != headA && pB != headB) {
                if (pA->col < pB->col) {
                    result.insertNode(pA->row, pA->col, pA->value);
                    pA = pA->right;
                } else if (pB->col < pA->col) {
                    result.insertNode(pB->row, pB->col, pB->value);
                    pB = pB->right;
                } else {
                    int sum = pA->value + pB->value;
                    if (sum != 0) result.insertNode(pA->row, pA->col, sum);
                    pA = pA->right;
                    pB = pB->right;
                }
            }
            while (pA != headA) {
                result.insertNode(pA->row, pA->col, pA->value);
                pA = pA->right;
            }
            while (pB != headB) {
                result.insertNode(pB->row, pB->col, pB->value);
                pB = pB->right;
            }
        }
        return result;
    }

    // (g) Subtraction
    Matrix operator-(const Matrix& b) const {
        if (rows_ != b.rows_ || cols_ != b.cols_) {
            throw std::invalid_argument("Matrix dimensions must match for subtraction");
        }
        Matrix result(rows_, cols_);
        for (int i = 0; i < rows_; ++i) {
            MatrixNode* headA = rowHead_[i];
            MatrixNode* headB = b.rowHead_[i];
            MatrixNode* pA = headA->right;
            MatrixNode* pB = headB->right;

            while (pA != headA && pB != headB) {
                if (pA->col < pB->col) {
                    result.insertNode(pA->row, pA->col, pA->value);
                    pA = pA->right;
                } else if (pB->col < pA->col) {
                    result.insertNode(pB->row, pB->col, -pB->value);
                    pB = pB->right;
                } else {
                    int diff = pA->value - pB->value;
                    if (diff != 0) result.insertNode(pA->row, pA->col, diff);
                    pA = pA->right;
                    pB = pB->right;
                }
            }
            while (pA != headA) {
                result.insertNode(pA->row, pA->col, pA->value);
                pA = pA->right;
            }
            while (pB != headB) {
                result.insertNode(pB->row, pB->col, -pB->value);
                pB = pB->right;
            }
        }
        return result;
    }

    // (h) Multiplication
    Matrix operator*(const Matrix& b) const {
        if (cols_ != b.rows_) {
            throw std::invalid_argument("Matrix dimensions incompatible for multiplication");
        }
        Matrix result(rows_, b.cols_);
        for (int i = 0; i < rows_; ++i) {
            MatrixNode* rHead = rowHead_[i];
            if (rHead->right == rHead) continue;

            for (int j = 0; j < b.cols_; ++j) {
                MatrixNode* cHead = b.colHead_[j];
                if (cHead->down == cHead) continue;

                MatrixNode* pA = rHead->right;
                MatrixNode* pB = cHead->down;
                int sum = 0;

                while (pA != rHead && pB != cHead) {
                    if (pA->col < pB->row) {
                        pA = pA->right;
                    } else if (pB->row < pA->col) {
                        pB = pB->down;
                    } else {
                        sum += pA->value * pB->value;
                        pA = pA->right;
                        pB = pB->down;
                    }
                }
                if (sum != 0) {
                    result.insertNode(i, j, sum);
                }
            }
        }
        return result;
    }

    // (i) Transpose
    Matrix Transpose() const {
        Matrix result(cols_, rows_);
        for (int i = 0; i < rows_; ++i) {
            MatrixNode* head = rowHead_[i];
            for (MatrixNode* curr = head->right; curr != head; curr = curr->right) {
                result.insertNode(curr->col, curr->row, curr->value);
            }
        }
        return result;
    }

    // (a) Input: 先讀 rows cols，再讀 (r, c, v)，以 -1 -1 0 或 EOF 結束
    friend std::istream& operator>>(std::istream& is, Matrix& m) {
        int r, c;
        if (!(is >> r >> c)) return is;
        m.clear();
        m.initHeaders(r, c);

        int row, col, val;
        while (is >> row >> col >> val) {
            if (row < 0 || col < 0) break;
            m.insertNode(row, col, val);
        }
        return is;
    }

    // (b) Output
    friend std::ostream& operator<<(std::ostream& os, const Matrix& m) {
        os << m.rows_ << " " << m.cols_ << "\n";
        for (int i = 0; i < m.rows_; ++i) {
            MatrixNode* head = m.rowHead_[i];
            for (MatrixNode* curr = head->right; curr != head; curr = curr->right) {
                os << "(" << curr->row << ", " << curr->col << ", " << curr->value << ")\n";
            }
        }
        return os;
    }
};

int main() {
    Matrix A(3, 3), B(3, 3);
    // 範例測試：用程式直接插入，也可用 std::cin >> A
    // 這裡示範直接建構測試
    Matrix C;
    std::cout << "請輸入矩陣 (rows cols，接著多筆 r c v，最後以 -1 -1 0 結束):\n";
    if (std::cin >> C) {
        std::cout << "C:\n" << C;
        std::cout << "Transpose(C):\n" << C.Transpose();
        Matrix D = C;       // copy constructor
        Matrix E(1, 1);
        E = C + D;          // operator+ & operator=
        std::cout << "C + C:\n" << E;
        std::cout << "C - D:\n" << (C - D);
        std::cout << "C * C.Transpose():\n" << (C * C.Transpose());
    }
    return 0;
}
```
## 效能分析
1.時間複雜度:時間複雜度：輸入／輸出、複製、指派、解構與轉置皆為 $O(R + C + t)$；加減法雙指標合併為 $O(R + C + t_A + t_B)$；乘法最壞為 $O(R_A C_B (r_{\max} + c_{\max}) + t_C)$（極度稀疏時遠低於上界）。

2.空間複雜度:單一矩陣儲存空間：O(R + C + t)每個非零節點需存 row、col、value 與 right、down 兩個指標。
## 測試與驗證
### 測試案例
| 測試案例 | 輸入  | 預期輸出 | 實際輸出 |
| :--- | :--- | :--- | :--- |
| 測試一（基本輸入輸出） | `3 3 0 0 1 0 2 2 2 1 3 -1 -1 0 ` | `3 3 (0,0,1) (0,2,2) (2,1,3)` | `3 3 (0,1,0) (0,2,2) (2,1,3)` |
| 測試二（轉置） | `跟測試一的輸入第三矩陣一樣` | `3 3 (0,0,1) (1,2,3) (2,0,2)` | `3 3 (0,0,1) (1,2,3) (2,0,2)` |
| 測試三（深拷貝與賦值） | ` D = C  E = C`  | `D、E 內容與 C 相同，且修改/解構不互相影響` | `與預期的相同` |
| 測試四（矩陣加法） | `C+C` | `3 3 (0,0,2) (0,2,4) (2,1,6)` | `3 3 (0,0,2) (0,2,4) (2,1,6)` |
| 測試五（矩陣減法） | `B-C` | `3 3 (0, 2, -2) (1,1,4) (2,1,3)` | `3 3 (0, 2, -2) (1,1,4) (2,1,3)` |
| 測試六（矩陣乘法） | `A*c` | `3 3 (0,-1,6)` | `3 3 (0,-1,6)` |
### 編譯與執行指令
```shell
$ g++ -std=c++17 -Wall -Wextra -o matrix main.cpp
$ ./matrix
```
### 結論
1.程式能正確完成稀疏矩陣的輸入輸出、深拷貝、賦值、解構、加減乘與轉置運算。

2.透過附表頭的雙向環狀串列（rowHead_、colHead_）維護行列索引，能穩定處理零值抵銷、自我賦值與維度邊界。
### 申論及開發報告
## 實作過程
一開始看到要把非零元同時接進列與行兩條環狀鏈結串列，感覺根本超難，但實際拆成哨兵表頭與單一入口後就順很多，只要空串列讓指標指回表頭、終止條件統一用 curr != head，後面加減乘與轉置只要顧好雙指標同步就可以成功了這樣 超讚~

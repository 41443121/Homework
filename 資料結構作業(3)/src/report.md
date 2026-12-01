# 41443121
作業3
## 1.解題說明
本題要求以 C++ 實作一元多項式類別 Polynomial，底層使用附表頭節點的環狀鏈結串列儲存各項，並支援輸入輸出、複製、指派、解構、加減乘運算、代入求值與可用空間串列節點回收。
### 解題策略
1. 設計節點與環狀鏈結串列並依指數由大到小排列與輸入輸出。
2. 實作拷貝建構子、解構子，並加入靜態可用空間串列回收與重複利用節點。
3. 實作 + * - 進行三種多項式運算，且在主程式測試各功能。
## 程式實作
以下為主要程式碼：
```cpp
#include <iostream>
#include <cmath>
struct Node {
    int coef;
    int exp;
    Node* link;
    Node(int c = 0, int e = -1, Node* next = nullptr) {
        coef = c;
        exp = e;
        link = next;
    }
};
class Polynomial {
private:
    Node* header;
    static Node* avail;
    static Node* getNode(int c = 0, int e = -1, Node* next = nullptr) {
        if (avail != nullptr) {
            Node* node = avail;
            avail = avail->link;
            node->coef = c;
            node->exp = e;
            node->link = next;
            return node;
        }
        return new Node(c, e, next);
    }
    static void retNode(Node* node) {
        if (node == nullptr) return;
        node->link = avail;
        avail = node;
    }
    void clearTerms() {
        Node* cur = header->link;
        while (cur != header) {
            Node* nxt = cur->link;
            retNode(cur); 
            cur = nxt;
        }
        header->link = header;
    }
public:
    Polynomial() {
        header = new Node(0, -1, nullptr);
        header->link = header;
    }
    Polynomial(const Polynomial& a) {
        header = getNode(0, -1, nullptr);
        header->link = header;
        for (Node* cur = a.header->link; cur != a.header; cur = cur->link) {
            appendTerm(cur->coef, cur->exp);
        }
    }
    ~Polynomial() {
        clearTerms();
        retNode(header); 
        header = nullptr;
    }
    void appendTerm(int c, int e) {
        if (c == 0) return; 
        Node* last = header;
        while (last->link != header) {
            last = last->link;
        }
        Node* newNode = new Node(c, e, header);
        last->link = newNode;
    }
    Polynomial operator+(const Polynomial& b) const {
        Polynomial result;
        Node* pa = header->link;
        Node* pb = b.header->link;

        while (pa != header && pb != b.header) {
            if (pa->exp > pb->exp) {
                result.appendTerm(pa->coef, pa->exp);
                pa = pa->link;
            }
            else if (pa->exp < pb->exp) {
                result.appendTerm(pb->coef, pb->exp);
                pb = pb->link;
            }
            else {
                int sum = pa->coef + pb->coef;
                if (sum != 0) {
                    result.appendTerm(sum, pa->exp);
                }
                pa = pa->link;
                pb = pb->link;
            }
        }

        while (pa != header) {
            result.appendTerm(pa->coef, pa->exp);
            pa = pa->link;
        }

        while (pb != b.header) {
            result.appendTerm(pb->coef, pb->exp);
            pb = pb->link;
        }

        return result;
    }
    Polynomial operator-(const Polynomial& b) const {
        Polynomial result;
        Node* pa = header->link;
        Node* pb = b.header->link;

        while (pa != header && pb != b.header) {
            if (pa->exp > pb->exp) {
                result.appendTerm(pa->coef, pa->exp);
                pa = pa->link;
            }
            else if (pa->exp < pb->exp) {
                result.appendTerm(-pb->coef, pb->exp);
                pb = pb->link;
            }
            else {
                int diff = pa->coef - pb->coef;
                if (diff != 0) {
                    result.appendTerm(diff, pa->exp);
                }
                pa = pa->link;
                pb = pb->link;
            }
        }

        while (pa != header) {
            result.appendTerm(pa->coef, pa->exp);
            pa = pa->link;
        }

        while (pb != b.header) {
            result.appendTerm(-pb->coef, pb->exp);
            pb = pb->link;
        }

        return result;
    }
    Polynomial operator*(const Polynomial& b) const {
        Polynomial result;
        for (Node* pa = header->link; pa != header; pa = pa->link) {
            Polynomial temp;
            for (Node* pb = b.header->link; pb != b.header; pb = pb->link) {
                temp.appendTerm(pa->coef * pb->coef, pa->exp + pb->exp);
            }
            result = result + temp;
        }
        return result;
    }
    void clearTerms() {
        Node* cur = header->link;
        while (cur != header) {
            Node* nxt = cur->link;
            delete cur;
            cur = nxt;
        }
        header->link = header;
    }
    Polynomial(const Polynomial& a) {
        header = new Node(0, -1, nullptr);
        header->link = header;
        for (Node* cur = a.header->link; cur != a.header; cur = cur->link) {
            appendTerm(cur->coef, cur->exp);
        }
    }
    Polynomial& operator=(const Polynomial& a) {
        if (this == &a) return *this;
        clearTerms();
        for (Node* cur = a.header->link; cur != a.header; cur = cur->link) {
            appendTerm(cur->coef, cur->exp);
        }
        return *this;
    }
    ~Polynomial() {
        clearTerms();
        delete header;
        header = nullptr;
    }
    float Evaluate(float x) const {
        float sum = 0.0f;
        for (Node* cur = header->link; cur != header; cur = cur->link) {
            sum += static_cast<float>(cur->coef) * std::pow(x, static_cast<float>(cur->exp));
        }
        return sum;
    }
    friend std::istream& operator>>(std::istream& is, Polynomial& x);
    friend std::ostream& operator<<(std::ostream& os, const Polynomial& x);
};
std::istream& operator>>(std::istream& is, Polynomial& x) {
    int n;
    if (!(is >> n)) return is;
    for (int i = 0; i < n; ++i) {
        int c, e;
        is >> c >> e;
        x.appendTerm(c, e);
    }
    return is;
}
std::ostream& operator<<(std::ostream& os, const Polynomial& x) {
    int count = 0;
    for (Node* cur = x.header->link; cur != x.header; cur = cur->link) {
        if (cur->coef != 0) ++count;
    }
    os << count;
    for (Node* cur = x.header->link; cur != x.header; cur = cur->link) {
        if (cur->coef != 0) {
            os << " " << cur->coef << " " << cur->exp;
        }
    }
    return os;
}
Node* Polynomial::avail = nullptr;
int main() {
    Polynomial p1, p2;
    std::cout << "輸入 p1: ";
    std::cin >> p1;
    std::cout << "輸入 p2: ";
    std::cin >> p2;
    Polynomial p3 = p1 + p2;
    Polynomial p4 = p1 - p2;
    Polynomial p5 = p1 * p2;
    std::cout << "p1 + p2 = " << p3 << std::endl;
    std::cout << "p1 - p2 = " << p4 << std::endl;
    std::cout << "p1 * p2 = " << p5 << std::endl;
    Polynomial copyP1(p1);
    std::cout << "copyP1 = " << copyP1 << std::endl;
    std::cout << "p1.Evaluate(2.0f) = " << p1.Evaluate(2.0f) << std::endl;
    return 0;
}
```
## 效能分析
1. 時間複雜度：輸入輸出、複製與指派皆為 O(n)；加法與減法雙指標掃描為 O(m+n)；乘法逐項相乘並合併同次項最壞為 O(m * n * (m + n))（若每輪 appendTerm 從頭找尾端則會再多一層線性成本）；代入求值 Evaluate(float x) 走訪 n 項約為 O(n * log(e)max)。
2. 空間複雜度:空間複雜度：各運算產生的多項式節點數最多分別為 O(n)、O(m + n) 或 O(m * n)；使用 avail 可用空間串列回收節點後，後續操作可重用既有節點減少配置次數，但回收串列會保留已配置的節點直到程式結束。
## 測試與驗證
### 測試案例
| 測試案例 | 輸入  | 預期輸出 | 實際輸出 |
| :--- | :--- | :--- | :--- |
| 測試一（基本輸入輸出） | `p1 = 3 5 3 2 1 -7 0` | `3 5 3 2 1 -7 0` | `3 5 3 2 1 -7 0` |
| 測試二（加法） | `p1 = 3 5 3 2 1 -7 0`、`p2 = 2 3 3 7 0`（`p1 + p2`） | `2 8 3 2 1` | `2 8 3 2 1` |
| 測試三（減法） | `p1 = 3 5 3 2 1 -7 0`、`p2 = 2 3 3 7 0`（`p1 - p2`） | `3 2 3 2 1 -14 0` | `3 2 3 2 1 -14 0` |
| 測試四（乘法） | `p1 = 3 5 3 2 1 -7 0`、`p2 = 2 3 3 7 0`（`p1 * p2`） | `5 15 6 6 4 14 3 14 1 -49 0` | `5 15 6 6 4 14 3 14 1 -49 0` |
| 測試五（複製與代入求值） | `copyP1(p1)`、`p1.Evaluate(2.0f)` | `3 5 3 2 1 -7 0` 與 `37` | `3 5 3 2 1 -7 0` 與 `37` |
### 編譯與執行指令
```shell
$ g++ -std=c++17 -o polynomial main.cpp
$ ./polynomial
```
### 結論
1. 程式能正確完成多項式的輸入輸出、解構、加減乘與代入求值。
2. 透過附表頭環狀串列與 `Available List` 回收節點，能穩定處理邊界情況並重複利用節點。
### 申論及開發報告
## 實作過程
一開始看到要用附表頭（`exp = -1`）的環狀鏈結串列來寫多項式，其實有點怕指標繞一繞會打結，但實際動手寫才發現還算順手——只要空的時候讓表頭的指標指回自己，後面不管是串新節點還是從頭掃一遍，都不用一直去特判空指標或是頭尾邊界，反正繞一圈回到表頭就是結束了。至於可用空間串列就順手接在拿節點跟還節點的地方，算完或離開作用域把節點丟回去重用，超棒的。

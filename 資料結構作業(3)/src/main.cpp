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


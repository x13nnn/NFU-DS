#include <iostream>

// 我先把多項式的一項放到一個小節點裡面。
class Polynomial {
private:
    struct Node {
        int coef;       // 前面的係數，例如 3x 的 3
        int exp;        // x 的次方數字
        Node* link;     // 下一個節點的位址

        Node(int c = 0, int e = 0) : coef(c), exp(e), link(0) {}
    };

    Node* header;             // 這個是頭，主要是拿來當起點和終點
    static Node* available;   // 刪掉的節點先不要丟，放到這裡

    // 要新的節點時，先看看回收區有沒有可以拿的。
    Node* GetNode(int coef, int exp) {
        if (available == 0) return new Node(coef, exp);

        Node* node = available;
        available = available->link;
        node->coef = coef;
        node->exp = exp;
        return node;
    }

    // 這個節點不用了，就先接到回收區裡面。
    void Recycle(Node* node) {
        node->link = available;
        available = node;
    }

    // 把多項式裡的項目清掉，但是節點留著下次用。
    void Clear() {
        while (header->link != header) {
            Node* first = header->link;
            header->link = first->link;
            Recycle(first);
        }
    }

    // 加入一項，順便處理指數一樣的情況。
    void AddTerm(int coef, int exp) {
        if (coef == 0) return;

        // before 是前一個，current 是現在看到的這一個。
        Node* before = header;
        Node* current = header->link;

        while (current != header && current->exp > exp) {
            before = current;
            current = current->link;
        }

        // 指數一樣就直接加係數，不一樣才要建立新節點。
        if (current != header && current->exp == exp) {
            current->coef += coef;
            if (current->coef == 0) {
                before->link = current->link;
                Recycle(current);
            }
        } else {
            Node* node = GetNode(coef, exp);
            node->link = current;
            before->link = node;
        }
    }

    void CopyFrom(const Polynomial& other) {
        // 不直接共用節點，慢慢一項一項複製過去。
        for (Node* p = other.header->link; p != other.header; p = p->link)
            AddTerm(p->coef, p->exp);
    }

public:
    Polynomial() {
        header = new Node();
        // 一開始裡面沒有資料，所以 header 先指回自己。
        header->link = header;
    }

    Polynomial(const Polynomial& other) : Polynomial() {
        // 先做一個空的，再把另一個裡面的東西抄過來。
        CopyFrom(other);
    }

    Polynomial& operator=(const Polynomial& other) {
        // 如果是自己指定給自己，就不用特別做事情。
        if (this != &other) {
            Clear();
            CopyFrom(other);
        }
        return *this;
    }

    ~Polynomial() {
        // 先處理裡面的節點，最後再處理 header。
        Clear();
        delete header;
    }

    Polynomial operator+(const Polynomial& other) const {
        // 先把自己當成答案，再把右邊一項一項加進來。
        Polynomial answer(*this);
        for (Node* p = other.header->link; p != other.header; p = p->link)
            answer.AddTerm(p->coef, p->exp);
        return answer;
    }

    Polynomial operator-(const Polynomial& other) const {
        // 減法我就把右邊的係數加負號，當成加法處理。
        Polynomial answer(*this);
        for (Node* p = other.header->link; p != other.header; p = p->link)
            answer.AddTerm(-p->coef, p->exp);
        return answer;
    }

    Polynomial operator*(const Polynomial& other) const {
        Polynomial answer;
        // 左邊每一項都要去乘右邊每一項，這裡所以有兩層迴圈。
        for (Node* a = header->link; a != header; a = a->link)
            for (Node* b = other.header->link; b != other.header; b = b->link)
                answer.AddTerm(a->coef * b->coef, a->exp + b->exp);
        return answer;
    }

    float Evaluate(float x) const {
        float answer = 0;
        for (Node* p = header->link; p != header; p = p->link) {
            // 先把 x 的次方算出來，再乘這一項的係數。
            float power = 1;
            for (int i = 0; i < p->exp; ++i)
                power *= x;
            answer += p->coef * power;
        }
        return answer;
    }

    friend std::istream& operator>>(std::istream& in, Polynomial& p) {
        int count;
        if (!(in >> count)) return in;
        if (count < 0) {
            in.setstate(std::ios::failbit);
            return in;
        }

        // 先讀到另一個暫存的地方，確認沒問題再放進 p。
        Polynomial input;
        int previousExp = 0;
        for (int i = 0; i < count; ++i) {
            int coef, exp;
            if (!(in >> coef >> exp)) return in;
            if (exp < 0 || (i > 0 && exp >= previousExp)) {
                in.setstate(std::ios::failbit);
                return in;
            }
            input.AddTerm(coef, exp);
            previousExp = exp;
        }

        p = input;
        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const Polynomial& p) {
        // 題目的格式是先印有幾項，再印係數和指數。
        int count = 0;
        for (Node* n = p.header->link; n != p.header; n = n->link)
            ++count;

        out << count;
        for (Node* n = p.header->link; n != p.header; n = n->link)
            out << ' ' << n->coef << ' ' << n->exp;
        return out;
    }
};

Polynomial::Node* Polynomial::available = 0;

int main() {
    Polynomial a, b;
    float x;

    if (!(std::cin >> a >> b >> x)) {
        std::cout << "Input format error\n";
        return 1;
    }

    Polynomial copy(a);
    Polynomial assigned;
    assigned = b;

    std::cout << "A: " << a << '\n';
    std::cout << "B: " << b << '\n';
    std::cout << "A + B: " << a + b << '\n';
    std::cout << "A - B: " << a - b << '\n';
    std::cout << "A * B: " << a * b << '\n';
    std::cout << "A(" << x << "): " << a.Evaluate(x) << '\n';
    std::cout << "Copy of A: " << copy << '\n';
    std::cout << "Assigned from B: " << assigned << '\n';
    return 0;
}


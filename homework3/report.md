# 41241127

作業三

## 解題說明

這題是要做一個多項式的程式。程式要可以輸入和輸出多項式，也要可以做複製、加法、減法、乘法，還要可以把一個數字代進去算答案。

剛開始看到循環鏈結串列、header node 和 available list 這些名詞時，我其實不太懂，所以我是先從一個節點開始想。每一項多項式放在一個節點裡面，再用 link 把很多節點接起來。

例如輸入下面這一串：

```text
3 2 2 -1 1 4 0
```

最前面的 3 表示有三項。後面每兩個數字一組，分別是係數和指數，所以它表示 2x^2、-x 和 4。

我的做法是先做節點，再做新增、刪除和回收，最後才把加法、減法、乘法和輸入輸出接起來。

## 程式實作

Node 是我用來放一項多項式的小盒子。coef 放係數，exp 放指數，link 放下一個節點的位置。

例如 2x^2-x+4 可以想成：

```text
header -> [2, 2] -> [-1, 1] -> [4, 0] -> header
```

方括號裡第一個是係數，第二個是指數。最後一項接回 header，所以走到 header 就表示走完了。

### header

header 是一個特別的節點，不算在多項式項數裡。它主要是讓串列有一個固定的起點和結束位置。

空多項式的時候是 header 指回 header。這樣寫一開始有點不習慣，但後面判斷串列結束時比較方便。

### available

available 是被刪除節點的回收區。比如兩個相同指數的項目加起來變成 0，就可以把那個節點從串列拿掉，然後放到 available。

之後要建立新節點時，先去 available 看看有沒有可以使用的節點。有的話就拿來改資料，沒有才使用 new 建立。

### 新增項目

AddTerm 是用來加入一項的函式。它會從串列前面開始找位置。

如果指數相同，就把係數加起來。如果沒有相同指數，就建立新節點放在正確位置。如果加完係數變成 0，就把節點跳過，並放回 available。

before 是前一個節點，current 是現在看到的節點。插入時要先讓新節點接到 current，再讓 before 接到新節點。這裡的 link 很容易接錯，所以我有特別留意。

### 複製和運算

複製時不能只複製節點位址，因為兩個多項式會共用資料。程式用 CopyFrom 一項一項重新建立，所以兩個多項式會分開。

加法是先複製左邊，再把右邊的每一項加入。減法是把右邊的係數加上負號後再加入。乘法是左邊每一項去乘右邊每一項，再合併相同的指數。

Evaluate 是把數字代進多項式。程式用迴圈一直乘，先算出每一項的次方，再乘上係數，最後把所有項目加起來。

### 輸入和輸出

operator>> 負責輸入，operator<< 負責輸出。輸入時會檢查項數和指數順序。如果輸入的指數沒有由大到小，就會顯示錯誤。

主程式會輸入 A、B 和 x，然後把加法、減法、乘法、代入、複製和指定的結果印出來。

### 完整程式碼

```cpp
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
```

## 效能分析

若以鏈結串列（Linked List）實作多項式（第一筆有 m個節點、第二筆有 n 個節點），各操作的時間與空間複雜度可歸納如下：在單一插入 AddTerm 與走訪輸出 Print 時，由於需循序搜尋插入點或走訪全部節點，最壞情況皆為 $O(n)$；若將 AddTerm 作為核心原語進行整筆複製或輸入，重複執行 n 次線性搜尋便會累積成 O(n^2)。進行加法或減法時，合併後規模達 m+n，若反覆搜尋同次方節點進行插入與合併，最壞時間複雜度約為 O((m+n)^2)。多項式乘法則需對 m 項與 n$項做笛卡兒積式的兩兩相乘（O(m \cdot n)），若每次結果寫入或合併同次方項還需額外花費 k 的搜尋或調整成本，整體時間複雜度會進一步放大為O(m \cdot n \cdot k)。至於 Evaluate 代入求值，則須依各項次方進行次方運算並累加，計算量與次方大小相關；最後，儲存 $n$ 個節點所需的記憶體空間為 O(n)。

## 測試與驗證

編譯和執行指令：

```shell
$ g++ homework3/src/main.cpp -std=c++17 -Wall -Wextra -pedantic -o homework3.exe
$ .\homework3.exe
```

一般測試輸入：

```text
3 2 2 -1 1 4 0
2 3 1 5 0
2
```

實際輸出：

```text
A: 3 2 2 -1 1 4 0
B: 2 3 1 5 0
A + B: 3 2 2 2 1 9 0
A - B: 3 2 2 -4 1 -1 0
A * B: 4 6 3 7 2 7 1 20 0
A(2): 10
Copy of A: 3 2 2 -1 1 4 0
Assigned from B: 2 3 1 5 0
```

1. 兩邊項數都輸入 0，確認空多項式可以正常處理。
2. 相同指數的係數相加變成 0，確認節點會被刪除。
3. 輸入錯誤的指數順序，確認會顯示 Input format error。
4. 輸入負數代入，確認 Evaluate 可以算出結果。
5. 測試複製建構子和指定運算子，確認資料沒有消失。

## 效能量測

我用 25多項式測試。每項係數先設成 1

25 項：38.1、38.0、39.4 毫秒，平均 38.5 毫秒。


項數變多後，花的時間通常也會變多，因為乘法要一直配對項目，還要找相同的指數。這些時間會受到電腦當時狀況影響，所以只當作這次測試的參考。

## 申論及開發報告

我剛開始看到這題時，其實不太知道循環鏈結串列是在做什麼。後來我先把一個節點想成小盒子，裡面放係數、指數和下一個節點的位置，才比較能理解。

我覺得最容易弄錯的是 link。新增時要先讓新節點接到原本的下一個節點，再讓前一個節點接到新節點。刪除時則是讓前一個節點直接接到被刪節點的下一個節點。

header 可以讓空串列也有固定的位置，available 則是拿來保留刪掉的節點。這兩個地方是我看題目後比較需要花時間理解的部分。

這個版本直接把 Node 寫在 Polynomial 裡面，沒有再另外寫通用的 Chain 模板。這樣寫比較直接，我自己比較容易從頭看到尾。雖然不是最快的寫法，但是目前比較能看懂每一段在做什麼。

# 41241127

作業三

## 解題說明


這次的題目主要是要做一個多項式的程式。剛開始看到題目的時候，我覺得 circular linked list、header node 和 available list 這些名詞有點多，所以我沒有一開始就全部一起想，而是先把一個節點怎麼存資料想清楚。

程式要可以輸入和輸出多項式，也要可以做 加減乘除，還要可以把一個數字代進去算答案。


```

最前面的 3 表示有三項，後面兩個數字一組：

- 2 2 表示係數 2、指數 2，也就是 2x^2。
- -1 1 表示係數 -1、指數 1，也就是 -x。
- 4 0 表示係數 4、指數 0，也就是 4。

所以這串資料其實就是 2x^2-x+4。

### 解題方法

我先把一項資料放進一個 Node。Node 裡面有係數、指數，還有下一個節點的位置。

很多個 Node 接起來之後，就是一個多項式。新增資料時，我會從前面開始找位置。如果找到相同的指數，就把係數加起來。如果加完變成 0，就把那個節點拿掉。

我的步驟大概是：

1. 先做 Node，讓它可以放一項多項式。
2. 用 header 當成固定的頭和結尾。
3. 把每一項照指數由大到小接起來。
4. 做新增、刪除和節點回收。
5. 再做多項式的加法、減法、乘法。
6. 最後補上輸入、輸出和測試。

## 程式實作

### Algorithm Design & Programming

### 1. Node 節點

我把 Node 想成一個小盒子，每個盒子只放一項，不是把整個多項式都放在一起。

Node 裡面有三個欄位：

- `coef` 是係數，例如 3x 的係數是 3。
- `exp` 是指數，例如 3x^2 的指數是 2。
- `link` 是下一個節點的位置。

例如 2x^2-x+4，可以想成：

```
header -> [2, 2] -> [-1, 1] -> [4, 0] -> header
```

方括號裡面是係數和指數。最後一個節點接回 header，所以走到 header 就知道資料走完了。

### 2. header

`header` 是一個特別的節點，它不算在多項式項數裡。它主要是讓串列有一個固定的位置可以開始，也有一個固定的位置可以結束。

如果是空多項式，就是：

```
header -> header
```

這樣程式就不用一直另外判斷第一個節點是不是不存在。這個地方一開始我覺得有點奇怪，但畫成圖之後就比較容易懂。

### 3. available

題目要求使用 available list。我的理解是，節點刪除後先不要丟掉，而是先放到回收區。

例如 x^2 和 -x^2 加起來是 0，x^2 那個節點就不需要了。這時候程式會把它從原本的串列拿掉，接到 `available`。

之後如果要再建立一個新的節點，`GetNode` 會先看 available 裡面有沒有可以拿的。有的話就把舊節點的係數和指數改掉，繼續拿來用；沒有的話才用 `new` 建立。

所以這幾個東西可以簡單記成：

- `GetNode`：拿一個可以用的節點。
- `Recycle`：把不用的節點放回去。
- `available`：放回收節點的地方。

### 4. AddTerm

`AddTerm` 是我拿來加入一項的函式。因為加法、減法、乘法都會需要加入資料，所以我把共同的部分寫在這裡。

裡面有 `before` 和 `current`：

- `before` 是目前節點的前一個。
- `current` 是現在看到的節點。

程式會從頭找，因為目前的資料是照指數由大到小排列。如果指數一樣，就直接加係數。如果沒有一樣的，就建立新節點插入中間。

例如：

```
2x^2 + 3x^2 = 5x^2
```

如果加完係數變成 0，就讓前一個節點直接接到下一個節點：

```
before -> current -> next
變成
before -> next
```

這樣 current 就被移出去了，之後再放到 available。

### 5. Clear 和解構子

`Clear` 是把多項式裡的資料節點拿掉。這裡不是直接把節點刪掉，而是放回 available，這樣以後還能重複使用。

解構子是在物件結束時執行。它會先清掉多項式裡的資料，最後再刪掉 header。這樣做是因為 header 還要先拿來處理裡面的節點。

### 6. 複製

複製時不能只複製節點位址。因為如果兩個多項式共用同一串節點，改一個可能會連另一個一起改掉。

所以我用 `CopyFrom` 一項一項重新建立。雖然這樣看起來比較慢，但是兩個多項式的資料就分開了，會比較安全。

這兩段分別是在測試複製建構子和指定運算子：

```
Polynomial copy(a);
assigned = b;
```

### 7. 加法、減法和乘法

加法是先把左邊複製到 answer，再把右邊每一項加入去。

減法的想法和加法差不多，只是把右邊的係數先加負號。例如右邊係數是 3，減法時就當成 -3 加進去。

乘法就比較單純，但是需要兩層迴圈。左邊每一項都要乘右邊每一項：

```
(2x^2)(3x) = 6x^3
```

乘完之後如果有相同的指數，就交給 `AddTerm` 合併。

### 8. Evaluate

`Evaluate(x)` 是把 x 的數字代進多項式

例如 x^2+1 代入 2：

```
2^2 + 1 = 5
```

程式裡面沒有使用很複雜的寫法，就是用迴圈一直乘 x，算出每一項的次方，再乘上係數，最後把全部加起來

### 9. 輸入、輸出和 main

`operator>>` 負責讀入資料，`operator<<` 負責印出資料

輸入時我有檢查項數是不是負的，也檢查指數是不是由大到小。如果格式不對，就讓輸入失敗

輸入資料時先放在暫存的 Polynomial 裡，全部成功後才指定給原本的 p。這樣如果中途輸入錯誤，原本的資料不會被改得亂七八糟

main 裡面就是把前面寫好的功能拿來測試。它會輸入 A、B 和 x，然後印出加法、減法、乘法、代入、複製和指定的結果

### 完整程式碼

```cpp
#include <iostream>

// 先把多項式的一項放到一個小節點裡面
class Polynomial {
private:
    struct Node {
        int coef;       // 前面的係數，3x 的 3
        int exp;        // x 的次方數字
        Node* link;     // 下一個節點的位址

        Node(int c = 0, int e = 0) : coef(c), exp(e), link(0) {}
    };

    Node* header;             // 這個是頭，主要是拿來當起點和終點
    static Node* available;   // 刪掉的節點先不要丟，放到這裡

    // 要新的節點時，先看看回收區有沒有可以拿的
    Node* GetNode(int coef, int exp) {
        if (available == 0) return new Node(coef, exp);

        Node* node = available;
        available = available->link;
        node->coef = coef;
        node->exp = exp;
        return node;
    }

    // 這個節點不用了，就先接到回收區裡面
    void Recycle(Node* node) {
        node->link = available;
        available = node;
    }

    // 把多項式裡的項目清掉，但是節點留著下次用
    void Clear() {
        while (header->link != header) {
            Node* first = header->link;
            header->link = first->link;
            Recycle(first);
        }
    }

    // 加入一項，順便處理指數一樣的情況
    void AddTerm(int coef, int exp) {
        if (coef == 0) return;

        // before 是前一個，current 是現在看到的這一個。
        Node* before = header;
        Node* current = header->link;

        while (current != header && current->exp > exp) {
            before = current;
            current = current->link;
        }

        // 指數一樣就直接加係數，不一樣才要建立新節點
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
        // 一開始裡面沒有資料，所以 header 先指回自己
        header->link = header;
    }

    Polynomial(const Polynomial& other) : Polynomial() {
        // 先做一個空的，再把另一個裡面的東西抄過來
        CopyFrom(other);
    }

    Polynomial& operator=(const Polynomial& other) {
        // 如果是自己指定給自己，就不用特別做事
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
        // 先把自己當成答案，再把右邊一項一項加進來
        Polynomial answer(*this);
        for (Node* p = other.header->link; p != other.header; p = p->link)
            answer.AddTerm(p->coef, p->exp);
        return answer;
    }

    Polynomial operator-(const Polynomial& other) const {
        // 減法我就把右邊的係數加負號，當成加法處理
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
我是看每個迴圈大概會跑幾次來估計。

假設第一個多項式有 m 項，第二個有 n 項。

- `AddTerm` 可能要從第一項找到最後一項，所以最慢大約是 O(n)。
- 輸出要把每個節點看一次，所以是 O(n)。
- 複製時每一項都要重新加入，最慢大約是 O(n^2)。
- 加法和減法要一直找位置，最慢大約是 O((m+n)^2)。
- 乘法會讓左邊每一項配右邊每一項，先有 mn 次。如果還要找相同指數，就會再花時間，所以用 O(mnk) 表示。
- Evaluate 會照每一項的指數一直乘，指數越大，迴圈就會跑越多次。
- 如果有 n 個節點，存放資料需要 O(n) 空間。

這個版本主要是先把題目要求做出來，沒有特別寫很快的最佳化方法。

## 測試與驗證

### 編譯和執行指令

```shell
$ g++ homework3/src/main.cpp -std=c++17 -Wall -Wextra -pedantic -o homework3.exe
$ .\homework3.exe
```

### 測試一：一般例子

輸入：

```text
3 2 2 -1 1 4 0
2 3 1 5 0
2
```

這裡的 A 是 2x^2-x+4，B 是 3x+5，最後的 2 是代入 A 的數字。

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

我自己用算的確認 A+B：

```
2x^2-x+4+3x+5
=2x^2+2x+9
```

所以 A+B 的結果是對的，其他加減乘的輸出也一起檢查過。

### 測試二：空多項式

兩邊的項數都輸入 0，主要是看沒有任何資料節點時會不會出錯。結果會印出：

```
A: 0
B: 0
A + B: 0
A - B: 0
A * B: 0
```

### 測試三：係數變成 0

讓 A 是 x^2，B 是 -x^2。兩個相加之後應該是 0：

```
A + B: 0
```

這個案例可以看出相同指數合併和刪除節點有沒有成功。

### 測試四：錯誤輸入

輸入：

```
2 1 1 2 2
```

因為前面的指數是 1，後面卻變 2，沒有由大到小，所以會顯示：

```
Input format error
```

### 測試五：負數代入

輸入 x^3+1，代入 -2：

```
(-2)^3+1=-8+1=-7
```

所以程式輸出 A(-2) 是 -7。

這些測試有測一般運算、空多項式、節點刪除、錯誤輸入和負數代入。測完後我也重新編譯，程式可以正常跑。

## 效能量測

我用 25、50 和 75 項的多項式測試。每項係數先設成 1，然後重複做乘法 100 次。程式用 `-O2` 編譯，每個大小跑三次。

| 每個多項式的項數 | 第一次 | 第二次 | 第三次 | 平均 |
| ---: | ---: | ---: | ---: | ---: |
| 25 | 38.1 ms | 38.0 ms | 39.4 ms | 38.5 ms |
| 50 | 62.0 ms | 54.1 ms | 50.5 ms | 55.6 ms |
| 75 | 106.2 ms | 89.1 ms | 87.9 ms | 94.4 ms |

可以看出來項數變多時，時間通常也會變多。這是因為乘法要一直配對，還要找有沒有相同的指數。


## 申論及開發報告

我剛開始看到這題的時候，其實不太知道循環鏈結串列是在做什麼。後來我先把一個節點想成小盒子，裡面放係數、指數和下一個盒子的位址，才慢慢比較能理解。

我覺得最容易搞錯的地方是 `link`。因為只要有一個地方沒有接好，後面走訪時就可能走錯，甚至不知道什麼時候要停。後來用 header 當固定結束位置後，就比較好判斷。

新增時要先讓新節點接到原本的 current，再讓 before 接到新節點。刪除時則是讓 before 直接接到 current 的下一個節點。這幾行看起來不多，但是我實際寫的時候常常會漏掉其中一個連結。

available 我把它想成節點的回收區。節點刪除後先放著，下次要建立節點時可以拿回來用，這樣也有符合題目要求。

這個版本直接把 Node 寫在 Polynomial 裡，沒有另外做通用 Chain 模板。這樣程式比較直接，雖然不是最漂亮或最快的寫法，但是比較符合我目前可以理解和修改的程度。

做完後我比較知道鏈結串列不是把資料全部排在一起，而是每個節點自己存資料，再用 link 把它們接起來。這次最主要學到的是插入、刪除時指標一定要接對，還有複製時不能只複製節點位址。


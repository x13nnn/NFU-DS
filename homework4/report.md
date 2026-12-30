# 41241127

作業四

## 解題說明

### 題目在問什麼

這次作業是要做稀疏矩陣。稀疏矩陣就是矩陣裡面有很多 0，真正有數字的地方很少。

如果用一般的二維陣列，連 0 也要全部存起來，會用掉很多空間。所以這題只存不是 0 的資料。

每一筆資料要記錄它在第幾列、第幾欄，還有它的值。因為同一筆資料要同時按照列和欄找，所以一個節點會有 rowLink 和 colLink 兩個方向。

題目要求完成輸入、輸出、複製建構子、指定運算子、解構子、加法、減法、乘法和轉置。

### 我的解題方法

我一開始先把一個節點想成一個小盒子。盒子裡面放列、欄和值，然後再放兩個指標。

rowLink 是連到同一列的下一筆資料，colLink 是連到同一欄的下一筆資料。很多個節點接起來以後，就可以表示一個稀疏矩陣。

我的做法大概是：

1. 先建立主標頭、列標頭和欄標頭。
2. 輸入資料時，只建立不是 0 的節點。
3. 每個資料節點都要同時接到列串列和欄串列。
4. 做矩陣加法、減法和乘法。
5. 做轉置，把每一個節點的列和欄交換。
6. 刪除的節點放回 available，之後可以再使用。

## 程式實作

### Node 節點

Node 是存資料的小盒子。

row 是第幾列，col 是第幾欄，value 是這個位置的數字。

rowLink 會連到同一列的下一個節點，colLink 會連到同一欄的下一個節點。

另外，列標頭和欄標頭也使用 Node，只是它們不是一般的資料節點。這樣所有東西都可以用同一種結構處理。

### 主標頭和列欄標頭

主標頭叫做 head。它的 row 記錄總共有幾列，col 記錄總共有幾欄。

每一列有一個列標頭，每一欄有一個欄標頭。列標頭串成一條循環串列，欄標頭也串成另一條循環串列。

例如一個 2 乘 2 的矩陣，會有一個主標頭、兩個列標頭和兩個欄標頭。空的地方會接回自己的標頭，走到標頭時就表示這一列或這一欄走完了。

### available 回收區

available 是被刪除節點的回收區。

如果某個位置的值改成 0，這個資料節點就不需要留在矩陣裡面了。程式會先把它從列串列和欄串列拿掉，再放到 available。

下次要建立節點時，先看看 available 有沒有可以拿的。如果有，就改成新的 row、col 和 value 繼續使用；沒有才使用 new。

這部分是題目要求的節點回收，所以不能只把節點直接刪掉。

### setValue 和 getValue

setValue 是設定某一個位置的數字。

如果原本沒有資料而且新值不是 0，就建立新節點。如果原本已經有節點，就直接改 value。如果新值是 0，就把原本的節點移除。

因為一個資料節點同時在兩個方向裡面，所以刪除時 rowLink 和 colLink 都要一起改好。

getValue 是找某一個位置的值。如果找不到資料節點，就當成 0 回傳。

### 輸入和輸出

輸入檔案第一行是列數和欄數，後面每一行是列、欄和值。

例如：

```text
2 2
1 1 1
2 1 2
2 2 3
```

代表這是一個 2 乘 2 的矩陣，只有三個位置有資料。

程式內部使用從 0 開始的列和欄，所以讀入時會把檔案裡從 1 開始的編號減 1。輸出時再加回 1，讓輸出和輸入格式一樣。

### 矩陣加法和減法

加法是找到兩個矩陣相同的位置，然後把值加起來。

減法也是找相同位置，只是改成減掉另一個矩陣的值。

如果相加或相減後變成 0，setValue 會把那個節點移除，因為稀疏矩陣不用保留 0。

加法和減法需要兩個矩陣的大小相同，不一樣時程式會顯示錯誤。

### 矩陣乘法

矩陣乘法需要左邊矩陣的欄數等於右邊矩陣的列數。

程式會拿左邊矩陣的資料，去找右邊矩陣對應的列，把數字相乘，再加到結果矩陣的位置。

同一個位置可能會加很多次，所以每次都先取出原本的值，再加上新的乘積。

### 轉置

轉置就是把列和欄交換。

例如原本在第 1 列第 2 欄的資料，轉置後就會放到第 2 列第 1 欄。矩陣大小也要一起交換。

### 複製、指定和解構子

複製時不能只複製 head 的位址，因為那樣兩個矩陣會共用同一批節點。

程式的複製建構子會建立新的矩陣，再把原本的非零資料一個一個放進去。

指定運算子會先建立一份複本，再交換 head，這樣原本的資料也比較不會在過程中弄亂。

解構子會把資料節點、列標頭、欄標頭和主標頭放回 available。

### 完整程式碼

以下就是這次放在 homework4/src/main.cpp 的程式。

```cpp
#include <iostream>
#include <fstream>
using namespace std;

class Matrix {
private:
    // 每個節點可以是資料節點，也可以是列或欄的標頭節點。
    struct Node {
        int row;
        int col;
        int value;
        Node* rowLink;
        Node* colLink;
        Node* nextRowHeader;
        Node* nextColumnHeader;

        Node(int r = -1, int c = -1, int v = 0)
            : row(r), col(c), value(v), rowLink(nullptr), colLink(nullptr), nextRowHeader(nullptr), nextColumnHeader(nullptr) {}
    };

    Node* head; // 共用的主標頭，row 存列數，col 存欄數
    static Node* available; // 暫時放被刪掉、之後可以再用的節點

    Node* getNode(int row, int col, int value) {
        Node* node;
        if (available == nullptr) {
            node = new Node(row, col, value);
        } else {
            node = available;
            available = available->rowLink;
            node->row = row;
            node->col = col;
            node->value = value;
        }
        node->rowLink = nullptr;
        node->colLink = nullptr;
        node->nextRowHeader = nullptr;
        node->nextColumnHeader = nullptr;
        return node;
    }

    void returnNode(Node* node) {
        node->rowLink = available;
        available = node;
    }

    Node* getRowHead(int row) const {
        Node* current = head->nextRowHeader;
        while (current != head) {
            if (current->row == row) return current;
            current = current->nextRowHeader;
        }
        return nullptr;
    }

    Node* getColumnHead(int col) const {
        Node* current = head->nextColumnHeader;
        while (current != head) {
            if (current->col == col) return current;
            current = current->nextColumnHeader;
        }
        return nullptr;
    }

    void createEmpty(int rows, int cols) {
        if (rows < 0 || cols < 0)
            throw "Matrix dimensions cannot be negative.";

        head = getNode(rows, cols, 0);
        head->rowLink = head;
        head->colLink = head;
        head->nextRowHeader = head;
        head->nextColumnHeader = head;

        // 建立每一列的標頭節點，列標頭用 nextRowHeader 串成環狀串列。
        Node* lastRow = head;
        for (int i = 0; i < rows; ++i) {
            Node* rowHead = getNode(i, -1, 0);
            rowHead->rowLink = rowHead;
            lastRow->nextRowHeader = rowHead;
            lastRow = rowHead;
        }
        lastRow->nextRowHeader = head;

        // 建立每一欄的標頭節點，欄標頭用 nextColumnHeader 串成環狀串列。
        Node* lastColumn = head;
        for (int j = 0; j < cols; ++j) {
            Node* columnHead = getNode(-1, j, 0);
            columnHead->colLink = columnHead;
            lastColumn->nextColumnHeader = columnHead;
            lastColumn = columnHead;
        }
        lastColumn->nextColumnHeader = head;
    }

    // 找出指定位置的值；沒有資料節點時回傳 0。
    int getValue(int row, int col) const {
        Node* rowHead = getRowHead(row);
        if (rowHead == nullptr) return 0;

        Node* current = rowHead->rowLink;
        while (current != rowHead && current->col < col)
            current = current->rowLink;

        if (current != rowHead && current->col == col)
            return current->value;
        return 0;
    }

    // 設定某個位置的值。0 代表刪除該位置的資料節點。
    void setValue(int row, int col, int value) {
        if (row < 0 || row >= head->row || col < 0 || col >= head->col)
            throw "Matrix position is out of range.";

        Node* rowHead = getRowHead(row);
        Node* columnHead = getColumnHead(col);
        if (rowHead == nullptr || columnHead == nullptr) return;

        Node* previousRight = rowHead;
        while (previousRight->rowLink != rowHead && previousRight->rowLink->col < col)
            previousRight = previousRight->rowLink;
        Node* rightNode = previousRight->rowLink;
        bool existsInRow = (rightNode != rowHead && rightNode->col == col);

        Node* previousDown = columnHead;
        while (previousDown->colLink != columnHead && previousDown->colLink->row < row)
            previousDown = previousDown->colLink;
        Node* downNode = previousDown->colLink;
        bool existsInColumn = (downNode != columnHead && downNode->row == row);

        if (value == 0) {
            if (existsInRow) previousRight->rowLink = rightNode->rowLink;
            if (existsInColumn) previousDown->colLink = downNode->colLink;
            if (existsInRow) returnNode(rightNode);
        } else if (existsInRow) {
            rightNode->value = value;
        } else {
            Node* newNode = getNode(row, col, value);
            newNode->rowLink = rightNode;
            previousRight->rowLink = newNode;
            newNode->colLink = downNode;
            previousDown->colLink = newNode;
        }
    }

    void clear() {
        if (head == nullptr) return;

        // 透過每一列刪除資料節點，每個資料節點只會刪除一次。
        Node* rowHead = head->nextRowHeader;
        while (rowHead != head) {
            Node* nextRowHead = rowHead->nextRowHeader;
            Node* current = rowHead->rowLink;
            while (current != rowHead) {
                Node* next = current->rowLink;
                returnNode(current);
                current = next;
            }
            returnNode(rowHead);
            rowHead = nextRowHead;
        }

        // 資料節點已經刪除，接著刪除欄標頭。
        Node* columnHead = head->nextColumnHeader;
        while (columnHead != head) {
            Node* next = columnHead->nextColumnHeader;
            returnNode(columnHead);
            columnHead = next;
        }
        returnNode(head);
        head = nullptr;
    }

public:
    Matrix(int rows = 0, int cols = 0) : head(nullptr) {
        createEmpty(rows, cols);
    }

    // 複製建構子：建立一個新的矩陣，再把原本的資料逐筆複製過去。
    Matrix(const Matrix& other) : head(nullptr) {
        createEmpty(other.head->row, other.head->col);
        for (Node* rowHead = other.head->nextRowHeader;
             rowHead != other.head; rowHead = rowHead->nextRowHeader) {
            for (Node* current = rowHead->rowLink;
                 current != rowHead; current = current->rowLink) {
                setValue(current->row, current->col, current->value);
            }
        }
    }

    // 解構子：釋放矩陣使用的所有動態記憶體。
    ~Matrix() {
        clear();
    }

    // 指派運算子：先複製，再交換，避免自己指定給自己的問題。
    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            Matrix copy(other);
            Node* oldHead = head;
            head = copy.head;
            copy.head = oldHead;
        }
        return *this;
    }

    int rows() const { return head->row; }
    int cols() const { return head->col; }

    Matrix operator+(const Matrix& other) const {
        if (rows() != other.rows() || cols() != other.cols())
            throw "Addition requires matrices of the same size.";

        Matrix result(rows(), cols());
        for (Node* rowHead = head->nextRowHeader; rowHead != head; rowHead = rowHead->nextRowHeader) {
            for (Node* current = rowHead->rowLink; current != rowHead; current = current->rowLink)
                result.setValue(current->row, current->col, current->value);
        }
        for (Node* rowHead = other.head->nextRowHeader; rowHead != other.head; rowHead = rowHead->nextRowHeader) {
            for (Node* current = rowHead->rowLink; current != rowHead; current = current->rowLink) {
                int sum = result.getValue(current->row, current->col) + current->value;
                result.setValue(current->row, current->col, sum);
            }
        }
        return result;
    }

    Matrix operator-(const Matrix& other) const {
        if (rows() != other.rows() || cols() != other.cols())
            throw "Subtraction requires matrices of the same size.";

        Matrix result(rows(), cols());
        for (Node* rowHead = head->nextRowHeader; rowHead != head; rowHead = rowHead->nextRowHeader) {
            for (Node* current = rowHead->rowLink; current != rowHead; current = current->rowLink)
                result.setValue(current->row, current->col, current->value);
        }
        for (Node* rowHead = other.head->nextRowHeader; rowHead != other.head; rowHead = rowHead->nextRowHeader) {
            for (Node* current = rowHead->rowLink; current != rowHead; current = current->rowLink) {
                int difference = result.getValue(current->row, current->col) - current->value;
                result.setValue(current->row, current->col, difference);
            }
        }
        return result;
    }

    Matrix operator*(const Matrix& other) const {
        if (cols() != other.rows())
            throw "Multiplication requires A columns = B rows.";

        Matrix result(rows(), other.cols());
        // A 的每一個非零值，都拿去乘上 B 對應列的非零值。
        for (Node* rowHead = head->nextRowHeader; rowHead != head; rowHead = rowHead->nextRowHeader) {
            for (Node* a = rowHead->rowLink; a != rowHead; a = a->rowLink) {
                Node* bRowHead = other.getRowHead(a->col);
                if (bRowHead == nullptr) continue;

                for (Node* b = bRowHead->rowLink; b != bRowHead; b = b->rowLink) {
                    int oldValue = result.getValue(a->row, b->col);
                    result.setValue(a->row, b->col, oldValue + a->value * b->value);
                }
            }
        }
        return result;
    }

    Matrix Transpose() const {
        Matrix result(cols(), rows());
        for (Node* rowHead = head->nextRowHeader; rowHead != head; rowHead = rowHead->nextRowHeader) {
            for (Node* current = rowHead->rowLink; current != rowHead; current = current->rowLink)
                result.setValue(current->col, current->row, current->value);
        }
        return result;
    }

    friend istream& operator>>(istream& in, Matrix& matrix) {
        int rows, cols;
        if (!(in >> rows >> cols)) return in;
        if (rows < 0 || cols < 0) {
            in.setstate(ios::failbit);
            return in;
        }

        Matrix inputMatrix(rows, cols);
        int row, col, value;
        // 讀到檔案結尾為止，每一筆資料格式為：列、欄、數值。
        while (in >> row >> col >> value) {
            // 輸入使用 1 開始的列、欄編號，程式內部改成 0 開始。
            if (row < 1 || row > rows || col < 1 || col > cols) {
                in.setstate(ios::failbit);
                return in;
            }
            inputMatrix.setValue(row - 1, col - 1, value);
        }

        if (!in.eof()) return in;
        in.clear(in.rdstate() & ~ios::failbit);
        matrix = inputMatrix;
        return in;
    }

    friend ostream& operator<<(ostream& out, const Matrix& matrix) {
        out << matrix.rows() << " " << matrix.cols() << '\n';
        for (Node* rowHead = matrix.head->nextRowHeader;
             rowHead != matrix.head; rowHead = rowHead->nextRowHeader) {
            for (Node* current = rowHead->rowLink;
                 current != rowHead; current = current->rowLink) {
                out << current->row + 1 << " "
                    << current->col + 1 << " "
                    << current->value << '\n';
            }
        }
        return out;
    }
};

Matrix::Node* Matrix::available = nullptr;

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "使用方式：./homework4 A.txt B.txt\n";
        return 1;
    }

    ifstream fileA(argv[1]);
    ifstream fileB(argv[2]);
    if (!fileA || !fileB) {
        cerr << "無法開啟輸入檔案，請確認檔名及路徑。\n";
        return 1;
    }

    Matrix A, B;
    if (!(fileA >> A)) {
        cerr << "矩陣 A 輸入格式錯誤。\n";
        return 1;
    }
    if (!(fileB >> B)) {
        cerr << "矩陣 B 輸入格式錯誤。\n";
        return 1;
    }

    try {
        cout << "矩陣 A：\n" << A;
        cout << "\n矩陣 B：\n" << B;
        if (A.rows() == B.rows() && A.cols() == B.cols()) {
            cout << "\nA + B：\n" << (A + B);
            cout << "\nA - B：\n" << (A - B);
        } else {
            cout << "\nA 和 B 大小不同，不能進行加法及減法。\n";
        }

        if (A.cols() == B.rows())
            cout << "\nA * B：\n" << (A * B);
        else
            cout << "\nA * B 無法計算，因為 A 的欄數不等於 B 的列數。\n";

        cout << "\nA 的轉置：\n" << A.Transpose();
    } catch (const char* error) {
        cerr << "計算發生錯誤：" << error << '\n';
        return 1;
    }
    return 0;
}
```

## 效能分析

以下先用 R 表示列數，C 表示欄數，K 表示非零資料的數量。

建立空矩陣時，要建立 R 個列標頭和 C 個欄標頭，所以大約是 O(R+C)。

找列標頭或欄標頭時，程式是從頭開始找，所以分別會受到列數和欄數影響。

輸入和輸出要處理非零節點。因為 setValue 還要尋找正確位置，所以實際時間會比單純走訪節點多。

加法和減法要走過兩個矩陣的非零資料，並且一直查詢和修改結果，所以時間會和 K 以及搜尋標頭的時間有關。

轉置需要把每個非零節點看過一次，再放到交換列欄後的位置。

乘法要把左邊的資料和右邊對應的列配對，所以通常會比加法和減法花比較久。

空間方面，程式會建立列標頭、欄標頭和非零資料節點，所以大約是 O(R+C+K)。矩陣裡的 0 不會各自建立節點，這就是稀疏矩陣省空間的地方。

## 測試與驗證

### 編譯和執行指令

```shell
$ g++ homework4/src/main.cpp -std=c++17 -Wall -Wextra -pedantic -o homework4.exe
$ .\homework4.exe A.txt B.txt
```

這兩個輸入檔是我在本機測試時自己建立的，沒有放進 GitHub。執行程式時要把 A.txt 和 B.txt 放在執行檔可以找到的位置。

### 本機測試使用的 A.txt

```text
2 2
1 1 1
2 1 2
2 2 3
```

### 本機測試使用的 B.txt

```text
2 2
1 1 4
1 2 5
2 2 6
```

A 是：

```text
1 0
2 3
```

B 是：

```text
4 5
0 6
```

程式實際輸出 A+B：

```text
2 2
1 1 5
1 2 5
2 1 2
2 2 9
```

程式實際輸出 A-B：

```text
2 2
1 1 -3
1 2 -5
2 1 2
2 2 -3
```

程式實際輸出 A*B：

```text
2 2
1 1 4
1 2 5
2 1 8
2 2 28
```

程式實際輸出 A 的轉置：

```text
2 2
1 1 1
1 2 2
2 2 3
```

這次也有測到輸入檔案、加法、減法、乘法和轉置。程式最後有重新編譯，這些結果都有正常輸出。

## 效能量測

這一版先使用壓縮包附的兩個 2 乘 2 矩陣做功能測試。

目前還沒有另外測很多不同大小的矩陣，所以這裡先不亂填一堆時間數字。之後如果要測量，可以準備更多列、欄和非零節點，再記錄加法、乘法和轉置的時間。

## 申論及開發報告

我一開始看到這題時，覺得它比前面的多項式還要複雜，因為一個節點不只要接一個方向，還要同時接列和欄兩個方向。

後來我把一個節點想成一筆資料。它知道自己在第幾列、第幾欄，也知道自己的值。rowLink 是同一列的下一筆，colLink 是同一欄的下一筆，這樣就比較能理解兩條串列在做什麼。

這樣存稀疏矩陣的好處是只存有數字的地方，不用把很多 0 也建立成節點。缺點就是指標比較多，新增和刪除時很容易只接好一邊。

我覺得 setValue 是比較重要的地方，因為新增時要同時處理 rowLink 和 colLink，刪除時也要同時處理兩邊。如果只改一邊，從另一個方向找資料時就會出錯。

available 是題目要求的回收區。節點被刪除後不直接丟掉，下一次需要節點時可以再拿回來用。這部分一開始有點不懂，但把它當成節點暫存區後就比較容易理解。

這次的程式是使用壓縮包裡的寫法再整理，保留列串列、欄串列、矩陣運算和轉置。整體看起來指標很多，所以我寫報告時先把主標頭、列標頭、欄標頭和資料節點分開說，這樣比較不會全部混在一起。

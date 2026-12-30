Homework 4

## 解題說明

這次作業是要使用鏈結串列來完成稀疏矩陣。稀疏矩陣就是矩陣裡面有很多個 0，如果每一個位置都存起來，會浪費不少空間。所以這次只把不是 0 的數字存進節點裡面。


題目要求使用兩個方向來連接資料：一個方向是照著列的順序連接，另一個方向是照著欄的順序連接。這樣同一個資料節點就可以同時從列和欄找到。

### 解題策略

1. 先建立一個主標頭節點，用來記錄矩陣的列數和欄數。
2. 每一列建立一個列標頭，每一欄建立一個欄標頭。
3. 每個非零資料節點都有 `rowLink` 和 `colLink` 兩個指標。`rowLink` 連接同一列的下一個資料，`colLink` 連接同一欄的下一個資料。
4. 輸入資料時，只建立非零值的節點，並且依照列、欄的順序放好。
5. 再使用這個結構完成矩陣加法、減法、乘法和轉置。

## 程式實作

以下是本次程式使用的主要資料結構和完整程式：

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

每個節點會記錄自己的列、欄和數值。`rowLink` 是連接同一列的下一個節點，`colLink` 是連接同一欄的下一個節點。程式另外使用列標頭和欄標頭，讓每一列和每一欄都可以找到自己的資料。

### 主要函式說明

1. **`createEmpty()`**：先建立矩陣的主標頭，再依照列數和欄數建立列標頭、欄標頭。這時候還沒有放入任何非零資料。
2. **`getRowHead()` 和 `getColumnHead()`**：用來找到指定的列標頭或欄標頭，後面新增或尋找資料時會用到。
3. **`setValue()`**：把指定位置的數值放進矩陣。如果該位置原本有節點，就更新數值；如果新數值是 0，就把節點刪掉；如果原本沒有節點而且數值不是 0，就新增節點。
4. **`getValue()`**：查詢指定位置的數字。如果找不到資料節點，就代表該位置是 0。
5. **`operator>>`**：讀取矩陣資料。第一行是列數和欄數，後面每一行是列、欄、數值，讀到檔案結尾就停止。
6. **`operator<<`**：輸出矩陣大小和每個非零資料的位置。輸出時一樣按照列和欄的順序。
7. **複製建構子**：建立另一個矩陣，然後把原本矩陣的非零資料一個一個複製過去。這樣兩個矩陣會有自己的節點，不會共用同一批資料。
8. **`operator=`**：把右邊矩陣的內容複製到左邊矩陣。程式先建立複本，再交換標頭，避免自己指定給自己的情況。
9. **解構子 `~Matrix()`**：程式結束或矩陣被刪除時，會把資料節點、列標頭、欄標頭和主標頭放回 available-space list。
10. **`operator+()`**：先檢查兩個矩陣大小是否相同，再把兩個矩陣相同位置的數字相加，結果放進新的矩陣。
11. **`operator-()`**：做法和加法差不多，只是改成相同位置的數字相減。
12. **`operator*()`**：先確認左邊矩陣的欄數等於右邊矩陣的列數，再把左邊矩陣每個非零值，和右邊矩陣對應列的資料相乘並累加到結果位置。
13. **`Transpose()`**：把每個資料節點的列和欄交換，例如原本在第 1 列第 2 欄，轉置後就會放到第 2 列第 1 欄。

### 輸入資料格式

每個矩陣使用一個文字檔，格式如下：
```text
列數 欄數
列 欄 數值
列 欄 數值
...
```

列和欄的編號從 1 開始。例如 `1 2 8` 代表第 1 列、第 2 欄的值是 8。程式內部為了方便處理，會把編號轉成從 0 開始。輸入檔案最後一筆資料後直接結束即可，不需要另外輸入結束符號。

## 效能分析

以下的時間複雜度是依照程式目前的寫法估算。令 `R` 是列數、`C` 是欄數、`K` 是非零資料節點數量。

1. **建立空矩陣**：需要建立列標頭和欄標頭，所以時間複雜度為 `O(R + C)`。
2. **尋找列標頭或欄標頭**：目前是從主標頭開始逐個尋找，所以分別是 `O(R)` 和 `O(C)`。
3. **查詢及設定數值**：除了尋找標頭，還要在該列和該欄尋找位置。最差情況下會受到列數、欄數和非零節點數影響，可以用 `O(R + C + K)` 作為上界。
4. **輸入、輸出及複製**：需要處理標頭和非零節點，單純走訪資料是 `O(R + C + K)`；因為新增節點時還要尋找插入位置，實際最差情況會再受到 `setValue()` 搜尋成本影響。
5. **加法及減法**：會走訪兩個矩陣的非零節點，並透過查詢和設定函式更新結果。實際時間會受到 `setValue()` 的搜尋影響，最差情況可用 `O(K(R + C + K))` 作為較寬鬆的上界。
6. **轉置**：每個非零節點都會交換列、欄後放入新矩陣，走訪資料本身是 `O(K)`，加上新增節點的搜尋成本。
7. **乘法**：會依照左邊矩陣的非零節點，尋找右邊矩陣對應列，再把乘積累加到結果矩陣。因為過程中需要查詢和新增節點，時間會依非零節點分布而改變，不能只用一般的矩陣乘法公式直接代表這份程式的實際成本。

空間方面，矩陣會建立 `R` 個列標頭、`C` 個欄標頭，以及 `K` 個非零資料節點，所以空間複雜度是 `O(R + C + K)`。這種方式不需要替每個 0 都建立節點，比較適合非零資料比較少的矩陣。

## 測試與驗證

### 測試案例

這次使用兩個 2 × 2 的矩陣測試。輸入檔案 A.txt 和 B.txt 是我在本機測試時使用的檔案，沒有放進 GitHub。

輸入檔案 A.txt 的內容如下：
```text
2 2
1 1 1
2 1 2
2 2 3
```

輸入檔案 B.txt 的內容如下：
```text
2 2
1 1 4
1 2 5
2 2 6
```

程式執行後，得到以下結果：

| 測試項目 | 預期結果 | 執行結果 |
|---|---|---|
| A + B | `[[5, 5], [2, 9]]` | `[[5, 5], [2, 9]]` |
| A - B | `[[-3, -5], [2, -3]]` | `[[-3, -5], [2, -3]]` |
| A × B | `[[4, 5], [8, 28]]` | `[[4, 5], [8, 28]]` |
| A 的轉置 | `[[1, 2], [0, 3]]` | `[[1, 2], [0, 3]]` |

以上結果是使用本機準備的 A.txt、B.txt 實際編譯執行後確認的。

### 編譯與執行指令

使用 g++ 編譯：

```bash
g++ -std=c++17 -Wall -Wextra -pedantic homework4/src/main.cpp -o homework4
```

執行程式：

```bash
./homework4 A.txt B.txt
```

Windows PowerShell 也可以使用：

```shell
$ g++ homework4/src/main.cpp -std=c++17 -Wall -Wextra -pedantic -o homework4.exe
$ .\homework4.exe A.txt B.txt
```

程式會分別讀取兩個檔案，並輸出矩陣 A、矩陣 B、加法、減法、乘法和 A 的轉置結果。

### 結論

1. 這次使用十字交錯鏈結串列來存放稀疏矩陣，只有非零的數字會建立資料節點。
2. 每個資料節點同時使用 `rowLink` 和 `colLink` 連接，所以可以按照列或欄的方向找到資料。
3. 程式完成了題目要求的輸入、輸出、複製、指定、解構、加法、減法、乘法和轉置功能。
4. 從測試結果可以確認，這次使用的測試資料在加減乘和轉置後都得到預期結果。

## 申論及開發報告

### 為什麼使用鏈結串列

因為稀疏矩陣裡面有很多 0，如果使用一般二維陣列，就算某個位置是 0，還是會保留那個位置的空間。這次改成只儲存非零的數字，可以減少不必要的節點。

另外，這次的節點有兩個方向的連接方式。要找同一列的資料時，就使用 `rowLink`；要找同一欄的資料時，就使用 `colLink`。所以同一個節點可以同時放在列的串列和欄的串列裡面，不需要把資料複製成兩份。

### 加法、減法和乘法的想法

加法和減法都是處理相同位置的數字。程式先把 A 的非零資料放進結果矩陣，再走訪 B 的非零資料，找到結果矩陣相同的位置並更新數值。如果相加或相減後變成 0，`setValue()` 就會把那個節點放回 available-space list。

乘法的部分比較不一樣。矩陣相乘時，A 的某一列要和 B 的某一欄配對。程式先讀取 A 的非零節點，利用這個節點的欄編號找到 B 對應的列，再把兩邊的數值相乘，累加到結果矩陣對應的位置。

### 開發時需要注意的地方

1. **同一個節點有兩個方向**：新增節點時，不能只接上 `rowLink`，也要接上 `colLink`，不然從欄的方向就找不到資料。
2. **刪除節點時要一起處理兩邊**：如果某個位置變成 0，就要同時修改列串列和欄串列的連接，最後才能把節點放回 available-space list。
3. **複製時不能直接複製指標**：如果只把主標頭指標複製過去，兩個矩陣就會指向同一批節點，解構時容易發生重複釋放。因此複製建構子會重新建立節點。
4. **矩陣運算前要檢查大小**：加法和減法需要兩個矩陣大小相同；乘法則需要左邊矩陣的欄數等於右邊矩陣的列數。

這次作業讓我比較了解鏈結串列不只是單方向連接，也可以讓同一筆資料同時連接不同方向。剛開始看起來指標比較多，但把列標頭、欄標頭和資料節點分開理解後，就比較能知道每個指標的用途。

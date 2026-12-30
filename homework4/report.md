# [請填入學號]

Homework 4

## 解題說明

這次作業要做的是稀疏矩陣。平常用二維陣列存矩陣時，就算某個位置是 0，也會留一個位置給它。如果矩陣裡面大部分都是 0，就會用到不少其實沒有存資料的空間。

所以這次改成只存不是 0 的數字。每個數字除了記錄自己的值，也要記錄它在第幾列、第幾欄。題目指定要用兩個方向的鏈結串列，因此同一個資料可以從它所在的列找到，也可以從它所在的欄找到。

這份程式要完成的事情有：讀取和輸出矩陣、複製矩陣、指定矩陣、矩陣加法、減法、乘法，以及轉置。

### 解題步驟

我寫這份程式時，先從比較基本的部分開始，不是一開始就寫矩陣乘法。因為後面的運算都需要先能存取矩陣資料，所以我把流程分成幾個部分。

**第一步：決定一筆資料要存哪些內容。**

每個非零數字都要知道自己的列、欄和值，所以資料節點有 `row`、`col`、`value`。另外還有 `rowLink` 和 `colLink`，分別用來連到同一列及同一欄的下一個節點。

**第二步：先把矩陣的標頭建起來。**

矩陣有一個主標頭，裡面記錄總列數和總欄數。每一列和每一欄也各自有標頭。列標頭負責接該列的資料，欄標頭負責接該欄的資料。剛建立矩陣時，裡面還沒有非零資料。

**第三步：先完成新增、修改和查詢資料。**

`setValue()` 用來設定某個位置的數字，`getValue()` 用來取得某個位置的數字。這兩個功能完成後，其他矩陣運算就可以直接使用，不必每次都重新處理鏈結串列。

**第四步：處理輸入和輸出。**

輸入時先讀取矩陣的列數和欄數，再讀取每一筆非零資料的列、欄和值。輸出時則按照列的順序，把有存到的資料印出來。

**第五步：完成矩陣運算。**

先做加法和減法，再做乘法和轉置。加減法是處理相同位置的數字；乘法要依照矩陣乘法的規則配對；轉置則是把每筆資料的列和欄交換。

**第六步：補上複製和記憶體釋放。**

矩陣裡面有使用 `new` 建立節點，所以使用完要記得刪除。複製矩陣時也要建立新的節點，不能只把原本的指標複製過去。

## 程式實作

### 1. 節點和標頭

程式把節點寫在 `Matrix` 類別裡面。資料節點會使用 `row`、`col` 和 `value` 記錄位置和值；`rowLink` 是往右找同一列的資料，`colLink` 是往下找同一欄的資料。

另外，`nextRowHeader` 和 `nextColumnHeader` 是用來串接列標頭和欄標頭。主標頭會同時作為兩個標頭串列的結尾，所以這裡使用環狀的方式連接。

### 2. 建立空矩陣

`createEmpty()` 會先建立主標頭，再依照列數和欄數建立列標頭、欄標頭。假設建立 2 列 3 欄的矩陣，就會有 2 個列標頭和 3 個欄標頭。每個標頭一開始都先指向自己，表示目前還沒有資料接在後面。

### 3. 設定和查詢資料

`setValue(row, col, value)` 是新增資料時會用到的函式。它會先找到對應的列標頭和欄標頭，再分別沿著列和欄尋找要插入的位置。找到位置後，會把新節點同時接到兩個方向。

如果該位置已經有資料，就直接改掉原本的值。如果新值是 0，就把節點從列和欄兩邊的串列移除，再刪除節點。這樣矩陣裡就不會留下值為 0 的資料節點。

`getValue(row, col)` 則是沿著指定的列尋找欄位。如果找到就回傳該節點的值；如果沒有找到，就回傳 0。因為沒有建立節點的位置代表原本就是 0。

### 4. 輸入和輸出

`operator>>` 讓 `Matrix` 可以使用一般的輸入運算子讀取資料。檔案第一行放列數和欄數，後面每行放一筆「列 欄 數值」。讀取時會檢查位置有沒有超出矩陣範圍，並把檔案中從 1 開始的列、欄編號轉成程式內部從 0 開始的編號。

`operator<<` 則負責輸出矩陣大小和非零資料。程式依照列標頭走訪，每一列再沿著 `rowLink` 輸出資料，因此輸出順序會先按照列，再按照欄。

### 5. 複製、指定和解構

複製建構子會先建立一個相同大小的空矩陣，再把原本矩陣的非零資料逐筆放進去。這樣新舊矩陣各自有自己的節點，不會互相影響。

`operator=` 是指派運算子。程式先建立一份複本，再交換主標頭，原本的資料會由複本物件離開時的解構子釋放。

`~Matrix()` 會呼叫 `clear()`。`clear()` 先沿著每一列刪除資料節點和列標頭，再刪除欄標頭，最後刪除主標頭。資料節點只會沿著列方向刪除一次，避免同一個節點被重複刪除。

### 6. 矩陣加法和減法

加法和減法都要求兩個矩陣的列數、欄數相同。程式先建立結果矩陣，把第一個矩陣的資料複製進去，再走訪第二個矩陣，把相同位置的值加上去或減掉。

例如 A 的某個位置是 3，B 相同位置是 5，加法結果就是 8，減法結果就是 -2。如果運算後變成 0，`setValue()` 會把該位置的節點刪除。

### 7. 矩陣乘法

矩陣乘法的條件是左邊矩陣的欄數要等於右邊矩陣的列數。程式會先檢查這個條件，不符合就回報錯誤。

計算時，程式走訪 A 的非零資料。假設目前 A 的資料在第 `i` 列、第 `j` 欄，就去找 B 的第 `j` 列，把這一列中有資料的位置逐一拿來相乘。乘出來的結果會加到結果矩陣的對應位置。

這裡要注意，矩陣乘法不是相同位置直接相乘，而是要把一列和一欄中對應的數字相乘後加總。程式透過 A 的欄位置去找 B 的列，完成這個配對。

### 8. 矩陣轉置

`Transpose()` 會建立一個列數和欄數互換的新矩陣，再走訪原本的非零資料。每筆資料原本的 `row` 和 `col` 會交換後放到新矩陣。

例如原本在第 1 列、第 2 欄的數字，轉置後就會在第 2 列、第 1 欄。數字本身不會改變。

### 9. 完整程式碼

以下放上這次作業使用的完整 C++ 程式，報告前面的函式說明可以對照這份程式閱讀。

```cpp
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <iomanip>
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
            throw invalid_argument("Matrix dimensions cannot be negative.");

        head = new Node(rows, cols, 0);
        head->rowLink = head;
        head->colLink = head;
        head->nextRowHeader = head;
        head->nextColumnHeader = head;

        // 建立每一列的標頭節點，列標頭用 nextRowHeader 串成環狀串列。
        Node* lastRow = head;
        for (int i = 0; i < rows; ++i) {
            Node* rowHead = new Node(i, -1, 0);
            rowHead->rowLink = rowHead;
            lastRow->nextRowHeader = rowHead;
            lastRow = rowHead;
        }
        lastRow->nextRowHeader = head;

        // 建立每一欄的標頭節點，欄標頭用 nextColumnHeader 串成環狀串列。
        Node* lastColumn = head;
        for (int j = 0; j < cols; ++j) {
            Node* columnHead = new Node(-1, j, 0);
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
            throw out_of_range("Matrix position is out of range.");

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
            if (existsInRow) delete rightNode;
        } else if (existsInRow) {
            rightNode->value = value;
        } else {
            Node* newNode = new Node(row, col, value);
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
                delete current;
                current = next;
            }
            delete rowHead;
            rowHead = nextRowHead;
        }

        // 資料節點已經刪除，接著刪除欄標頭。
        Node* columnHead = head->nextColumnHeader;
        while (columnHead != head) {
            Node* next = columnHead->nextColumnHeader;
            delete columnHead;
            columnHead = next;
        }
        delete head;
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
            throw invalid_argument("Addition requires matrices of the same size.");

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
            throw invalid_argument("Subtraction requires matrices of the same size.");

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
            throw invalid_argument("Multiplication requires A columns = B rows.");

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
    } catch (const exception& error) {
        cerr << "計算發生錯誤：" << error.what() << '\n';
        return 1;
    }
    return 0;
}
```


## 效能分析

這裡用 `R` 表示列數、`C` 表示欄數、`K` 表示非零資料筆數。因為程式使用鏈結串列，找資料時需要從標頭開始往後找，所以不是每個操作都能像陣列一樣直接用位置取值。

- 建立矩陣：需要建立所有列標頭和欄標頭，時間大約是 `O(R + C)`。
- 找列標頭：最差需要走過所有列，約 `O(R)`。
- 找欄標頭：最差需要走過所有欄，約 `O(C)`。
- 查詢資料：要先找列標頭，再走訪該列的資料；最差情況會受到 `R` 和 `K` 影響。
- 新增或修改資料：除了找列標頭，也要在列和欄的串列中找插入位置；資料很多時，尋找時間也會增加。
- 加法和減法：會走訪兩個矩陣的非零資料，過程中還要查詢或更新結果矩陣，所以實際時間會受到資料分布和結果矩陣大小影響。
- 乘法：會依照 A 的非零資料去找 B 對應的列，再把能配對的資料相乘並累加，資料分布會影響執行時間。
- 轉置：會走訪原矩陣的非零資料，並把資料放進新的矩陣。

空間方面，除了非零資料節點，還要建立每一列和每一欄的標頭，因此使用空間約為 `O(R + C + K)`。這種存法在矩陣大部分都是 0 時比較省空間；如果矩陣幾乎每個位置都有數字，鏈結串列本身的指標也會占用額外空間。

## 測試與驗證

這次用兩個 2 × 2 的矩陣測試。輸入檔案的格式是第一行寫列數和欄數，後面每行寫一筆非零資料的列、欄和值。

A.txt：

```text
2 2
1 1 1
2 1 2
2 2 3
```

所以 A 是：

```text
1 0
2 3
```

B.txt：

```text
2 2
1 1 4
1 2 5
2 2 6
```

所以 B 是：

```text
4 5
0 6
```

### 手算結果

**加法 A + B：**

```text
[1 0]   [4 5]   [5 5]
[2 3] + [0 6] = [2 9]
```

**減法 A - B：**

```text
[1  0]   [4 5]   [-3 -5]
[2  3] - [0 6] = [ 2 -3]
```

**乘法 A × B：**

```text
第一列：1×4 + 0×0 = 4
       1×5 + 0×6 = 5

第二列：2×4 + 3×0 = 8
       2×5 + 3×6 = 28
```

結果是：

```text
4  5
8 28
```

**A 的轉置：**

```text
原本：       轉置後：
1 0          1 2
2 3          0 3
```

### 編譯和執行

在 `Homework4.cpp`、`A.txt` 和 `B.txt` 放在同一個資料夾的情況下，可以使用以下指令：

```bash
g++ -std=c++17 -Wall -Wextra -pedantic Homework4.cpp -o homework4
./homework4 A.txt B.txt
```

測試時可以把程式印出的加法、減法、乘法和轉置結果，跟上面的手算結果比較。這組測試資料的四種運算結果相同。

## 申論及開發報告

### 這次比較花時間的地方

我覺得比較需要注意的是新增和刪除資料。因為同一個資料節點同時接在列和欄的串列裡面，所以新增時要把兩邊都接好，刪除時也要從兩邊都移除。如果只改其中一個方向，之後從另一個方向找資料時就會出問題。

另一個要注意的是矩陣乘法。剛開始看公式時，容易把它跟相同位置相乘搞混。實際上是 A 的欄要對應 B 的列，配對後相乘，再把乘積加起來。

### 如果老師問我程式在做什麼

- **為什麼不把 0 存起來？** 因為這是稀疏矩陣，沒有資料節點的位置就當成 0，可以少存很多 0。
- **`rowLink` 和 `colLink` 有什麼差別？** `rowLink` 是沿著同一列找資料，`colLink` 是沿著同一欄找資料。
- **`setValue()` 在做什麼？** 把數字放到指定位置；如果位置已經有資料就修改，如果新值是 0 就刪除節點。
- **`getValue()` 找不到資料為什麼回傳 0？** 因為程式沒有建立的節點就代表那個位置是 0。
- **矩陣乘法怎麼做？** 用 A 的欄去找 B 對應的列，把可以配對的數字相乘，再加到結果矩陣。
- **轉置做了什麼？** 把每筆資料的列和欄交換，矩陣的列數和欄數也會交換。

### 結論

這次作業讓我練習用鏈結串列來存稀疏矩陣。實作時我先把節點、標頭和資料新增查詢完成，再利用這些功能做矩陣運算。比起直接使用二維陣列，這種方式需要多注意節點的連接，但矩陣裡面 0 很多時，就不用把每個 0 都存起來。

我目前用附上的 A.txt 和 B.txt 測試基本的加法、減法、乘法和轉置。之後如果要測試得更完整，還可以再增加不同大小、沒有非零資料，以及結果剛好變成 0 的測試案例。



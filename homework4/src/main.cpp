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



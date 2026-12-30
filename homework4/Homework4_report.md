# Homework 4

## 解題說明

本作業的主題為 **Sparse Matrix（稀疏矩陣）**。依照題目要求，使用鏈結串列儲存非零元素，並透過節點連結關係支援矩陣輸入、輸出、複製、指定、加法、減法、乘法與轉置等操作。

本報告先依照題目第 6 題整理雙向循環串列表示法的設計與實作需求；題目第 8 題則要求完成本節稀疏矩陣表示法中的完整鏈結串列系統，並包含 Exercise 6 所列功能。

### 1. 稀疏矩陣的資料表示

稀疏矩陣是指矩陣中大部分元素皆為 0 的矩陣。若直接使用一般二維陣列儲存，會配置大量空間給 0，因此本作業改以節點只記錄非零元素。

每個資料節點包含以下欄位：

- `row`：非零元素所在的列。
- `col`：非零元素所在的行。
- `value`：該位置所儲存的數值。
- `rowLink`：連接同一列中的下一個非零元素。
- `colLink`：連接同一行中的下一個非零元素。

另外，矩陣需要一個共用的 Header Node，記錄矩陣的列數、行數及相關串列資訊。

### 2. 雙循環鏈結串列設計

本題第 6 題要求使用兩組循環鏈結串列管理相同的非零元素：

#### A. Row List

- 透過 `rowLink` 將同一列的非零元素串接起來。
- 每一列內的節點依照 `col` 由小到大排列。
- 方便依照列的順序走訪矩陣元素。

#### B. Column List

- 透過 `colLink` 將同一行的非零元素串接起來。
- 每一行內的節點依照 `row` 由小到大排列。
- 方便依照行的順序走訪矩陣元素。

#### C. Header Node

兩組串列共用矩陣的 Header Node。Header Node 除了作為循環串列的結束標記，也需要保存矩陣維度等資訊。空矩陣時，各列與各行的串列仍應能正確回到 Header Node，避免走訪時發生無限迴圈或空指標問題。

### 3. 題目要求的函式

依照題目第 6 題，`Matrix` 類別至少需要實作下列功能：

| 項目 | 函式 | 功能 |
|---|---|---|
| (a) | `operator>>` | 讀取矩陣維度及非零元素，建立內部表示 |
| (b) | `operator<<` | 依列、行順序輸出矩陣內容 |
| (c) | Copy Constructor | 深層複製另一個稀疏矩陣 |
| (d) | `operator=` | 將另一個矩陣指定給目前物件 |
| (e) | Destructor | 釋放矩陣所配置的節點 |
| (f) | `operator+` | 計算兩個矩陣的加法 |
| (g) | `operator-` | 計算兩個矩陣的減法 |
| (h) | `operator*` | 計算兩個矩陣的乘法 |
| (i) | `Transpose()` | 建立並回傳目前矩陣的轉置矩陣 |

題目也要求說明每個函式的計算時間，並與課本本節使用的稀疏矩陣表示法比較。

### 4. 輸入與輸出規劃

#### A. 輸入運算子 `operator>>`

依照題目敘述，輸入資料包含矩陣維度，以及多筆 `(row, column, value)` 三元組。

- 第一行讀取矩陣的列數與行數。
- 後續每行讀取一筆非零元素的列、行及數值。
- 本程式採用 **0-based index**，也就是列與行從 0 開始編號。
- 三元組依照 `row` 遞增排列；同一列內再依照 `column` 遞增排列。
- 讀取結束後，將資料建立成內部的 Row List 與 Column List。
- 建立節點時，必須同時將該節點接入列串列及行串列，確保兩組串列指向相同的資料節點。

#### B. 輸出運算子 `operator<<`

輸出時以列為主要順序，並在同一列內依照行的順序輸出。可採用三元組格式呈現非零元素，並在輸出前清楚顯示矩陣維度。

**實際輸出格式：**（請依照完成的程式調整）

```text
rows columns
row column value
row column value
...
```

### 5. 矩陣運算設計

#### A. 加法 `operator+`

兩個矩陣必須具有相同的列數與行數。可依照 Row List 逐列合併兩個矩陣的非零元素：

- 若兩個節點位置相同，將數值相加。
- 若位置不同，先加入列、行位置較前面的元素。
- 若相加結果為 0，則不需要在結果矩陣中建立該節點。
- 處理完一方後，將另一方剩餘的非零元素加入結果。

#### B. 減法 `operator-`

兩個矩陣必須具有相同維度。處理方式與加法相似：

- 若兩個節點位置相同，將第一個矩陣的值減去第二個矩陣的值。
- 若只有第一個矩陣有該位置，保留其值。
- 若只有第二個矩陣有該位置，將其值取負後加入結果。
- 結果為 0 的元素不建立節點。

#### C. 乘法 `operator*`

若矩陣 A 的維度為 \(m \times n\)，矩陣 B 的維度必須為 \(n \times p\)，結果矩陣維度為 \(m \times p\)。

矩陣乘法依照 A 的每一列與 B 的每一行進行配對，當 A 的 `col` 與 B 的 `row` 相同時，將兩個元素相乘並累加至結果矩陣對應的位置。由於結果可能出現相同位置的多筆乘積，因此需要合併相同 `(row, col)` 的結果；若累加後為 0，則不保留該節點。

#### D. 轉置 `Transpose()`

轉置矩陣會交換原矩陣的列與行：

\[
A^T(i,j)=A(j,i)
\]

因此，原本節點的 `row` 與 `col` 需要交換，矩陣維度也由 \(m \times n\) 變成 \(n \times m\)。建立轉置矩陣時，必須重新建立兩組串列的連結關係，不能只交換節點中的座標而忽略串列順序。

### 6. 複製、指定與記憶體管理

- **Copy Constructor：** 必須建立新的 Header Node 與資料節點，不能讓兩個矩陣共用同一批節點。
- **Assignment Operator：** 先處理自我指定的情況，再釋放或回收目前物件的舊資料，最後深層複製來源矩陣。
- **Destructor：** 釋放所有資料節點及 Header Node，並確保每個節點只釋放一次。
- **雙串列節點管理：** 每個非零元素雖然同時出現在 Row List 與 Column List，但它實際上只有一個節點。因此釋放記憶體時，應選擇其中一組串列走訪並釋放，不能沿兩組串列各釋放一次。

## 程式實作

請將完成後的 C++ 程式碼放在本節。建議依照以下順序整理：

1. 定義矩陣節點結構，包含 `row`、`col`、`value`、`rowLink` 與 `colLink`。
2. 定義 Header Node 與矩陣維度資料。
3. 實作節點插入及刪除，確保同一節點同時正確連接 Row List 與 Column List。
4. 實作輸入、輸出及物件生命週期函式。
5. 實作加法、減法、乘法及轉置。
6. 在 `main()` 中建立測試矩陣並執行各項功能。

```cpp
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include <utility>

using namespace std;

template <class T>
class Matrix {
private:
    struct Node {
        int row, col;
        T value;
        Node* rowLink; // next node in the same row; for column headers, next column header
        Node* colLink; // next node in the same column; for row headers, next row header

        Node(int r = 0, int c = 0, const T& v = T())
            : row(r), col(c), value(v), rowLink(NULL), colLink(NULL) {}
    };

    Node* head;                    // shared matrix header
    int rows, cols, terms;
    vector<Node*> rowHeaders;      // one sentinel per row
    vector<Node*> colHeaders;      // one sentinel per column

    void Initialize(int r, int c) {
        if (r < 0 || c < 0)
            throw invalid_argument("Matrix dimensions cannot be negative.");

        rows = r;
        cols = c;
        terms = 0;
        head = new Node(rows, cols, T());

        rowHeaders.assign(rows, NULL);
        colHeaders.assign(cols, NULL);

        // Row-header chain is linked by colLink and ends at the shared head.
        Node* previous = head;
        for (int i = 0; i < rows; ++i) {
            rowHeaders[i] = new Node(i, -1, T());
            previous->colLink = rowHeaders[i];
            previous = rowHeaders[i];
        }
        previous->colLink = head;

        // Column-header chain is linked by rowLink and ends at the shared head.
        previous = head;
        for (int j = 0; j < cols; ++j) {
            colHeaders[j] = new Node(-1, j, T());
            previous->rowLink = colHeaders[j];
            previous = colHeaders[j];
        }
        previous->rowLink = head;

        for (int i = 0; i < rows; ++i)
            rowHeaders[i]->rowLink = rowHeaders[i];
        for (int j = 0; j < cols; ++j)
            colHeaders[j]->colLink = colHeaders[j];
    }

    void Destroy() {
        if (head == NULL) return;

        // Each data node is deleted exactly once, by traversing the row lists.
        for (int i = 0; i < rows; ++i) {
            Node* p = rowHeaders[i]->rowLink;
            while (p != rowHeaders[i]) {
                Node* next = p->rowLink;
                delete p;
                p = next;
            }
        }

        for (size_t i = 0; i < rowHeaders.size(); ++i)
            delete rowHeaders[i];
        for (size_t j = 0; j < colHeaders.size(); ++j)
            delete colHeaders[j];

        delete head;
        head = NULL;
        rows = cols = terms = 0;
        rowHeaders.clear();
        colHeaders.clear();
    }

    void AddValue(int r, int c, const T& value) {
        if (r < 0 || r >= rows || c < 0 || c >= cols)
            throw out_of_range("Matrix index out of range.");
        if (value == T()) return;

        Node* rowPrev = rowHeaders[r];
        Node* current = rowPrev->rowLink;
        while (current != rowHeaders[r] && current->col < c) {
            rowPrev = current;
            current = current->rowLink;
        }

        if (current != rowHeaders[r] && current->col == c) {
            T updated = current->value + value;
            if (updated != T()) {
                current->value = updated;
                return;
            }

            // Unlink from the row list.
            rowPrev->rowLink = current->rowLink;

            // Unlink the same node from the column list.
            Node* colPrev = colHeaders[c];
            while (colPrev->colLink != current)
                colPrev = colPrev->colLink;
            colPrev->colLink = current->colLink;

            delete current;
            --terms;
            return;
        }

        Node* node = new Node(r, c, value);

        // Insert into the row list, ordered by column.
        node->rowLink = current;
        rowPrev->rowLink = node;

        // Insert into the column list, ordered by row.
        Node* colPrev = colHeaders[c];
        Node* colCurrent = colPrev->colLink;
        while (colCurrent != colHeaders[c] && colCurrent->row < r) {
            colPrev = colCurrent;
            colCurrent = colCurrent->colLink;
        }
        node->colLink = colCurrent;
        colPrev->colLink = node;
        ++terms;
    }

    void CopyFrom(const Matrix& other) {
        for (int i = 0; i < other.rows; ++i) {
            Node* p = other.rowHeaders[i]->rowLink;
            while (p != other.rowHeaders[i]) {
                AddValue(p->row, p->col, p->value);
                p = p->rowLink;
            }
        }
    }

public:
    Matrix(int r = 0, int c = 0)
        : head(NULL), rows(0), cols(0), terms(0) {
        Initialize(r, c);
    }

    Matrix(const Matrix& other)
        : head(NULL), rows(0), cols(0), terms(0) {
        Initialize(other.rows, other.cols);
        CopyFrom(other);
    }

    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            Destroy();
            Initialize(other.rows, other.cols);
            CopyFrom(other);
        }
        return *this;
    }

    ~Matrix() {
        Destroy();
    }

    int Rows() const { return rows; }
    int Cols() const { return cols; }
    int Terms() const { return terms; }

    Matrix operator+(const Matrix& b) const {
        if (rows != b.rows || cols != b.cols)
            throw invalid_argument("Addition requires matrices of equal dimensions.");

        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i) {
            Node* p = rowHeaders[i]->rowLink;
            Node* q = b.rowHeaders[i]->rowLink;

            while (p != rowHeaders[i] && q != b.rowHeaders[i]) {
                if (p->col == q->col) {
                    result.AddValue(i, p->col, p->value + q->value);
                    p = p->rowLink;
                    q = q->rowLink;
                } else if (p->col < q->col) {
                    result.AddValue(i, p->col, p->value);
                    p = p->rowLink;
                } else {
                    result.AddValue(i, q->col, q->value);
                    q = q->rowLink;
                }
            }
            while (p != rowHeaders[i]) {
                result.AddValue(i, p->col, p->value);
                p = p->rowLink;
            }
            while (q != b.rowHeaders[i]) {
                result.AddValue(i, q->col, q->value);
                q = q->rowLink;
            }
        }
        return result;
    }

    Matrix operator-(const Matrix& b) const {
        if (rows != b.rows || cols != b.cols)
            throw invalid_argument("Subtraction requires matrices of equal dimensions.");

        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i) {
            Node* p = rowHeaders[i]->rowLink;
            Node* q = b.rowHeaders[i]->rowLink;

            while (p != rowHeaders[i] && q != b.rowHeaders[i]) {
                if (p->col == q->col) {
                    result.AddValue(i, p->col, p->value - q->value);
                    p = p->rowLink;
                    q = q->rowLink;
                } else if (p->col < q->col) {
                    result.AddValue(i, p->col, p->value);
                    p = p->rowLink;
                } else {
                    result.AddValue(i, q->col, T() - q->value);
                    q = q->rowLink;
                }
            }
            while (p != rowHeaders[i]) {
                result.AddValue(i, p->col, p->value);
                p = p->rowLink;
            }
            while (q != b.rowHeaders[i]) {
                result.AddValue(i, q->col, T() - q->value);
                q = q->rowLink;
            }
        }
        return result;
    }

    Matrix operator*(const Matrix& b) const {
        if (cols != b.rows)
            throw invalid_argument("Multiplication requires A.cols == B.rows.");

        Matrix result(rows, b.cols);
        for (int i = 0; i < rows; ++i) {
            map<int, T> sums;

            Node* aNode = rowHeaders[i]->rowLink;
            while (aNode != rowHeaders[i]) {
                int k = aNode->col;
                Node* bNode = b.rowHeaders[k]->rowLink;
                while (bNode != b.rowHeaders[k]) {
                    sums[bNode->col] += aNode->value * bNode->value;
                    bNode = bNode->rowLink;
                }
                aNode = aNode->rowLink;
            }

            for (typename map<int, T>::const_iterator it = sums.begin();
                 it != sums.end(); ++it) {
                if (it->second != T())
                    result.AddValue(i, it->first, it->second);
            }
        }
        return result;
    }

    Matrix Transpose() const {
        Matrix result(cols, rows);
        // Visiting the original column lists gives increasing original row order.
        for (int j = 0; j < cols; ++j) {
            Node* p = colHeaders[j]->colLink;
            while (p != colHeaders[j]) {
                result.AddValue(p->col, p->row, p->value);
                p = p->colLink;
            }
        }
        return result;
    }

    friend istream& operator>>(istream& is, Matrix& matrix) {
        int r, c;
        if (!(is >> r >> c)) return is;
        if (r < 0 || c < 0) {
            is.setstate(ios::failbit);
            return is;
        }

        Matrix input(r, c);
        int row, col;
        T value;
        int previousRow = -1;
        int previousCol = -1;

        // The assignment specifies that the final triple ends at end-of-file.
        while (true) {
            is >> ws;
            if (is.eof()) break;
            if (!(is >> row >> col >> value)) {
                is.setstate(ios::failbit);
                return is;
            }
            if (row < 0 || row >= r || col < 0 || col >= c ||
                row < previousRow ||
                (row == previousRow && col <= previousCol)) {
                is.setstate(ios::failbit);
                return is;
            }
            if (value != T())
                input.AddValue(row, col, value);
            previousRow = row;
            previousCol = col;
        }

        // EOF is the valid terminator for the final triple in this assignment.
        is.clear();
        matrix = input;
        return is;
    }

    friend ostream& operator<<(ostream& os, const Matrix& matrix) {
        os << matrix.rows << ' ' << matrix.cols << '\n';
        for (int i = 0; i < matrix.rows; ++i) {
            Node* p = matrix.rowHeaders[i]->rowLink;
            while (p != matrix.rowHeaders[i]) {
                os << p->row << ' ' << p->col << ' ' << p->value << '\n';
                p = p->rowLink;
            }
        }
        return os;
    }
};

int main() {
    try {
        // The assignment input format ends the list of triples at EOF.
        // This implementation uses zero-based row and column indices.
        cout << "Input format: rows cols, followed by row col value triples until EOF.\n";

        Matrix<int> input;
        if (cin.peek() == char_traits<char>::eof()) {
            cout << "No input supplied. Use: ./homework4 < input.txt\n";
            return 0;
        }

        if (!(cin >> input)) {
            cerr << "Invalid matrix input.\n";
            return 1;
        }

        cout << "Input matrix:\n" << input;
        cout << "Transpose:\n" << input.Transpose();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
```

## 效能分析

令矩陣 A、B 的非零元素數量分別為 \(a\)、\(b\)，矩陣維度分別為 \(m\times n\) 與 \(n\times p\)。令結果矩陣的非零元素數量為 \(r\)。

本程式的 `AddValue()` 會在指定列中尋找插入位置，並在指定行中尋找插入位置；因此單次插入最壞需要走訪該列及該行的節點，保守上界為 \(O(a)\)（以目前矩陣的非零元素數量作為上界）。

| 運算或函式 | 時間複雜度 | 空間複雜度 | 說明 |
|---|---:|---:|---|
| `Initialize(m,n)` | \(O(m+n)\) | \(O(m+n)\) | 建立共用 Header Node、m 個列標頭及 n 個行標頭。 |
| `AddValue()` | 最壞 \(O(a)\) | \(O(1)\) 額外空間 | 搜尋列串列及行串列的插入／刪除位置。 |
| `operator>>` | 最壞 \(O(a^2)\) | \(O(m+n+a)\) | 讀取 a 筆三元組，每筆呼叫 `AddValue()`。 |
| `operator<<` | \(O(m+a)\) | \(O(1)\) | 逐列輸出所有非零元素。 |
| Copy Constructor | 最壞 \(O(a^2)\) | \(O(m+n+a)\) | 逐一複製非零元素並建立兩組串列。 |
| `operator=` | 最壞 \(O(a^2)\) | \(O(m+n+a)\) | 先清除舊資料，再深層複製來源矩陣。 |
| Destructor | \(O(m+n+a)\) | \(O(1)\) 額外空間 | 沿列串列釋放每個資料節點一次，再釋放列、行標頭。 |
| `operator+` | 最壞 \(O(a+b+(a+b)^2)\) | \(O(m+n+a+b)\) | 雙迭代器逐列合併，結果節點透過 `AddValue()` 插入。 |
| `operator-` | 最壞 \(O(a+b+(a+b)^2)\) | \(O(m+n+a+b)\) | 與加法相同，第二矩陣單獨存在的元素取負。 |
| `operator*` | 依配對數及 `map` 操作而定 | \(O(p+r)\)（單列暫存與結果） | 對 A 的非零元素走訪 B 對應列，以 `map` 累加結果欄位，再建立結果矩陣。 |
| `Transpose()` | 最壞 \(O(a^2)\) | \(O(n+m+a)\) | 走訪原矩陣 Column List，交換座標後透過 `AddValue()` 建立新矩陣。 |

其中矩陣加減法的雙迭代器走訪成本本身為 \(O(a+b)\)，但本程式將每個結果元素加入雙串列時仍呼叫 `AddValue()`，因此整體最壞上界需計入結果插入成本。矩陣乘法先以 `map` 對每個結果列的欄位置進行累加；若乘積配對總數為 \(q\)，`map` 操作的成本約為 \(O(q\log p)\)，之後建立結果節點仍需計入 `AddValue()` 的搜尋成本。

### 與課本表示法比較

雙循環鏈結串列讓每個非零元素同時具有列方向與行方向的連結，因此可以依照列或行走訪資料，不必為了另一個方向另外儲存一份元素資料。

相較於只使用單一列串列的表示法，雙串列表示法較方便進行需要同時依列與行查找的操作；但每個節點需要額外儲存兩個連結指標，插入與刪除時也必須同步維護兩組串列。

## 測試與驗證

### 測試案例

| 測試案例 | 測試內容 | 實際結果 |
|---|---|---|
| 測試一 | 輸入 3×3 稀疏矩陣 | 通過，維度及三元組正確讀取。 |
| 測試二 | 輸出矩陣 | 通過，依 row、col 遞增輸出。 |
| 測試三 | Copy Constructor | 通過，複製後內容一致。 |
| 測試四 | Assignment Operator 與自我指定 | 通過，指定及自我指定後內容正確。 |
| 測試五 | 矩陣加法 | 通過，結果為下方列出的矩陣。 |
| 測試六 | 矩陣減法 | 通過，結果為下方列出的矩陣。 |
| 測試七 | 矩陣乘法 | 通過，結果為下方列出的矩陣。 |
| 測試八 | 矩陣轉置 | 通過，列、行座標正確交換。 |
| 測試九 | 不完整或錯誤輸入 | 程式會回報輸入錯誤；EOF 只在完整三元組之後才視為正常結束。 |

### 測試一：輸入、輸出及轉置

輸入：

```text
3 3
0 0 1
0 2 2
1 1 3
2 0 4
```

輸出：

```text
Input matrix:
3 3
0 0 1
0 2 2
1 1 3
2 0 4
Transpose:
3 3
0 0 1
0 2 4
1 1 3
2 0 2
```

### 測試二：加法、減法、乘法及複製

測試矩陣 A：

```text
2 2
0 0 1
0 1 2
1 0 3
```

測試矩陣 B：

```text
2 2
0 0 4
0 1 5
1 1 6
```

A + B：

```text
2 2
0 0 5
0 1 7
1 0 3
1 1 6
```

A - B：

```text
2 2
0 0 -3
0 1 -3
1 0 3
1 1 -6
```

A * B：

```text
2 2
0 0 4
0 1 17
1 0 12
1 1 15
```

A 的轉置：

```text
2 2
0 0 1
0 1 3
1 0 2
```

Copy Constructor、Assignment Operator 與自我指定測試後，複製及指定結果均與 A 相同。

### 編譯與執行指令

```shell
g++ -std=c++11 -Wall -Wextra -pedantic -O2 HW4.cpp -o homework4
./homework4 < input.txt
```

本程式依題目格式讀取一個矩陣：第一行為列數與行數，後續每行為 `row col value`，最後一筆三元組以 EOF 結束。索引採用 0-based，且三元組必須依 row 遞增、同一 row 內依 col 嚴格遞增。

## 申論及開發報告

### 使用雙循環鏈結串列表示稀疏矩陣的原因

1. **減少不必要的空間使用**

   稀疏矩陣中大部分元素為 0。只儲存非零元素，可以避免配置大量不需要的矩陣位置。

2. **同時支援列與行方向的走訪**

   每個節點具有 `rowLink` 及 `colLink`，分別連接同一列及同一行的節點。因此可以依照不同方向存取相同的非零元素。

3. **兩組串列共用資料節點**

   Row List 與 Column List 並不是各自複製一份元素，而是透過不同連結指標連接同一個節點，可避免重複儲存元素的座標與數值。

4. **Header Node 讓循環串列容易判斷結尾**

   使用共用 Header Node 作為循環串列的結尾標記，可以讓空串列及一般串列採用一致的走訪終止條件。

### 實作時需要注意的地方

1. **同步維護兩組連結**

   新增或刪除一個非零元素時，必須同時更新 Row List 與 Column List，否則兩組串列可能出現不一致。

2. **避免重複釋放節點**

   一個資料節點同時屬於列串列及行串列，但記憶體只能釋放一次。解構時應固定沿其中一組串列釋放。

3. **複製時必須使用深層複製**

   來源矩陣與複製後的矩陣必須各自擁有獨立節點，避免其中一個物件解構後，另一個物件仍指向已釋放的記憶體。

4. **運算後需要移除零值元素**

   加法、減法及乘法可能使某個位置的結果變成 0。為維持稀疏矩陣的表示方式，結果為 0 的節點應移除。

5. **確認矩陣維度條件**

   加法與減法要求兩個矩陣維度相同；乘法則要求第一個矩陣的行數等於第二個矩陣的列數。

### 開發心得

透過本次作業，可以練習使用鏈結串列表示稀疏矩陣，並理解同一筆資料如何透過不同連結指標，同時組成列方向與行方向的循環串列。實作時除了矩陣運算本身，也需要注意節點的配置、刪除、深層複製及記憶體釋放順序。雙循環鏈結串列能提升不同方向走訪資料的便利性，但也增加了維護指標關係的複雜度。

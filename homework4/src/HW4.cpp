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

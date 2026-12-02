# 41443147

作業三

## 解題說明

本作業依序實作 `ChainNode<T>`、`Chain<T>`、`ChainIterator<T>`，並使用帶有標頭節點的環狀鏈結串列 `CircularListWithHeader<T>` 儲存多項式。另以 `Available Space List` 管理節點的回收與重複利用。

多項式以 `Term<T>` 儲存每一項的係數 `coef` 與指數 `exp`，並依指數由大到小排列。程式實作的功能包含：

1. 多項式輸入與輸出：`operator>>`、`operator<<`。
2. 複製與指定：Copy Constructor、`operator=`。
3. 生命週期管理：Destructor。
4. 多項式運算：`operator+`、`operator-`、`operator*`。
5. 代入求值：`Evaluate(float x)`。

### 解題策略

#### 1. 可用空間串列（Available Space List）記憶體管理

- 在 `CircularListWithHeader<T>` 中使用靜態指標 `av` 管理可重複使用的節點。
- `GetNode()` 會先檢查 `av`。若可用串列中有節點，就取出第一個節點；只有在 `av == NULL` 時才使用 `new` 配置記憶體。
- `RetNode()` 將單一節點接回 `av` 串列。
- `Clear()` 透過修改 `last->link`、`av` 與 `head->link`，將整段資料節點一次接回可用串列，時間複雜度為 \(O(1)\)。
- 所有多項式物件解構、節點都歸還後，才呼叫 `FreeAvailableList()` 逐一釋放可用串列中的記憶體。

#### 2. 多項式資料表示

每個多項式項目使用 `Term<T>` 表示，包含：
- `coef`：該項的係數。
- `exp`：該項的指數。

例如：

\[
P(x)=4x^5-2x^2+7
\]

其鏈結串列依序儲存 `(4, 5)`、`(-2, 2)`、`(7, 0)`。環狀串列的 `head` 作為表頭節點，`Begin()` 指向第一個資料節點，`End()` 則以 `head` 作為走訪終點。

#### 3. 運算子多載與輸入處理

##### A. 輸入運算子 `operator>>`

- 依照題目格式讀取項數 `n`，再讀取 `n` 組係數與指數。
- 讀入前先清除原有資料，避免重複輸入時舊資料殘留。
- 係數為 0 的項目不加入串列，避免保留無效項。
- 輸入項目應依指數由大到小排列，才能使用雙指標合併法正確完成加減法。

##### B. 輸出運算子 `operator<<`

依照指數及係數決定輸出格式：
- \(e=0\)：輸出常數項，例如 `7`。
- \(e=1\)：輸出一次項，例如 `3X`。
- \(e>1\)：輸出高次項，例如 `4X^5`。
- 依係數正負顯示 ` + ` 或 ` - `，並省略係數絕對值為 1 的非零次方項係數。
- 若多項式沒有任何非零項，輸出 `0`。

#### 4. 多項式運算最佳化

##### A. 加法與減法：雙迭代器合併

原本的寫法以 `while (1)` 持續比較兩個目前項目，並依賴表頭節點的指數 `-1` 判斷結束。優化後明確使用兩個迭代器是否到達 `End()` 作為迴圈條件，並在迴圈結束後分別接上剩餘項目。

因為兩個輸入多項式都依指數遞減排列，所以每個節點最多走訪一次，加法與減法的時間複雜度為 \(O(m+n)\)。

##### B. 乘法：使用 `AddTerm()` 合併同類項

兩個多項式相乘時，逐一計算所有項目配對：
- 新係數為兩項係數相乘。
- 新指數為兩項指數相加。
- 呼叫 `AddTerm()` 將結果依指數順序插入；若已有相同指數，就合併係數。
- 合併後係數為 0 時，移除該項並將節點歸還 Available List。

此方式不必每乘完一個部分多項式，就再呼叫一次完整的多項式加法，程式流程較直接。不過 `AddTerm()` 仍需在結果串列中尋找插入位置，因此乘法的實際成本會受到結果項數影響。

##### C. 複製與指定運算子

- Copy Constructor 逐項複製來源多項式，建立自己的節點，避免兩個物件共用同一串列。
- `operator=` 先檢查是否為自我指定，再清除原有節點並複製來源資料。
- 指定運算子回傳 `Polynomial<T>&`，可支援連續指定，也避免不必要的 `const` 限制。

##### D. 物件生命週期與 Available List 釋放順序

在 `main()` 中將多項式物件放在內層作用範圍。離開該範圍時，所有多項式解構子會先執行並將節點歸還 `av`；離開作用範圍後再呼叫 `FreeAvailableList()`，確保最後歸還的節點也能被釋放。

#### 5. 其他程式品質改善

- `Chain<T>` 與 `CircularListWithHeader<T>` 禁止淺層複製，避免節點指標被多個物件共同持有而造成重複釋放。
- `Chain<T>` 增加 `Clear()`，集中管理一般鏈結串列的節點釋放。
- `ChainIterator<T>` 的比較運算子改為接收常數參考，避免不必要的迭代器複製。
- 迭代器前置遞增在目前指標非 `NULL` 時才移動，降低空指標遞增的風險。
- 輸入時檢查項數與指數條件，並在讀取失敗時保留串流錯誤狀態。

## 程式實作

以下為本次整理與優化後的完整程式碼：

```cpp
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class CircularListWithHeader;
template <class T> class Polynomial;

template <class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
    friend class CircularListWithHeader<T>;
    template <class U> friend class Polynomial;
public:
    ChainNode() : data(), link(NULL) {}
    ChainNode(const T& element, ChainNode<T>* next = NULL)
        : data(element), link(next) {}
private:
    T data;
    ChainNode<T>* link;
};

template <class T>
class ChainIterator {
public:
    ChainIterator(ChainNode<T>* startNode = NULL) : current(startNode) {}

    T& operator*() const { return current->data; }
    T* operator->() const { return &current->data; }

    ChainIterator& operator++() {
        if (current != NULL) current = current->link;
        return *this;
    }

    ChainIterator operator++(int) {
        ChainIterator old(*this);
        ++(*this);
        return old;
    }

    bool operator==(const ChainIterator& right) const {
        return current == right.current;
    }
    bool operator!=(const ChainIterator& right) const {
        return current != right.current;
    }
    operator bool() const { return current != NULL; }

private:
    ChainNode<T>* current;
};

template <class T>
class Chain {
public:
    typedef ChainIterator<T> iterator;

    Chain() : first(NULL), last(NULL) {}
    Chain(const Chain&) = delete;
    Chain& operator=(const Chain&) = delete;

    ~Chain() { Clear(); }

    void Clear() {
        while (first != NULL) {
            ChainNode<T>* node = first;
            first = first->link;
            delete node;
        }
        last = NULL;
    }

    void InsertBack(const T& element) {
        ChainNode<T>* node = new ChainNode<T>(element);
        if (first == NULL) first = last = node;
        else {
            last->link = node;
            last = node;
        }
    }

    iterator Begin() const { return iterator(first); }
    iterator End() const { return iterator(NULL); }

private:
    ChainNode<T>* first;
    ChainNode<T>* last;
};

template <class T>
class CircularListWithHeader {
    template <class U> friend class Polynomial;
public:
    typedef ChainIterator<T> iterator;

    CircularListWithHeader() : head(GetNode()), last(head) {
        head->link = head;
    }

    CircularListWithHeader(const CircularListWithHeader&) = delete;
    CircularListWithHeader& operator=(const CircularListWithHeader&) = delete;

    ~CircularListWithHeader() {
        Clear();
        RetNode(head);
        last = NULL;
    }

    void SetHeaderData(const T& element) { head->data = element; }

    static ChainNode<T>* GetNode() {
        if (av == NULL) return new ChainNode<T>();
        ChainNode<T>* node = av;
        av = av->link;
        node->link = NULL;
        return node;
    }

    static void RetNode(ChainNode<T>*& node) {
        if (node != NULL) {
            node->link = av;
            av = node;
            node = NULL;
        }
    }

    void Clear() {
        if (head->link == head) return;
        last->link = av;
        av = head->link;
        head->link = head;
        last = head;
    }

    void InsertBack(const T& element) {
        ChainNode<T>* node = GetNode();
        node->data = element;
        node->link = head;
        last->link = node;
        last = node;
    }

    int Size() const {
        int count = 0;
        for (ChainNode<T>* p = head->link; p != head; p = p->link) ++count;
        return count;
    }

    iterator Begin() const { return iterator(head->link); }
    iterator End() const { return iterator(head); }

    static void FreeAvailableList() {
        while (av != NULL) {
            ChainNode<T>* node = av;
            av = av->link;
            delete node;
        }
    }

private:
    ChainNode<T>* head;
    ChainNode<T>* last;
    static ChainNode<T>* av;
};

template <class T>
ChainNode<T>* CircularListWithHeader<T>::av = NULL;

template <class T>
struct Term {
    T coef;
    int exp;

    Term() : coef(), exp(0) {}
    Term(const T& c, int e) : coef(c), exp(e) {}
    Term& Set(const T& c, int e) {
        coef = c;
        exp = e;
        return *this;
    }
};

template <class T>
class Polynomial {
public:
    Polynomial() {
        poly.head->data.Set(T(), -1);
    }

    Polynomial(const Polynomial<T>& other) : poly() {
        poly.head->data.Set(T(), -1);
        for (ChainIterator<Term<T> > it = other.poly.Begin();
             it != other.poly.End(); ++it) {
            poly.InsertBack(*it);
        }
    }

    Polynomial<T>& operator=(const Polynomial<T>& other) {
        if (this != &other) {
            poly.Clear();
            poly.head->data.Set(T(), -1);
            for (ChainIterator<Term<T> > it = other.poly.Begin();
                 it != other.poly.End(); ++it) {
                poly.InsertBack(*it);
            }
        }
        return *this;
    }

    ~Polynomial() {}

    Polynomial<T> operator+(const Polynomial<T>& other) const {
        Polynomial<T> result;
        ChainIterator<Term<T> > a = poly.Begin();
        ChainIterator<Term<T> > b = other.poly.Begin();
        const ChainIterator<Term<T> > aEnd = poly.End();
        const ChainIterator<Term<T> > bEnd = other.poly.End();

        while (a != aEnd && b != bEnd) {
            if (a->exp == b->exp) {
                T sum = a->coef + b->coef;
                if (sum != 0) result.poly.InsertBack(Term<T>(sum, a->exp));
                ++a;
                ++b;
            } else if (a->exp > b->exp) {
                result.poly.InsertBack(*a++);
            } else {
                result.poly.InsertBack(*b++);
            }
        }
        while (a != aEnd) result.poly.InsertBack(*a++);
        while (b != bEnd) result.poly.InsertBack(*b++);
        return result;
    }

    Polynomial<T> operator-(const Polynomial<T>& other) const {
        Polynomial<T> result;
        ChainIterator<Term<T> > a = poly.Begin();
        ChainIterator<Term<T> > b = other.poly.Begin();
        const ChainIterator<Term<T> > aEnd = poly.End();
        const ChainIterator<Term<T> > bEnd = other.poly.End();

        while (a != aEnd && b != bEnd) {
            if (a->exp == b->exp) {
                T difference = a->coef - b->coef;
                if (difference != 0)
                    result.poly.InsertBack(Term<T>(difference, a->exp));
                ++a;
                ++b;
            } else if (a->exp > b->exp) {
                result.poly.InsertBack(*a++);
            } else {
                result.poly.InsertBack(Term<T>(-b->coef, b->exp));
                ++b;
            }
        }
        while (a != aEnd) result.poly.InsertBack(*a++);
        while (b != bEnd) {
            result.poly.InsertBack(Term<T>(-b->coef, b->exp));
            ++b;
        }
        return result;
    }

    Polynomial<T> operator*(const Polynomial<T>& other) const {
        Polynomial<T> result;
        const ChainIterator<Term<T> > aEnd = poly.End();
        const ChainIterator<Term<T> > bEnd = other.poly.End();

        for (ChainIterator<Term<T> > a = poly.Begin(); a != aEnd; ++a) {
            for (ChainIterator<Term<T> > b = other.poly.Begin(); b != bEnd; ++b) {
                T coefficient = a->coef * b->coef;
                if (coefficient != 0)
                    result.AddTerm(coefficient, a->exp + b->exp);
            }
        }
        return result;
    }

    float Evaluate(float x) const {
        float answer = 0.0f;
        for (ChainIterator<Term<T> > it = poly.Begin();
             it != poly.End(); ++it) {
            answer += static_cast<float>(it->coef) *
                      static_cast<float>(pow(x, it->exp));
        }
        return answer;
    }

    friend istream& operator>>(istream& is, Polynomial<T>& value) {
        int termCount;
        if (!(is >> termCount)) return is;
        if (termCount < 0) {
            is.setstate(ios::failbit);
            return is;
        }

        Polynomial<T> input;
        int previousExponent = 2147483647;
        for (int i = 0; i < termCount; ++i) {
            T coefficient;
            int exponent;
            if (!(is >> coefficient >> exponent)) return is;
            // The header uses exponent -1 as its sentinel; valid powers are nonnegative.
            // Terms must be supplied in strictly descending exponent order.
            if (exponent < 0 || exponent >= previousExponent) {
                is.setstate(ios::failbit);
                return is;
            }
            if (coefficient != 0)
                input.poly.InsertBack(Term<T>(coefficient, exponent));
            previousExponent = exponent;
        }
        value = input;
        return is;
    }

    friend ostream& operator<<(ostream& os, const Polynomial<T>& value) {
        if (value.poly.head->link == value.poly.head) return os << '0';

        bool first = true;
        for (ChainIterator<Term<T> > it = value.poly.Begin();
             it != value.poly.End(); ++it) {
            const T coefficient = it->coef;
            const int exponent = it->exp;
            if (first) {
                if (coefficient < 0) os << '-';
            } else {
                os << (coefficient < 0 ? " - " : " + ");
            }

            const T absoluteCoefficient =
                coefficient < 0 ? -coefficient : coefficient;
            if (exponent == 0) {
                os << absoluteCoefficient;
            } else {
                if (absoluteCoefficient != 1) os << absoluteCoefficient;
                os << 'X';
                if (exponent != 1) os << '^' << exponent;
            }
            first = false;
        }
        return os;
    }

private:
    // Insert one term while keeping descending exponents and combining like terms.
    void AddTerm(const T& coefficient, int exponent) {
        if (coefficient == 0) return;
        ChainNode<Term<T> >* previous = poly.head;
        ChainNode<Term<T> >* current = poly.head->link;

        while (current != poly.head && current->data.exp > exponent) {
            previous = current;
            current = current->link;
        }

        if (current != poly.head && current->data.exp == exponent) {
            current->data.coef += coefficient;
            if (current->data.coef == 0) {
                previous->link = current->link;
                if (poly.last == current) poly.last = previous;
                CircularListWithHeader<Term<T> >::RetNode(current);
            }
            return;
        }

        ChainNode<Term<T> >* node =
            CircularListWithHeader<Term<T> >::GetNode();
        node->data.Set(coefficient, exponent);
        node->link = current;
        previous->link = node;
        if (current == poly.head) poly.last = node;
    }

    CircularListWithHeader<Term<T> > poly;
};

int main() {
    {
        Polynomial<int> p1, p2;
        bool inputValid = true;

        cout << "Enter P1 (format: n c1 e1 c2 e2 ...): ";
        if (!(cin >> p1)) {
            cerr << "Invalid P1 input. Use nonnegative, strictly descending exponents.\n";
            inputValid = false;
        }

        if (inputValid) {
            cout << "Enter P2 (format: n c1 e1 c2 e2 ...): ";
            if (!(cin >> p2)) {
                cerr << "Invalid P2 input. Use nonnegative, strictly descending exponents.\n";
                inputValid = false;
            }
        }

        if (inputValid) {
            cout << "P1 = " << p1 << '\n';
            cout << "P2 = " << p2 << '\n';

            int choice = -1;
            do {
                cout << "\n1. P1 + P2\n2. P1 - P2\n3. P1 * P2\n"
                     << "4. Evaluate both polynomials\n0. Exit\nChoice: ";
                if (!(cin >> choice)) break;

                switch (choice) {
                case 1:
                    cout << "P1 + P2 = " << p1 + p2 << '\n';
                    break;
                case 2:
                    cout << "P1 - P2 = " << p1 - p2 << '\n';
                    break;
                case 3:
                    cout << "P1 * P2 = " << p1 * p2 << '\n';
                    break;
                case 4: {
                    float x;
                    cout << "x = ";
                    if (!(cin >> x)) break;
                    cout << "P1(" << x << ") = " << p1.Evaluate(x) << '\n';
                    cout << "P2(" << x << ") = " << p2.Evaluate(x) << '\n';
                    break;
                }
                case 0:
                    cout << "Program ended.\n";
                    break;
                default:
                    cout << "Invalid choice.\n";
                }
            } while (choice != 0);
        }
    }

    // All Polynomial objects have been destroyed; it is now safe to free the pool.
    CircularListWithHeader<Term<int> >::FreeAvailableList();
    return 0;
}

```

## 效能分析

令第一個多項式有 \(m\) 個非零項，第二個多項式有 \(n\) 個非零項，乘法結果最多有 \(mn\) 個尚未合併的乘積項。

| 運算或函式 | 時間複雜度（Time） | 空間複雜度（Space） | 說明 |
|---|---:|---:|---|
| `GetNode()` / `RetNode()` | \(O(1)\) | \(O(1)\) | 只操作 Available List 的首端指標。 |
| `Clear()` | \(O(1)\) | \(O(1)\) | 透過首尾指標將整段資料節點接回 `av`，不逐一走訪。 |
| `InsertBack()` | \(O(1)\) | \(O(1)\)（單次新增） | 維護 `last`，直接在尾端插入。 |
| Copy Constructor | \(O(n)\) | \(O(n)\) | 逐項複製來源多項式。 |
| `operator=` | \(O(n)\) | \(O(n)\) | 清除舊資料後逐項複製來源多項式。 |
| `operator+` | \(O(m+n)\) | \(O(m+n)\) | 兩個迭代器各走訪一次，依指數合併。 |
| `operator-` | \(O(m+n)\) | \(O(m+n)\) | 與加法相同，差別在於第二個多項式的係數取負。 |
| `operator*` | 最壞 \(O(mn \cdot r)\) | \(O(r)\) | \(r\) 為乘法過程中結果串列的項數上限；每次 `AddTerm()` 可能需走訪結果串列尋找位置。 |
| `AddTerm()` | \(O(r)\) | \(O(1)\)（額外空間） | 依指數尋找插入位置或合併同類項。 |
| `Evaluate()` | 依 `pow()` 成本而定 | \(O(1)\) | 逐項計算係數乘上次方並累加。 |
| `operator>>` | \(O(n)\) | \(O(n)\) | 讀取並建立最多 \(n\) 個非零項。 |
| `operator<<` | \(O(n)\) | \(O(1)\) | 逐項走訪並輸出多項式。 |

其中 \(r\) 代表乘法過程中結果串列的項數，最多不超過 \(mn\)。因此乘法的保守最壞時間上界可寫成 \(O(m^2n^2)\)；實際時間會依不同乘積指數的重複程度而改變。

## 測試與驗證

以下測試案例列出應檢查的輸入與數學預期結果。請以實際執行程式的輸出核對後，再將結果標示為通過。

### 測試案例

| 測試案例 | P1 | P2 | 測試項目 | 預期結果 |
|---|---|---|---|---|
| 測試一 | \(2X^2+X+1\) | \(X^2+3\) | 加法 | \(3X^2+X+4\) |
| 測試二 | \(2X^2+X+1\) | \(X^2+3\) | 減法 | \(X^2+X-2\) |
| 測試三 | \(X+1\) | \(X-1\) | 乘法 | \(X^2-1\) |
| 測試四 | \(2X^2+3X+1\) | — | `Evaluate(2)` | `15` |
| 測試五 | `0` | \(X+1\) | 零多項式加法 | \(X+1\) |
| 測試六 | \(X^2+2\) | \(-X^2-2\) | 同類項相消 | `0` |
| 測試七 | \(4X^5-2X^2+7\) | — | 輸入與輸出格式 | `4X^5 - 2X^2 + 7` |
| 測試八 | 任一非零多項式 | — | 複製建構與指定 | 複製後內容相同，且物件各自管理節點 |

### 測試輸入格式範例

```text
3 4 5 -2 2 7 0
```

代表：

\[
4X^5-2X^2+7
\]

輸入格式為「項數、係數、指數」依序排列。加減法與輸入資料的正確性，需以指數由大到小且同一多項式不重複指數為前提。

### 編譯與執行指令

```shell
g++ -std=c++11 -Wall -Wextra -pedantic -o homework3 HW3_optimized.cpp
./homework3
```

## 申論及開發報告

### 使用帶有標頭節點的環狀鏈結串列與可用空間串列的原因

本次作業使用帶有標頭節點的環狀鏈結串列及 Available Space List 實作多項式 ADT，原因如下：

1. **環狀鏈結串列讓走訪結尾明確**

   一般單向鏈結串列以 `NULL` 表示結尾；環狀鏈結串列則讓最後一個節點指回 `head`。因此可以用 `head` 作為 `End()`，讓串列的開始與結束判斷一致。搭配 `last` 指標，也能在 \(O(1)\) 時間內將新節點插入尾端。

2. **Available List 可重複利用節點**

   一般動態鏈結串列在刪除節點時會呼叫 `delete`，之後新增資料又需要 `new`。本作業使用靜態指標 `av` 保存暫時不使用的節點，透過 `GetNode()` 取出、`RetNode()` 歸還，降低重複配置與釋放記憶體的次數。

3. **整段回收可以降低清除成本**

   `Clear()` 不必逐一走訪資料節點，而是將尾節點接到原本的 `av`，再讓 `av` 指向原串列第一個資料節點。由於只修改固定數量的指標，因此清空整條多項式串列為 \(O(1)\)。

4. **運算子多載讓多項式操作直覺**

   透過 `>>`、`<<`、`+`、`-`、`*` 與 `=` 等運算子多載，可以使用 `cin >> p1`、`cout << p1`、`p1 + p2` 等形式操作多項式，讓主程式更容易閱讀。

### 本次程式優化的重點與原因

1. **加減法不再依賴無限迴圈與表頭指數判斷**

   使用 `a != aEnd && b != bEnd` 作為主要迴圈條件，結束後再處理剩餘項目。這種寫法更容易閱讀，也能清楚表達兩個串列走訪完成的條件。

2. **乘法直接將乘積項加入結果多項式**

   透過 `AddTerm()` 維持結果串列的指數順序並合併同類項，避免先建立每一個部分多項式，再反覆執行整個多項式加法。這讓程式結構更簡潔；但因為鏈結串列需要搜尋插入位置，乘法仍可能有較高的時間成本。

3. **避免鏈結串列發生淺層複製**

   `Chain` 與 `CircularListWithHeader` 禁止直接複製，避免兩個物件持有相同節點指標。`Polynomial` 則自行實作深層複製，確保每個多項式物件都有獨立的節點管理權。

4. **調整 Available List 的釋放時機**

   讓多項式物件先離開作用範圍、執行解構子並歸還節點，最後再釋放 `av`。這可以避免在多項式解構子尚未執行前，就先釋放可用空間串列的節點。

5. **改善程式可讀性與錯誤處理**

   將指標初始化、迭代器比較、清除節點及輸入檢查等部分整理得更明確，降低空指標操作、錯誤輸入及節點管理錯誤的風險。

### 開發心得

透過本次作業，我練習了樣板類別、指標、迭代器、環狀鏈結串列、動態記憶體管理及運算子多載。實作過程中，除了完成多項式的基本運算，也需要注意節點的所有權、深層複製與解構順序。透過雙迭代器合併加減法，以及使用 Available List 回收節點，能更深入理解資料結構設計如何影響程式的效能與正確性。

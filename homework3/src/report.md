# 41443126

Homework 3：Polynomial（多項式）

## 解題說明

本作業依序實作 `ChainNode<T>`、`Chain<T>`、`ChainIterator<T>` 與 `Polynomial<T>`，並使用帶有表頭節點的循環鏈結串列儲存多項式。作業亦包含 Available List（可用空間串列）作為加分項。

多項式以多個「係數、指數」項目表示，例如：

\[
P(x)=4x^5-2x^2+7
\]

可表示為三個項目：`(4, 5)`、`(-2, 2)`、`(7, 0)`。程式以指數由大到小的順序儲存各項，並提供輸入、輸出、複製、指定、加法、減法、乘法及代入求值等功能。

### 解題策略

1. **鏈結串列節點 `ChainNode<T>`**
   - 使用 `data` 儲存資料，使用 `link` 指向下一個節點。
   - 透過樣板類別讓節點可以儲存不同型別的資料。

2. **一般鏈結串列 `Chain<T>`**
   - 使用 `first` 與 `last` 分別記錄首節點及尾節點。
   - 提供 `InsertBack()`、`Begin()`、`End()` 與 `Clear()` 等操作。
   - `InsertBack()` 將新節點接在尾端，避免每次插入都從頭尋找尾端。

3. **迭代器 `ChainIterator<T>`**
   - 以目前節點指標 `current` 作為走訪位置。
   - 提供 `*`、`->`、`++`、`==`、`!=`，讓程式能以類似一般迭代器的方式走訪串列。

4. **多項式 `Polynomial<T>`**
   - 使用 `CircularListWithHeader<Term<T>>` 儲存多項式。
   - 每個 `Term<T>` 保存係數 `coef` 與指數 `exp`。
   - 使用表頭節點的指數 `-1` 作為串列結尾的辨識條件；實際走訪則以循環串列的表頭節點作為 `End()`。
   - 加法與減法利用兩個迭代器同步走訪兩個依指數遞減排列的多項式，遇到相同指數時合併係數。
   - 乘法將兩個多項式的每一項相乘，再依指數合併同類項。
   - `Evaluate(x)` 將各項的係數乘上 \(x^{exp}\) 後累加。

5. **Available List**
   - 將已清空的資料節點暫存至靜態可用串列 `av`。
   - 需要新節點時，先從 `av` 取出；若可用串列為空，才配置新的節點。
   - 所有多項式物件離開作用範圍、節點歸還 Available List 後，再呼叫 `FreeAvailableList()` 釋放可用節點。

## 程式實作

### 資料結構

```cpp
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
```

`ChainNode<T>` 是串列的基本單位。`data` 儲存節點內容，`link` 儲存下一個節點的位址。

### 迭代器

```cpp
template <class T>
class ChainIterator {
public:
    ChainIterator(ChainNode<T>* startNode = NULL)
        : current(startNode) {}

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

private:
    ChainNode<T>* current;
};
```

迭代器封裝節點指標，讓多項式運算不需要直接處理每個節點的連結細節。

### 多項式項目與表示方式

```cpp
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
```

多項式使用 `Term<T>` 儲存單一項。以 `Polynomial<int>` 為例，係數型別為 `int`，指數使用 `int`。

### 多項式加法

```cpp
Polynomial<T> operator+(const Polynomial<T>& other) const {
    Polynomial<T> result;
    ChainIterator<Term<T> > a = poly.Begin();
    ChainIterator<Term<T> > b = other.poly.Begin();
    const ChainIterator<Term<T> > aEnd = poly.End();
    const ChainIterator<Term<T> > bEnd = other.poly.End();

    while (a != aEnd && b != bEnd) {
        if (a->exp == b->exp) {
            T sum = a->coef + b->coef;
            if (sum != 0)
                result.poly.InsertBack(Term<T>(sum, a->exp));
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
```

因為兩個多項式都依指數由大到小排列，因此可以像合併排序一樣比較目前兩項的指數。指數相同時相加，否則先將指數較大的項放入結果串列。若相加後係數為 0，則不加入該項。

### 多項式乘法與求值

乘法的基本方式是將第一個多項式的每一項，分別乘上第二個多項式的每一項。兩項相乘時，係數相乘、指數相加；若結果有相同指數，則合併係數。

求值則依照多項式定義計算：

\[
P(x)=\sum_{i=1}^{n} a_i x^{e_i}
\]

其中 \(a_i\) 為係數，\(e_i\) 為指數。程式使用 `pow(x, exp)` 計算次方，再將每一項加總。

## 效能分析

令第一個多項式有 \(m\) 項，第二個多項式有 \(n\) 項。

1. **鏈結串列尾端插入：** `Chain<T>::InsertBack()` 維護 `last` 指標，因此單次插入為 \(O(1)\)。
2. **迭代器走訪：** 每次 `++` 移動至下一個節點，單次操作為 \(O(1)\)；完整走訪 \(k\) 個節點為 \(O(k)\)。
3. **多項式加法：** 兩個迭代器各自只向前移動，因此時間複雜度為 \(O(m+n)\)。
4. **多項式減法：** 與加法相同，時間複雜度為 \(O(m+n)\)。
5. **多項式乘法：** 需要計算兩個多項式的所有項目配對，基本乘法次數為 \(O(mn)\)。若每次產生乘積後還需要在結果串列中搜尋相同指數或尋找插入位置，總時間會再受到結果項數影響。
6. **多項式求值：** 每一項計算一次次方並累加；若以 `pow()` 計算，時間成本亦包含次方函式的計算成本。
7. **Available List：** 取出或歸還單一節點為 \(O(1)\)，可減少重複配置與釋放節點的次數；但串列中節點數量仍會影響整體記憶體使用量。

## 測試與驗證

以下列出建議的測試案例。請在實際編譯及執行後，將「實際輸出」欄位補上終端機結果；尚未實際執行的結果不應直接當成測試通過。

### 測試案例

| 測試案例 | 輸入／操作 | 預期結果 | 實際輸出 |
|----------|-------------|----------|----------|
| 測試一：一般輸入 | `P1 = 3 4 5 -2 2 7 0` | \(4x^5-2x^2+7\) | 待實測 |
| 測試二：加法 | \(P1=2x^2+3x+1\)，\(P2=x^2-3x+4\) | \(P1+P2=3x^2+5\) | 待實測 |
| 測試三：減法 | \(P1=2x^2+3x+1\)，\(P2=x^2-3x+4\) | \(P1-P2=x^2+6x-3\) | 待實測 |
| 測試四：乘法 | \(P1=x+1\)，\(P2=x-1\) | \(P1\times P2=x^2-1\) | 待實測 |
| 測試五：求值 | \(P(x)=2x^2+3x+1\)，\(x=2\) | \(P(2)=15\) | 待實測 |
| 測試六：零多項式 | 輸入項數為 `0` | 輸出 `0` | 待實測 |
| 測試七：同類項相消 | \(P1=x^2+2\)，\(P2=-x^2-2\) | \(P1+P2=0\) | 待實測 |
| 測試八：複製與指定 | 將一個多項式複製或指定給另一個物件 | 兩個物件內容相同，修改其中一個不應影響另一個 | 待實測 |

### 編譯與執行指令

```shell
g++ -std=c++11 -Wall -Wextra -pedantic -o homework3 HW3_optimized.cpp
./homework3
```

程式執行時，依照畫面提示輸入多項式項數，以及每一項的係數與指數。輸入格式範例：

```text
3 4 5 -2 2 7 0
```

代表：

\[
4x^5-2x^2+7
\]

### 結論

本作業透過樣板類別實作鏈結串列節點、鏈結串列及迭代器，再以循環鏈結串列表示多項式。加法與減法透過同步走訪兩個已排序的串列完成，能在線性時間內合併多項式項目。乘法則依照多項式乘法規則產生乘積項並合併同指數項目。

此外，Available List 將暫時不使用的節點保留並重複利用，減少節點反覆配置與釋放的需求。完成實際測試後，應確認一般運算、零多項式、同類項相消、複製及指定等情況皆符合預期。

## 申論及開發報告

### 使用循環鏈結串列表示多項式的原因

本作業使用循環鏈結串列搭配表頭節點來儲存多項式，主要原因如下：

1. **方便走訪與判斷結尾**

   循環串列的最後一個資料節點會指回表頭節點，因此可以使用表頭節點作為 `End()`，不需要以 `NULL` 作為循環串列的結尾判斷。

2. **適合儲存項數不固定的多項式**

   多項式的項數會隨輸入而改變。鏈結串列可以依照實際項數配置節點，不需要預先宣告固定大小的陣列。

3. **方便合併多項式**

   當多項式依照指數遞減排列時，加法與減法可以同步走訪兩個串列，依照指數大小決定下一個要加入結果的項目。

### 使用 Available List 的原因

一般鏈結串列在刪除節點時會釋放記憶體，而之後新增節點時又需要重新配置。Available List 將已經不需要的節點保留下來，下一次需要節點時可以直接取用。

本程式透過 `GetNode()` 取得節點、`RetNode()` 歸還節點，並使用 `Clear()` 將資料節點批次接回可用串列。這種方式能減少頻繁呼叫 `new` 與 `delete` 的次數。

### 開發過程中的設計與注意事項

1. **複製時必須建立獨立節點**

   多項式的複製建構子與指定運算子應逐項複製資料，而不是直接複製鏈結串列的指標，否則兩個物件可能共同管理相同節點，造成重複釋放或資料互相影響。

2. **清除節點與釋放可用串列的順序**

   使用 Available List 時，多項式解構子會將節點歸還至 `av`。因此必須先讓所有使用該串列的多項式物件解構，再呼叫 `FreeAvailableList()`，避免物件解構後才歸還的節點沒有被釋放。

3. **加減法需要維持指數順序**

   加法與減法的線性合併方式，前提是輸入多項式的項目已依指數由大到小排列。輸入資料應符合這個順序，並避免同一多項式中出現重複指數，或在讀入時先進行整理。

4. **零係數項目不應保留**

   兩個同指數項目相加或相減後，如果係數等於 0，就不需要將該項放入結果串列，讓多項式表示保持精簡。

透過本次作業，可以練習樣板類別、指標、迭代器、循環鏈結串列、動態記憶體管理，以及運算子多載等 C++ 概念，並理解如何將資料結構應用在多項式運算上。

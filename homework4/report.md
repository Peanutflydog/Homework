# 41143142
### Problem1  
## 解題說明  
本作業要求使用課本章節的鏈結串列表示法，實作一個完整的稀疏矩陣（Sparse Matrix）運算系統，並包含 Exercise 6 所列出的所有函式    

**(1)節點結構 (MatrixNode)：**  

每個非零元素由一個節點表示，包含資料成員：row（列索引）、col（行索引）、value（數值），以及兩個指標 right（水平向右指標，或題目所述之 rowLink）與 down（垂直向下指標，或題目所述之 colLink）。
  
**(2)雙環狀鏈結串列（Two Circular Lists）：**  

列串列（Row List）：透過 right 指標將節點依「列優先、同列內依行遞增」的順序串接成環狀串列。
行串列（Column List）：透過 down 指標將節點依「行優先、同行內依列遞增」的順序串接成環狀串列。
共用首節點（Header Node）：列串列與行串列共用同一個首節點 head（存放矩陣維度資訊 row = rows, col = cols, value = terms）。若矩陣全為零，則 head->right = head 且 head->down = head。
**(3)可用空間串列（Available-Space List, av）：**
透過靜態指標 av 維護回收的節點鏈結，解構子或清除節點時將節點歸還至 av，配置新節點時優先從 av 取得，以提升記憶體重複使用效率。

**必須包含以下函式**
(a) operator>>  
(b) operator<<  
(c) Matrix(const Matrix& a)  
(d) operator=  
(e) ~Matrix()  
(f) operator+  
(g) operator-  
(h) operator*  
(i) Transpose()  

## 程式實作  

## 效能分析

令 $r_A, c_A, t_A$ 分別代表矩陣 $A$ 的列數、行數與非零元素個數；$r_B, c_B, t_B$ 分別代表矩陣 $B$ 的列數、行數與非零元素個數。

**各函式時間複雜度**

| 函式 | 時間複雜度 | 說明 |
| :--- | :--- | :--- |
| **(a) `operator>>`** | $O(t_A^2)$ | 讀取 $t_A$ 筆資料，每次插入行串列時需走訪找尋插入點（若維護各行尾端指標陣列可降至 $O(c_A + t_A)$）。 |
| **(b) `operator<<`** | $O(t_A)$ | 沿著 `right` 指標走訪所有非零節點一次即可輸出。 |
| **(c) Copy Constructor** | $O(t_A^2)$ | 走訪來源矩陣 $t_A$ 個節點並重建雙環狀連結（搭配行尾指標陣列可為 $O(c_A + t_A)$）。 |
| **(d) `operator=`** | $O(t_{this} + t_A^2)$ | 先回收原矩陣 $t_{this}$ 個節點，再複製矩陣 $A$。 |
| **(e) `~Matrix()`** | $O(t_A)$ | 沿著 `right` 指標逐一將 $t_A + 1$ 個節點接回 `av` 串列。 |
| **(f) `operator+`** | $O((t_A + t_B)^2)$ | 雙指標線性合併兩串列需 $O(t_A + t_B)$，加上結果矩陣建立行串列的時間。 |
| **(g) `operator-`** | $O((t_A + t_B)^2)$ | 同加法，依序比對列與行索引並相減。 |
| **(h) `operator*`** | $O(r_A \cdot t_B + c_B \cdot t_A + t_{res}^2)$ | 對 $A$ 的每一非零列與 $B$ 的每一非零行進行雙指標內積運算。 |
| **(i) `Transpose()`** | $O(t_A^2)$ | 沿著 `down` 指標走訪即為轉置後的列序，再重建行串列。 |

1. **空間複雜度**：
   * 課本原表示法需額外配置 $\max(rows, cols)$ 個 `HeadNode`（利用 `union` 區分 `head` 與 `entry` 節點），空間為 $O(\max(rows, cols) + t)$。
   * 本題表示法**僅使用 1 個共用 `head` 節點**，不需額外的表頭陣列，空間複雜度精簡為 $O(t)$，結構更簡單且省記憶體。

2. **運算時間比較**：
   * 在不建立輔助表頭陣列的情況下，本題表示法在插入節點維護行串列順序時需要搜尋 `down` 串列，因此插入成本較高。
   * 但因為所有非零節點直接串成單一環狀串列，**走訪所有非零元素（如 `operator<<`、解構子、`operator+`、`operator-`）時不需跳過空列（Empty Rows）**，在極度稀疏（列數極大但非零項極少）的矩陣中反而比課本原表示法更快。


## 測試與驗證  
<img width="620" height="552" alt="image" src="https://github.com/user-attachments/assets/2c99f0fb-4b8e-458d-8e06-3d784d334c26" />  
<img width="525" height="546" alt="image" src="https://github.com/user-attachments/assets/5fc4bfb3-e7c6-433f-8d7b-b3390b2ae1b8" />  
<img width="991" height="203" alt="image" src="https://github.com/user-attachments/assets/98949ba2-93e1-4a71-b64a-50b2d380f37c" />

## 申論及開發報告  
1. 雙環狀結構與單一首節點的優勢：  
本程式採用單一共用 head 節點串聯列環狀串列與行環狀串列，相較於課本原本使用 union 與表頭陣列的設計，程式邏輯更直覺且大幅降低指標操作的複雜度
2.可用空間串列（av）記憶體管理：  
透過靜態指標 av 實作節點回收機制（GetNode 與 RetNode），在進行矩陣加法、減法、乘法與賦值運算產生暫時性物件並呼叫解構子時，能直接重複利用已配置的記憶體空間，減少頻繁呼叫 new 與 delete 所帶來的系統負擔
3.矩陣乘法演算法設計：  
在實作 operator* 時，直接利用本資料結構同時具備「列串列（right）」與「行串列（down）」的特性，外層迴圈逐列取得 \(A\) 的非零區間，內層迴圈逐行取得 \(B\) 的非零區間，並透過雙指標比對 \(A\) 的行索引與 \(B\) 的列索引計算內積，不需額外建立二維陣列即可完成稀疏矩陣乘法。  

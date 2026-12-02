# 41143142
### Problem1  
## 解題說明  

實作一個 C++ 類別 Polynomial，使用帶有標頭節點的環狀鏈結串列來表示與操作單變數整數係數多項式  
每個節點有三個資料：coef、exp與 link  
依序建構以下結構與功能：
1.基礎鏈結串列架構：實作 ChainNode<T>、Chain<T> 與 ChainIterator<T>  
2.可用空間串列（Available-Space List）：透過靜態指標 av 管理回收的節點，達成 $O(1)$ 時間複雜度的環狀串列刪除與節點重複利用，提升記憶體管理效率  
3.多項式運算功能：
• 輸入與輸出運算子多載（>> 與 <<），依題目格式 \(n, c_1, e_1, c_2, e_2, \dots, c_n, e_n\) 進行讀寫（指數由大到小排列）  
• 複製建構子（Copy Constructor）、指派運算子（Assignment Operator =）與解構子（Destructor ~Polynomial）  
• 多項式四則運算與求值：加法（+）、減法（-）、乘法（*）以及代入求值（Evaluate(float x)）  
## 程式實作  

## 效能分析  
**(1)遞迴函式**

## 測試與驗證  
**(1)遞迴函式**  

**(2)非遞迴演算法**  

## 申論及開發報告  


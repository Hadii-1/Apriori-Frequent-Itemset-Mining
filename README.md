# Cash & Carry: Frequent Itemset Mining (Apriori Algorithm)
## FAST University - Data Structures Assignment 1

An optimized C++ implementation of the **Apriori Algorithm** designed to identify frequent purchasing patterns in retail transaction data. This project focuses on manual memory management and the use of **dynamic 2D arrays** to process large datasets without relying on the C++ Standard Template Library (STL).

---

## 🚩 Project Overview
The goal of this system is to analyze customer transaction logs (e.g., "Milk, Bread, Eggs") and extract "Frequent Itemsets"—groups of items that appear together often enough to meet a specific **Minimum Support Threshold**. 

These insights help retail managers with:
* **Promotional Bundling:** Offering discounts on items frequently bought together.
* **Shelf Optimization:** Placing correlated items in close proximity.
* **Inventory Management:** Predicting demand for complementary goods.

---

## 🛠 Features & Data Structures
This project implements the full Apriori pipeline using low-level C++ techniques:

* **Dynamic 2D Arrays:** Transactions and itemsets are stored in manually resized heap-allocated memory.
* **Candidate Generation ($C_k$):** Joining previous frequent itemsets ($L_{k-1}$) to form new combinations.
* **Pruning Logic:** Implementing the Apriori property (any subset of a frequent itemset must also be frequent).
* **Support Counting:** Efficiently scanning the transaction database to filter itemsets.
* **Custom Sorting:** A multi-level sorting algorithm based on:
    1. Itemset Size (Ascending)
    2. Support Count (Descending)
    3. Lexicographical Order (Alphabetical)

---

## 📂 File Structure
* `transactions.txt`: The input file containing comma-separated customer purchases.
* `output.txt`: The final report of frequent itemsets with their respective frequencies.
* `main.cpp`: The driver code managing the algorithm's iterative steps.
* `Apriori.h/cpp`: The core logic for joining, pruning, and support counting.
* `DynamicArray.h`: A custom implementation for managing array resizing and memory.

---

## 🚀 Execution Instructions

### Prerequisites
* G++ Compiler (MinGW or Clang)

### Compilation
```bash
g++ -o apriori main.cpp Apriori.cpp -I./include

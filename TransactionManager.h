#pragma once
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class TransactionManager {
    string** Transactions;
    int* transactionSizes;
    int transactionCount;
    int capacity;

    void resize() {
        int newCap = capacity * 2;
        string** NewTransactions = new string * [newCap];
        int* newSizes = new int[newCap];

        for (int i = 0; i < transactionCount; i++) {
            NewTransactions[i] = Transactions[i];
            newSizes[i] = transactionSizes[i];
        }

        delete[] Transactions;
        delete[] transactionSizes;

        Transactions = NewTransactions;
        transactionSizes = newSizes;
        capacity = newCap;
    }

public:
    TransactionManager() {
        capacity = 5;
        Transactions = new string * [capacity];
        transactionSizes = new int[capacity];
        transactionCount = 0;
    }

    
    string trimingSpaces(string str) {
        int start = 0;
        while (start < (int)str.length() && (str[start] == ' ' || str[start] == '\r'))
            start++;

        int end = (int)str.length() - 1;
        while (end >= 0 && (str[end] == ' ' || str[end] == '\r'))
            end--;

        if (end < start) return "";
        return str.substr(start, end - start + 1);
    }

    void loadFromFile(const string& filename) {
        ifstream file(filename);

        if (!file.is_open()) {
            cout << "Error opening file." << endl;
            return;
        }

        string line;

        while (getline(file, line)) {
            int itemCount = 0;
            int itemCapacity = 5;
            string* items = new string[itemCapacity];
            string CurrentLine = "";

            for (int i = 0; i < (int)line.length(); i++) {
                if (line[i] == ',') {
                    if (itemCount == itemCapacity) {
                        int newCapacity = itemCapacity * 3;
                        string* newItems = new string[newCapacity];
                        for (int j = 0; j < itemCount; j++)
                            newItems[j] = items[j];
                        delete[] items;
                        items = newItems;
                        itemCapacity = newCapacity;
                    }
                    items[itemCount] = trimingSpaces(CurrentLine);
                    itemCount++;
                    CurrentLine = "";
                }
                else {
                    CurrentLine += line[i];
                }
            }

           
            if (CurrentLine != "") {
                if (itemCount == itemCapacity) {
                    int newCapacity = itemCapacity * 3;
                    string* newItems = new string[newCapacity];
                    for (int j = 0; j < itemCount; j++)
                        newItems[j] = items[j];
                    delete[] items;
                    items = newItems;
                    itemCapacity = newCapacity;
                }
                items[itemCount] = trimingSpaces(CurrentLine);
                itemCount++;
            }

            if (itemCount > 0)
                addTransaction(items, itemCount);
            else
                delete[] items; 
        }

        file.close();
    }

    void addTransaction(string item[], int size) {
        if (capacity == transactionCount) {
            resize();
        }
        Transactions[transactionCount] = item;
        transactionSizes[transactionCount] = size;
        transactionCount++;
    }

    string* getTransactions(int index) {
        if (index >= 0 && index < transactionCount)
            return Transactions[index];
        return nullptr;
    }

    int getTransactionsSize(int index) {
        if (index >= 0 && index < transactionCount)
            return transactionSizes[index];
        return 0;
    }

    int getTransactionCount() {
        return transactionCount;
    }

    ~TransactionManager() {
        for (int i = 0; i < transactionCount; i++) {
            delete[] Transactions[i];
        }
        delete[] Transactions;
        delete[] transactionSizes;
    }
};
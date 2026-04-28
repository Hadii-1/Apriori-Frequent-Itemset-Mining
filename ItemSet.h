#pragma once
#include <string>
using namespace std;

class Itemset {
public:
    string* items;
    int size;
    int supportCount;

    Itemset(string* str, int size) {
        this->size = size;
        supportCount = 0;
        items = new string[size];
        for (int i = 0; i < size; i++) {
            items[i] = str[i];
        }
    }

    void setSupport(int count) {
        supportCount = count;
    }

    bool isSubsetOf(string* transaction, int transactionSize) {
        for (int i = 0; i < size; i++) {
            bool found = false;
            for (int j = 0; j < transactionSize; j++) {
                if (transaction[j] == items[i]) {
                    found = true;
                    break;
                }
            }
            if (!found) return false;
        }
        return true;
    }

    bool equals(Itemset& other) {
        if (this->size != other.size) return false;
        for (int i = 0; i < size; i++) {
            if (this->items[i] != other.items[i]) return false;
        }
        return true;
    }

    ~Itemset() {
        delete[] items;
    }
};
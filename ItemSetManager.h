#pragma once
#include "ItemSet.h"

class ItemsetManager {
    int count;
    int capacity;
    Itemset** sets;

    void resize() {
        int newCapacity = capacity * 3;
        Itemset** newSets = new Itemset * [newCapacity];
        for (int i = 0; i < count; i++) {
            newSets[i] = sets[i];
        }
        capacity = newCapacity;
        delete[] sets;
        sets = newSets;
    }

public:
    ItemsetManager() {
        count = 0;
        capacity = 5;
        sets = new Itemset * [capacity];
    }

    void addItemset(Itemset* set) {
        if (count == capacity)
            resize();
        sets[count] = set;
        count++;
    }

    Itemset* getItemset(int index) {
        if (index >= 0 && index < count)
            return sets[index];
        return nullptr;
    }

    int getCount() {
        return count;
    }


    void deleteContainerOnly() {
        delete[] sets;
        sets = nullptr;
        count = 0;
        capacity = 0;
    }

    ~ItemsetManager() {
        if (sets != nullptr) {
            for (int i = 0; i < count; i++) {
                delete sets[i];   
            }
            delete[] sets;
        }
    }

    bool contains(Itemset* candidate) {
        for (int i = 0; i < count; i++) {
            if (sets[i]->equals(*candidate))
                return true;
        }
        return false;
    }

    void swap(int i, int j) {
        Itemset* temp = sets[i];
        sets[i] = sets[j];
        sets[j] = temp;
    }
};
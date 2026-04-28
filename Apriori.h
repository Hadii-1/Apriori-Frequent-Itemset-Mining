#pragma once
#include "TransactionManager.h"
#include "ItemSetManager.h"
#include <string>
#include <iostream>
#include <fstream>
using namespace std;

class Apriori {
    double minSupport;
public:
    Apriori(double s) {
        minSupport = s;
    }

 
    ItemsetManager* generateC1(TransactionManager& tm) {
        ItemsetManager* C1 = new ItemsetManager();
        for (int i = 0; i < tm.getTransactionCount(); i++) {
            string* OneLine = tm.getTransactions(i);
            int lineCol = tm.getTransactionsSize(i);

            for (int j = 0; j < lineCol; j++) {
                string temp[1];
                temp[0] = OneLine[j];
                Itemset* newItem = new Itemset(temp, 1);

                if (!C1->contains(newItem))
                    C1->addItemset(newItem);
                else
                    delete newItem;
            }
        }
        return C1;
    }

 
    ItemsetManager* filterBySupport(ItemsetManager* candidates, TransactionManager& tm) {
        ItemsetManager* frequent = new ItemsetManager();

        for (int i = 0; i < candidates->getCount(); i++) {
            Itemset* item = candidates->getItemset(i);
            int count = 0;

            for (int t = 0; t < tm.getTransactionCount(); t++) {
                string* transaction = tm.getTransactions(t);
                int tSize = tm.getTransactionsSize(t);
                if (item->isSubsetOf(transaction, tSize))
                    count++;
            }

            double support = (double)count / tm.getTransactionCount();
            if (support >= minSupport) {
                item->setSupport(count);
                frequent->addItemset(item);  
            }
            else {
                delete item;  
            }
        }


        candidates->deleteContainerOnly();
        delete candidates;

        return frequent;
    }

    
    ItemsetManager* generateNextCandidates(ItemsetManager* prev) {
        ItemsetManager* next = new ItemsetManager();
        int n = prev->getCount();

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                Itemset* a = prev->getItemset(i);
                Itemset* b = prev->getItemset(j);

                if (a->size == 1 || checkJoinable(a, b)) {
                    string* combined = new string[a->size + 1];
                    for (int k = 0; k < a->size; k++)
                        combined[k] = a->items[k];
                    combined[a->size] = b->items[b->size - 1];

                    Itemset* newItem = new Itemset(combined, a->size + 1);
                    delete[] combined;

                    if (!next->contains(newItem))
                        next->addItemset(newItem);
                    else
                        delete newItem;
                }
            }
        }
        return next;
    }

  
    bool checkJoinable(Itemset* a, Itemset* b) {
        for (int i = 0; i < a->size - 1; i++) {
            if (a->items[i] != b->items[i])
                return false;
        }
        return true;
    }

    
    void sortItemsets(ItemsetManager* im) {
        int n = im->getCount();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                Itemset* a = im->getItemset(j);
                Itemset* b = im->getItemset(j + 1);

                bool swapFlag = false;

                if (a->size > b->size)
                    swapFlag = true;
                else if (a->size == b->size && a->supportCount < b->supportCount)
                    swapFlag = true;
                else if (a->size == b->size && a->supportCount == b->supportCount) {
                    for (int k = 0; k < a->size; k++) {
                        if (a->items[k] > b->items[k]) {
                            swapFlag = true;
                            break;
                        }
                        else if (a->items[k] < b->items[k]) 
                            break;
                    }
                }

                if (swapFlag)
                    im->swap(j, j + 1);
            }
        }
    }
    void run(TransactionManager& tm, const string& outputFilename = "output.txt") {
        ItemsetManager* allFrequent = new ItemsetManager();
        ItemsetManager* Lk = filterBySupport(generateC1(tm), tm);

        while (Lk->getCount() > 0) {
            for (int i = 0; i < Lk->getCount(); i++) {
                Itemset* item = Lk->getItemset(i);
                Itemset* copy = new Itemset(item->items, item->size);
                copy->setSupport(item->supportCount);
                allFrequent->addItemset(copy);
            }

            ItemsetManager* Ck = generateNextCandidates(Lk);
            delete Lk;
            Lk = filterBySupport(Ck, tm);
        }

        delete Lk;

        sortItemsets(allFrequent);

        // output file
        ofstream outFile(outputFilename);
        if (!outFile.is_open()) {
            cout << "Error: could not open output file: " << outputFilename << endl;
            delete allFrequent;
            return;
        }

        int totalTransactions = tm.getTransactionCount();

    
        outFile << "Frequent Itemsets (min support = "<< (int)(minSupport * 100) << "%)" << endl;
        outFile << "Total Transactions: " << totalTransactions << endl;
        outFile << "========================================" << endl;

        // Write each frequent itemset
        for (int i = 0; i < allFrequent->getCount(); i++) {
            Itemset* item = allFrequent->getItemset(i);

            outFile << "{ ";
            for (int j = 0; j < item->size; j++) {
                outFile << item->items[j];
                if (j != item->size - 1) outFile << ", ";
            }

            double supportPct = (double)item->supportCount / totalTransactions * 100.0;
            outFile << " }  Support Count: " << item->supportCount<< "  Support%: " << supportPct << "%" << endl;
        }

        outFile << "========================================" << endl;
        outFile << "Total Frequent Itemsets Found: " << allFrequent->getCount() << endl;

        outFile.close();

        cout << "Results written to: " << outputFilename << endl;
        cout << "Frequent Itemsets:" << endl;
        for (int i = 0; i < allFrequent->getCount(); i++) {
            Itemset* item = allFrequent->getItemset(i);
            cout << "{ ";
            for (int j = 0; j < item->size; j++) {
                cout << item->items[j];
                if (j != item->size - 1) cout << ", ";
            }
            cout << " }  Support: " << item->supportCount << endl;
        }

        delete allFrequent;
    }
};
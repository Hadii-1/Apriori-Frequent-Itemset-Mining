#include <iostream>
#include "TransactionManager.h"
#include "ItemSetManager.h"
#include "ItemSet.h"
#include "Apriori.h"
using namespace std;

int main() {
    TransactionManager tm;
    tm.loadFromFile("transactions.txt");
    double minsupport;
	cout << "Enter minimum support (0.0 - 1.0): ";
	cin >> minsupport; 

    Apriori apr(minsupport);
    try {
        apr.run(tm, "output.txt");
    }
    catch (exception& e) {
        cout << "Exception: " << e.what() << endl;
    }

    return 0;
}
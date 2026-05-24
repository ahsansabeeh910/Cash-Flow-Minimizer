#include <bits/stdc++.h>
using namespace std;

class Person {
public:
    string name;
    long long netAmount;

    Person(string n = "", long long amt = 0) {
        name = n;
        netAmount = amt;
    }
};

class CompareCreditor {
public:
    bool operator()(Person a, Person b) {
        return a.netAmount < b.netAmount;
    }
};

class CompareDebtor {
public:
    bool operator()(Person a, Person b) {
        return a.netAmount > b.netAmount;
    }
};

class CashFlowMinimizer {
private:

    unordered_map<string, int> personIndex;

    vector<string> persons;

    vector<vector<long long>> transactionGraph;

    queue<pair<string, string>> transactionHistory;

    stack<string> operationsLog;

    map<string, long long> finalBalance;

    int totalPersons;

public:

    CashFlowMinimizer(int n) {
        totalPersons = n;
        transactionGraph.resize(n, vector<long long>(n, 0));
    }

    void addPerson(int index, string name) {
        persons.push_back(name);
        personIndex[name] = index;
        finalBalance[name] = 0;
    }

    void addTransaction(string debtor, string creditor, long long amount) {

        int u = personIndex[debtor];
        int v = personIndex[creditor];

        transactionGraph[u][v] += amount;

        transactionHistory.push({debtor, creditor});

        operationsLog.push(
            debtor + " -> " + creditor + " : Rs " + to_string(amount)
        );
    }

    void displayOriginalTransactions() {

        cout << "\n=========================================\n";
        cout << "        ORIGINAL TRANSACTIONS\n";
        cout << "=========================================\n";

        for (int i = 0; i < totalPersons; i++) {
            for (int j = 0; j < totalPersons; j++) {

                if (transactionGraph[i][j] > 0) {

                    cout << persons[i]
                         << " pays Rs "
                         << transactionGraph[i][j]
                         << " to "
                         << persons[j]
                         << endl;
                }
            }
        }
    }

    vector<long long> calculateNetAmounts() {

        vector<long long> amount(totalPersons, 0);

        for (int p = 0; p < totalPersons; p++) {

            for (int i = 0; i < totalPersons; i++) {

                amount[p] += (transactionGraph[i][p]
                            - transactionGraph[p][i]);
            }
        }

        return amount;
    }

    void minimizeCashFlow() {

        vector<long long> amount = calculateNetAmounts();

        priority_queue<Person,
                       vector<Person>,
                       CompareCreditor> creditors;

        priority_queue<Person,
                       vector<Person>,
                       CompareDebtor> debtors;

        for (int i = 0; i < totalPersons; i++) {

            if (amount[i] > 0) {

                creditors.push(Person(persons[i], amount[i]));
            }

            else if (amount[i] < 0) {

                debtors.push(Person(persons[i], amount[i]));
            }
        }

        cout << "\n=========================================\n";
        cout << "      MINIMIZED CASH FLOW OUTPUT\n";
        cout << "=========================================\n";

        while (!creditors.empty() && !debtors.empty()) {

            Person creditor = creditors.top();
            creditors.pop();

            Person debtor = debtors.top();
            debtors.pop();

            long long settledAmount =
                min(creditor.netAmount, -debtor.netAmount);

            cout << debtor.name
                 << " pays Rs "
                 << settledAmount
                 << " to "
                 << creditor.name
                 << endl;

            operationsLog.push(
                debtor.name + " settled Rs " +
                to_string(settledAmount) +
                " with " + creditor.name
            );

            creditor.netAmount -= settledAmount;
            debtor.netAmount += settledAmount;

            finalBalance[creditor.name] += settledAmount;
            finalBalance[debtor.name] -= settledAmount;

            if (creditor.netAmount > 0) {
                creditors.push(creditor);
            }

            if (debtor.netAmount < 0) {
                debtors.push(debtor);
            }
        }
    }

    void displayFinalBalances() {

        cout << "\n=========================================\n";
        cout << "            FINAL BALANCES\n";
        cout << "=========================================\n";

        for (auto person : finalBalance) {

            cout << setw(15)
                 << left
                 << person.first
                 << " : Rs "
                 << person.second
                 << endl;
        }
    }

    void displayTransactionHistory() {

        cout << "\n=========================================\n";
        cout << "          TRANSACTION HISTORY\n";
        cout << "=========================================\n";

        queue<pair<string, string>> tempQueue = transactionHistory;

        while (!tempQueue.empty()) {

            auto transaction = tempQueue.front();
            tempQueue.pop();

            cout << transaction.first
                 << " -> "
                 << transaction.second
                 << endl;
        }
    }

    void displayOperationLogs() {

        cout << "\n=========================================\n";
        cout << "             OPERATION LOGS\n";
        cout << "=========================================\n";

        stack<string> tempStack = operationsLog;

        while (!tempStack.empty()) {

            cout << tempStack.top() << endl;
            tempStack.pop();
        }
    }
};

int main() {

    cout << "====================================================\n";
    cout << "           CASH FLOW MINIMIZER SYSTEM\n";
    cout << "====================================================\n";

    int n;

    cout << "\nEnter number of persons: ";
    cin >> n;

    CashFlowMinimizer cfm(n);

    cout << "\nEnter names of persons:\n";

    for (int i = 0; i < n; i++) {

        string name;
        cin >> name;

        cfm.addPerson(i, name);
    }

    int transactions;

    cout << "\nEnter number of transactions: ";
    cin >> transactions;

    cout << "\nEnter transactions in format:\n";
    cout << "Debtor Creditor Amount\n\n";

    for (int i = 0; i < transactions; i++) {

        string debtor, creditor;
        long long amount;

        cin >> debtor >> creditor >> amount;

        cfm.addTransaction(debtor, creditor, amount);
    }

    cfm.displayOriginalTransactions();

    cfm.displayTransactionHistory();

    cfm.minimizeCashFlow();

    cfm.displayFinalBalances();

    cfm.displayOperationLogs();

    cout << "\n====================================================\n";
    cout << "       CASH FLOW OPTIMIZATION COMPLETED\n";
    cout << "====================================================\n";

    return 0;
}
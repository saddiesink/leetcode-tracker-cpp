#include <bits/stdc++.h>
#include <windows.h>
using namespace std;

// Convert string to lowercase
string toLowerCase(string s) {
    for (int i = 0; i < s.size(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

struct Problem {
    string name;
    string difficulty;
    string topic;
    string status;
};

void addProblem() {
    Problem p;

    cout << "Enter Problem Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, p.name);

    cout << "Enter Difficulty (Easy/Medium/Hard): ";
    getline(cin, p.difficulty);
    p.difficulty = toLowerCase(p.difficulty);

    cout << "Enter Topic (Array, DP, Graph, etc): ";
    getline(cin, p.topic);

    cout << "Enter Status (Solved/Unsolved): ";
    getline(cin, p.status);
    p.status = toLowerCase(p.status);

    ofstream file("data.txt", ios::app);
    file << p.name << "|" << p.difficulty << "|"
         << p.topic << "|" << p.status << endl;
    file.close();

    cout << "✅ Problem Added Successfully!\n";
}

void showStats() {
    ifstream file("data.txt");
    string line;

    int total = 0, solved = 0;
    int easy = 0, medium = 0, hard = 0;

    while (getline(file, line)) {
        total++;
        stringstream ss(line);
        string name, difficulty, topic, status;

        getline(ss, name, '|');
        getline(ss, difficulty, '|');
        getline(ss, topic, '|');
        getline(ss, status, '|');

        if (status == "solved") solved++;
        if (difficulty == "easy") easy++;
        if (difficulty == "medium") medium++;
        if (difficulty == "hard") hard++;
    }

    file.close();

    cout << "\n📊 Dashboard Statistics\n";
    cout << "Total Problems: " << total << endl;
    cout << "Solved Problems: " << solved << endl;
    cout << "Unsolved Problems: " << total - solved << endl;
    cout << "Easy: " << easy << endl;
    cout << "Medium: " << medium << endl;
    cout << "Hard: " << hard << endl;

    if (total > 0) {
        double rate = (double)solved / total * 100;
        cout << "Success Rate: " << rate << "%\n";
    }
}

void showAllProblems() {
    ifstream file("data.txt");
    string line;

    cout << "\n📋 All Problems:\n";

    while (getline(file, line)) {
        stringstream ss(line);
        string name, difficulty, topic, status;

        getline(ss, name, '|');
        getline(ss, difficulty, '|');
        getline(ss, topic, '|');
        getline(ss, status, '|');

        cout << "----------------------------\n";
        cout << "Name: " << name << endl;
        cout << "Difficulty: " << difficulty << endl;
        cout << "Topic: " << topic << endl;
        cout << "Status: " << status << endl;
    }

    file.close();
}

int main() {

    SetConsoleOutputCP(CP_UTF8);

    int choice;

    while (true) {
        cout << "\n====== LeetCode Tracker ======\n";
        cout << "1. Add Problem\n";
        cout << "2. Show Statistics\n";
        cout << "3. Show All Problems\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addProblem(); break;
            case 2: showStats(); break;
            case 3: showAllProblems(); break;
            case 4:
                cout << "👋 Exiting...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}

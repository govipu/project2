#include <bits/stdc++.h>
using namespace std;

struct Metrics {
    double makespan = 0;
    double tasks = 0;
    double busy = 0;
    double breaks = 0;
    double util = 0;
};

Metrics parseBlock(ifstream& fin) {
    Metrics m;
    string line;

    while (getline(fin, line)) {
        if (line.find("Makespan") != string::npos)
            sscanf(line.c_str(), "Makespan            : %lf", &m.makespan);

        if (line.find("Tasks completed") != string::npos)
            sscanf(line.c_str(), "Tasks completed     : %lf", &m.tasks);

        if (line.find("Busy time") != string::npos)
            sscanf(line.c_str(), "Busy time           : %lf", &m.busy);

        if (line.find("Breaks taken") != string::npos)
            sscanf(line.c_str(), "Breaks taken        : %lf", &m.breaks);

        if (line.find("Utilization") != string::npos)
            sscanf(line.c_str(), "Utilization         : %lf%%", &m.util);

        if (line.find("RESULTS") != string::npos &&
            m.makespan > 0)
            break;
    }

    return m;
}

void add(Metrics& a, const Metrics& b) {
    a.makespan += b.makespan;
    a.tasks += b.tasks;
    a.busy += b.busy;
    a.breaks += b.breaks;
    a.util += b.util;
}

void divide(Metrics& a, int n) {
    a.makespan /= n;
    a.tasks /= n;
    a.busy /= n;
    a.breaks /= n;
    a.util /= n;
}

void printRow(const string& name, const Metrics& m) {
    cout << left << setw(12) << name
         << setw(12) << fixed << setprecision(2) << m.makespan
         << setw(12) << m.tasks
         << setw(12) << m.busy
         << setw(12) << m.breaks
         << setw(12) << m.util << "\n";
}

int main() {
    Metrics fcfsAvg, randomAvg, greedyAvg;

    for (int i = 1; i <= 100; i++) {
        char fname[20];
        sprintf(fname, "input_%02d.txt", i);

        system((string("compare.exe ") + fname +
                " > compare_out.txt").c_str());

        system((string("greedy.exe ") + fname +
                " > greedy_out.txt").c_str());

        ifstream fc("compare_out.txt");
        Metrics fcfs = parseBlock(fc);
        Metrics random = parseBlock(fc);

        ifstream gr("greedy_out.txt");
        Metrics greedy = parseBlock(gr);

        add(fcfsAvg, fcfs);
        add(randomAvg, random);
        add(greedyAvg, greedy);
    }

    divide(fcfsAvg, 100);
    divide(randomAvg, 100);
    divide(greedyAvg, 100);

    cout << "\n============================================================\n";
    cout << "AVERAGE RESULTS OVER 100 INPUT FILES\n";
    cout << "============================================================\n";

    cout << left
         << setw(12) << "Algorithm"
         << setw(12) << "Makespan"
         << setw(12) << "Tasks"
         << setw(12) << "Busy"
         << setw(12) << "Breaks"
         << setw(12) << "Util%\n";

    printRow("FCFS", fcfsAvg);
    printRow("Random", randomAvg);
    printRow("Greedy", greedyAvg);

    return 0;
}
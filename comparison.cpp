#include <bits/stdc++.h>
using namespace std;

struct Task {
    int id;
    int prereqCount;
    vector<pair<int,double>> successors;
};

struct Mechanic {
    int id;
    int availableAt;
    int consecutiveTasks;
    int busyTime;
    int breaks;
};

struct ScheduleEntry {
    int mechanic;
    int start;
    int end;
    int taskId;
};

int N, M, Kf;
vector<Task> tasks;
vector<Mechanic> mechanics;
vector<ScheduleEntry> sched;

mt19937 rng((unsigned)chrono::steady_clock::now()
                .time_since_epoch().count());

////////////////////////////////////////////////////////////
// RESET SYSTEM
////////////////////////////////////////////////////////////

void resetSystem() {
    mechanics.clear();
    sched.clear();

    for (int i = 0; i < M; i++) {
        mechanics.push_back({i, 0, 0, 0, 0});
    }
}

////////////////////////////////////////////////////////////
// READ INPUT FILE WITH DAG
////////////////////////////////////////////////////////////

void readInput(const string& filename) {
    ifstream fin(filename);

    if (!fin.is_open()) {
        cerr << "Error: cannot open file " << filename << "\n";
        exit(1);
    }

    fin >> N >> M >> Kf;

    tasks.clear();
    int totalTasks = 0;

    for (int ci = 0; ci < N; ci++) {
        int T, E;
        fin >> T >> E;

        int base = totalTasks;

        for (int i = 0; i < T; i++) {
            tasks.push_back({totalTasks++, 0, {}});
        }

        for (int i = 0; i < E; i++) {
            int u, v;
            double p;
            fin >> u >> v >> p;

            u += base;
            v += base;

            tasks[u].successors.push_back({v, p});
            tasks[v].prereqCount++;
        }
    }

    // Ignore car counts
    for (int i = 0; i < N; i++) {
        int dummy;
        fin >> dummy;
    }

    fin.close();
}

////////////////////////////////////////////////////////////
// PRINT METRICS
////////////////////////////////////////////////////////////

void printMetrics(const string& algo) {
    int makespan = 0;
    int totalBusy = 0;
    int totalBreaks = 0;

    for (auto &e : sched)
        makespan = max(makespan, e.end);

    for (auto &m : mechanics) {
        totalBusy += m.busyTime;
        totalBreaks += m.breaks;
    }

    double utilization =
        makespan == 0 ? 0.0 :
        (double)totalBusy / (makespan * M);

    cout << "\n====================================\n";
    cout << algo << " RESULTS\n";
    cout << "====================================\n";
    cout << "Makespan            : " << makespan << "\n";
    cout << "Tasks completed     : " << sched.size() << "\n";
    cout << "Busy time           : " << totalBusy << "\n";
    cout << "Breaks taken        : " << totalBreaks << "\n";
    cout << "Utilization         : "
         << fixed << setprecision(2)
         << utilization * 100 << "%\n";
}

////////////////////////////////////////////////////////////
// CREATE NEW DYNAMIC TASK
////////////////////////////////////////////////////////////

void spawnTask(queue<int>& q) {
    Task nt;
    nt.id = tasks.size();
    nt.prereqCount = 0;
    nt.successors = {};

    tasks.push_back(nt);
    q.push(nt.id);
}

////////////////////////////////////////////////////////////
// FCFS WITH TRUE DYNAMIC SPAWNING
////////////////////////////////////////////////////////////

void runFCFS() {
    resetSystem();

    queue<int> q;
    vector<int> indeg(tasks.size());

    for (auto &t : tasks)
        indeg[t.id] = t.prereqCount;

    for (auto &t : tasks)
        if (indeg[t.id] == 0)
            q.push(t.id);

    uniform_real_distribution<> probDist(0, 1);

    while (!q.empty()) {
        int tid = q.front();
        q.pop();

        int mech = 0;

        for (int i = 1; i < M; i++) {
            if (mechanics[i].availableAt <
                mechanics[mech].availableAt)
                mech = i;
        }

        int start = mechanics[mech].availableAt;
        int finish = start + 1;

        sched.push_back({mech, start, finish, tid});

        mechanics[mech].busyTime++;
        mechanics[mech].consecutiveTasks++;

        if (mechanics[mech].consecutiveTasks >= Kf) {
            mechanics[mech].availableAt = finish + 1;
            mechanics[mech].consecutiveTasks = 0;
            mechanics[mech].breaks++;
        } else {
            mechanics[mech].availableAt = finish;
        }

        // Process static DAG dependencies
        for (auto &[nxt, p] : tasks[tid].successors) {
            indeg[nxt]--;
            if (indeg[nxt] == 0)
                q.push(nxt);

            // probabilistic dynamic spawn
            double r = probDist(rng);
            if (r > p) {
                spawnTask(q);
            }
        }
    }

    printMetrics("FCFS");
}

////////////////////////////////////////////////////////////
// RANDOM WITH TRUE DYNAMIC SPAWNING
////////////////////////////////////////////////////////////

void runRandom() {
    resetSystem();

    queue<int> q;
    vector<int> indeg(tasks.size());

    for (auto &t : tasks)
        indeg[t.id] = t.prereqCount;

    for (auto &t : tasks)
        if (indeg[t.id] == 0)
            q.push(t.id);

    uniform_real_distribution<> probDist(0, 1);
    uniform_int_distribution<> mechDist(0, M - 1);

    while (!q.empty()) {
        int tid = q.front();
        q.pop();

        int mech = mechDist(rng);

        int start = mechanics[mech].availableAt;
        int finish = start + 1;

        sched.push_back({mech, start, finish, tid});

        mechanics[mech].busyTime++;
        mechanics[mech].consecutiveTasks++;

        if (mechanics[mech].consecutiveTasks >= Kf) {
            mechanics[mech].availableAt = finish + 1;
            mechanics[mech].consecutiveTasks = 0;
            mechanics[mech].breaks++;
        } else {
            mechanics[mech].availableAt = finish;
        }

        // Process static DAG dependencies
        for (auto &[nxt, p] : tasks[tid].successors) {
            indeg[nxt]--;
            if (indeg[nxt] == 0)
                q.push(nxt);

            // probabilistic dynamic spawn
            double r = probDist(rng);
            if (r > p) {
                spawnTask(q);
            }
        }
    }

    printMetrics("RANDOM");
}

////////////////////////////////////////////////////////////
// MAIN
////////////////////////////////////////////////////////////

int main(int argc, char* argv[]) {
    string filename = "input_01.txt";

    if (argc >= 2)
        filename = argv[1];

    cout << "Reading input file: " << filename << "\n";

    readInput(filename);
    runFCFS();

    readInput(filename);
    runRandom();

    return 0;
}
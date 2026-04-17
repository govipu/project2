/*
=============================================================================
  Random Input Generator for Garage Scheduling (Problem 3)
  Asks how many files to generate, then creates each one randomly.
=============================================================================
*/
#include <bits/stdc++.h>
using namespace std;

int main() {
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    auto ri = [&](int lo, int hi)    { return uniform_int_distribution<>(lo, hi)(rng); };
    auto rd = [&](double lo, double hi) { return uniform_real_distribution<>(lo, hi)(rng); };

    cout << "+=============================================+\n";
    cout << "|  Garage Scheduling  Random Input Generator |\n";
    cout << "+=============================================+\n\n";

    int numFiles;
    cout << "How many input files to generate? ";
    cin >> numFiles;

    for (int fi = 0; fi < numFiles; fi++) {
        // Build filename: input_01.txt, input_02.txt, ...
        ostringstream oss;
        oss << "input_" << setw(2) << setfill('0') << (fi + 1) << ".txt";
        string fname = oss.str();

        int N = ri(1, 4);   // 1–4 car types
        int M = ri(2, 5);   // 2–5 mechanics
        int K = ri(2, 5);   // fatigue limit

        ofstream out(fname);

        out << N << " " << M << " " << K << "\n";

        for (int ci = 0; ci < N; ci++) {
            int T = ri(3, 7);  // 3–7 tasks per car type

            // Random DAG: for each pair (i,j) with i<j, add edge with ~40% chance
            vector<tuple<int,int,double>> edges;
            for (int i = 0; i < T; i++)
                for (int j = i + 1; j < T; j++)
                    if (ri(0, 9) < 4) {
                        double p = round(rd(0.1, 0.9) * 10.0) / 10.0;
                        edges.emplace_back(i, j, p);
                    }

            out << T << " " << edges.size() << "\n";
            out << fixed << setprecision(1);
            for (auto& [fr, to, p] : edges)
                out << fr << " " << to << " " << p << "\n";
        }

        // Cars of each type to service today (1–3)
        for (int ci = 0; ci < N; ci++)
            out << ri(1, 3) << "\n";

        out.close();

        cout << "  [" << setw(2) << setfill('0') << (fi + 1) << "] "
             << fname << "    N=" << N << "  M=" << M << "  K=" << K << "\n";
    }

    cout << "\nDone! Run:  ./greedy.exe or ./a.exe input_01.txt\n\n";
    return 0;
}

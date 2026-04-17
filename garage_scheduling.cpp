#include <bits/stdc++.h>
using namespace std;

struct Task {
    int id, carType, instanceId, prereqCount;
    vector<pair<int,double>> successors;
};
struct Mechanic  { int id, availableAt, consecutiveTasks; };
struct SchedEntry{ int mechanic, startTime, taskId; bool isDynamic; };
struct CarTpl    { int numTasks; vector<tuple<int,int,double>> edges; };

int N, M, Kf;
int nextId = 0, instCtr = 0;

vector<CarTpl>    carTypes;
deque<Task>       tasks;
vector<Mechanic>  mechs;
vector<SchedEntry>sched;
map<int,int>      ft;

priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> rQ;
mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
double rnd(){ return uniform_real_distribution<>(0,1)(rng); }

string lbl(int id){
    return "C"+to_string(tasks[id].carType)+
           "-I"+to_string(tasks[id].instanceId)+
           "-T"+to_string(id);
}

void schedule(bool dyn=false){
    while(!rQ.empty()){
        auto[es,tid]=rQ.top(); rQ.pop();
        int bm=0, ba=max(mechs[0].availableAt,es);
        for(int i=1;i<M;i++){
            int a=max(mechs[i].availableAt,es);
            if(a<ba){ba=a;bm=i;}
        }
        int s=ba, f=s+1;
        if(s > mechs[bm].availableAt) mechs[bm].consecutiveTasks = 0;
        sched.push_back({bm,s,tid,dyn});
        ft[tid]=f;
        auto& mc=mechs[bm];
        if(++mc.consecutiveTasks>=Kf){
            mc.availableAt=f+1;
            mc.consecutiveTasks=0;
        } else {
            mc.availableAt=f;
        }
        for(int si=0,ns=(int)tasks[tid].successors.size();si<ns;si++){
            int sid=tasks[tid].successors[si].first;
            if(--tasks[sid].prereqCount==0) rQ.push({f,sid});
        }
    }
}

void printSched(const char* title){
    auto s2=sched;
    sort(s2.begin(),s2.end(),[](auto&a,auto&b){
        return a.mechanic!=b.mechanic?a.mechanic<b.mechanic:a.startTime<b.startTime;});
    int mk=0,stat=0;
    for(auto&e:s2){mk=max(mk,e.startTime+1);stat+=!e.isDynamic;}
    printf("\n+------------------------------------------------------+\n");
    printf("|  %s\n",title);
    printf("+----------+-------+-----+---------------+-----------+\n");
    printf("| Mechanic | Start | End | Task          | Flag      |\n");
    printf("+----------+-------+-----+---------------+-----------+\n");
    for(auto&e:s2)
        printf("| %-8s | %5d | %3d | %-13s | %-9s |\n",
               ("M"+to_string(e.mechanic)).c_str(),
               e.startTime, e.startTime+1,
               lbl(e.taskId).c_str(),
               e.isDynamic?"[dynamic]":"[static]");
    printf("+----------+-------+-----+---------------+-----------+\n");
    printf("  Makespan=%d  |  Tasks=%d  (%d static + %d dynamic)\n",
           mk,(int)s2.size(),stat,(int)s2.size()-stat);
}
void printFinalMetrics() {
    int makespan = 0;
    int totalBusy = sched.size();
    int totalBreaks = 0;

    vector<int> breaks(M, 0);

    for (auto &e : sched) {
        makespan = max(makespan, e.startTime + 1);
    }

    for (auto &m : mechs) {
        // approximate break count using final state
        totalBreaks += (m.availableAt - makespan > 0);
    }

    double utilization =
        (double) totalBusy / (makespan * M);

    printf("\n====================================\n");
    printf("GREEDY RESULTS\n");
    printf("====================================\n");
    printf("Makespan            : %d\n", makespan);
    printf("Tasks completed     : %d\n", totalBusy);
    printf("Busy time           : %d\n", totalBusy);
    printf("Breaks taken        : %d\n", totalBreaks);
    printf("Utilization         : %.2f%%\n",
           utilization * 100.0);
}

void genSubs(int cid){
    int ns=(int)tasks[cid].successors.size();
    for(int si=0;si<ns;si++){
        int sid=tasks[cid].successors[si].first;
        double prob=tasks[cid].successors[si].second;
        double r=rnd();
        printf("    prob-check  %s -> %s  p=%.2f  rand=%.2f",
               lbl(cid).c_str(),lbl(sid).c_str(),prob,r);
        if(r>prob){
            Task nt;
            nt.id=nextId++;
            nt.carType=tasks[cid].carType;
            nt.instanceId=tasks[cid].instanceId;
            nt.prereqCount=0;
            nt.successors={};
            tasks.push_back(nt);
            int pf=ft[cid];
            printf("  => SPAWNED %s\n",lbl(nt.id).c_str());
            rQ.push({pf,nt.id});
            schedule(true);
            printSched("UPDATED SCHEDULE");
        } else {
            printf("  => no sub-task\n");
        }
    }
}

void simulate(){
    printf("\n========== RUNTIME SIMULATION ==========\n");
    size_t idx=0;
    while(idx<sched.size()){
        sort(sched.begin()+(ptrdiff_t)idx,sched.end(),
             [](auto&a,auto&b){
                 if(a.startTime!=b.startTime) return a.startTime<b.startTime;
                 return a.mechanic<b.mechanic;
             });
        int tid = sched[idx].taskId;
        int mech= sched[idx].mechanic;
        int st  = sched[idx].startTime;
        bool dyn= sched[idx].isDynamic;
        printf("\n  [t=%d] M%d executes %s%s\n",
               st,mech,lbl(tid).c_str(),dyn?" [DYNAMIC]":"");
        genSubs(tid);
        idx++;
    }
}

void instantiate(int ti){
    int iid=instCtr++, base=nextId;
    auto&ct=carTypes[ti];
    for(int i=0;i<ct.numTasks;i++){
        Task t; t.id=nextId++; t.carType=ti;
        t.instanceId=iid; t.prereqCount=0; t.successors={};
        tasks.push_back(t);
    }
    for(auto&[f,to,p]:ct.edges){
        tasks[base+f].successors.push_back({base+to,p});
        tasks[base+to].prereqCount++;
    }
    for(int gi=base;gi<nextId;gi++)
        if(tasks[gi].prereqCount==0) rQ.push({0,gi});
}

void readInput(const string& filename){
    ifstream fin(filename);
    if(!fin.is_open()){
        fprintf(stderr, "Error: cannot open input file '%s'\n", filename.c_str());
        exit(1);
    }

    fin >> N >> M >> Kf;
    for(int i=0;i<M;i++) mechs.push_back({i,0,0});

    carTypes.resize(N);
    for(int ci=0;ci<N;ci++){
        int T,E;
        fin >> T >> E;
        carTypes[ci].numTasks=T;
        for(int ei=0;ei<E;ei++){
            int f,t; double p;
            fin >> f >> t >> p;
            carTypes[ci].edges.push_back({f,t,p});
        }
    }

    for(int ci=0;ci<N;ci++){
        int cnt;
        fin >> cnt;
        for(int k=0;k<cnt;k++) instantiate(ci);
    }

    fin.close();
}

int main(int argc, char* argv[]){
    string filename = "input.txt";
    if(argc >= 2) filename = argv[1];

    printf("+============================================+\n");
    printf("|        GARAGE SCHEDULING — Problem 3       |\n");
    printf("+============================================+\n");
    printf("  Reading input from: %s\n\n", filename.c_str());

    readInput(filename);

    printf("Parameters: N=%d car types  M=%d mechanics  K=%d fatigue limit\n\n", N, M, Kf);

    printf("--- Task Dependency Graph ---\n");
    for(auto&t:tasks){
        printf("  %s  prereqs=%d  ->",lbl(t.id).c_str(),t.prereqCount);
        for(auto&[s,p]:t.successors) printf("  %s(p=%.2f)",lbl(s).c_str(),p);
        printf("\n");
    }

    printf("\n[Phase 1] Building initial optimal schedule (static tasks only)...\n");
    schedule(false);
    printSched("INITIAL SCHEDULE  (static tasks only)");

    printf("\n[Phase 2] Simulating with probabilistic sub-task generation...\n");
    simulate();
   printSched("FINAL SCHEDULE  (static + dynamic tasks)");
printFinalMetrics();
return 0;
}
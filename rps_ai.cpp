// rps_ai.cpp - Markov + weighted probabilistic prediction + randomness mix
#include <bits/stdc++.h>
using namespace std;
const string COUNTS_FILE = "counts.txt";
vector<string> moves = {"rock","paper","scissors"};
map<string,int> counts;
map<string,map<string,int>> trans; // trans[from][to]
string last_move = "";
const int MIX_PCT = 20; // chance AI chooses fully random move

void init_counts(){
    counts["rock"]=counts["paper"]=counts["scissors"]=0;
    trans.clear();
    for(auto &a: moves) for(auto &b: moves) trans[a][b]=0;
    last_move = "";
}

void load_counts(){
    init_counts();
    ifstream in(COUNTS_FILE);
    if(!in) return;
    string line;
    bool in_trans = false;
    while(getline(in, line)){
        if(line.size()==0) continue;
        if(line == "TRANS") { in_trans = true; continue; }
        if(!in_trans){
            stringstream ss(line);
            string a; ss >> a;
            if(a=="last"){
                string lm; ss >> lm; last_move = (lm == "-" ? "" : lm);
            } else {
                int v=0; ss >> v;
                if(a=="rock"||a=="paper"||a=="scissors") counts[a]=v;
            }
        } else {
            stringstream ss(line);
            string key; int v; ss >> key >> v;
            auto pos = key.find("->");
            if(pos!=string::npos){
                string from = key.substr(0,pos);
                string to = key.substr(pos+2);
                if(trans.count(from) && trans[from].count(to)) trans[from][to]=v;
            }
        }
    }
    in.close();
}

void save_counts(){
    ofstream out(COUNTS_FILE, ios::trunc);
    out << "rock " << counts["rock"] << "\n";
    out << "paper " << counts["paper"] << "\n";
    out << "scissors " << counts["scissors"] << "\n";
    out << "last " << (last_move.size()?last_move:"-") << "\n";
    out << "TRANS\n";
    for(auto &a: moves) for(auto &b: moves) out << a << "->" << b << " " << trans[a][b] << "\n";
    out.close();
}

string losesTo(const string &pred){
    if(pred=="rock") return "paper";
    if(pred=="paper") return "scissors";
    return "rock";
}

// sample one item from list `keys` with weights `weights`
string weighted_sample(const vector<string>& keys, const vector<double>& weights){
    double sum = 0.0;
    for(double w: weights) sum += w;
    if(sum <= 0.0) return keys[rand() % keys.size()];
    double r = ((double)rand() / RAND_MAX) * sum;
    double acc = 0.0;
    for(size_t i=0;i<keys.size();++i){
        acc += weights[i];
        if(r <= acc) return keys[i];
    }
    return keys.back();
}

int main(int argc, char** argv){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    srand((unsigned)chrono::system_clock::now().time_since_epoch().count());

    if(argc < 2){ cerr << "usage: rps_ai <move> | rps_ai reset\n"; return 1; }
    string arg = argv[1];
    for(char &c: arg) c = tolower(c);
    if(arg=="reset"){ init_counts(); save_counts(); cout << "ok reset\n"; return 0; }
    if(arg!="rock" && arg!="paper" && arg!="scissors"){ cerr << "invalid\n"; return 2; }

    load_counts();

    // Predict using Markov if possible; else global freq.
    string predicted;
    bool used_markov = false;

    if(last_move != ""){
        vector<double> weights;
        for(auto &b: moves) weights.push_back((double)(trans[last_move][b] + 1)); // +1 smoothing
        double sumw = 0; for(double w: weights) sumw += w;
        if(sumw > 1e-9){
            predicted = weighted_sample(moves, weights);
            used_markov = true;
        }
    }

    if(!used_markov){
        vector<double> weights;
        for(auto &b: moves) weights.push_back((double)(counts[b] + 1)); // +1 smoothing
        predicted = weighted_sample(moves, weights);
    }

    // AI move: usually counter predicted, but sometimes random
    string ai;
    if(rand() % 100 < MIX_PCT) ai = moves[rand()%3];
    else ai = losesTo(predicted);

    // update counts & transitions
    counts[arg] += 1;
    if(last_move != "") trans[last_move][arg] += 1;
    last_move = arg;
    save_counts();

    cout << ai << " " << predicted << endl;
    return 0;
}

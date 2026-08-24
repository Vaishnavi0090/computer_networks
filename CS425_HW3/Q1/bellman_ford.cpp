#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

struct Edge {
    char from, to;
    int weight;
};

int main() {
    vector<Edge> edges = {
        {'A','B',1},{'B','A',1},{'A','E',1},{'E','A',1},
        {'B','C',1},{'C','B',1},{'C','G',1},{'G','C',1},
        {'C','F',3},{'F','C',3},{'C','J',4},{'J','C',4},
        {'D','J',2},{'J','D',2},{'F','K',1},{'K','F',1},
        {'K','D',1},{'D','K',1},{'D','H',1},{'H','D',1},
        {'D','E',5},{'E','D',5},{'G','H',1},{'H','G',1},
        {'E','G',1},{'G','E',1}
    };

    map<char,int> id = {
        {'A',0},{'B',1},{'C',2},{'D',3},{'E',4},
        {'F',5},{'G',6},{'H',7},{'J',8},{'K',9}
    };

    char src, dest;
    cout << "Enter source: ";
    cin >> src;
    cout << "Enter destination: ";
    cin >> dest;

    if (!id.count(src) || !id.count(dest)) {
        cout << "Invalid input\n";
        return 0;
    }

    vector<int> dist(10, INF);
    map<char,char> parent;

    dist[id[src]] = 0;

    // Relax edges (V-1 times)
    for (int i = 0; i < 9; i++) {
        for (auto &e : edges) {
            if (dist[id[e.from]] < INF &&
                dist[id[e.from]] + e.weight < dist[id[e.to]]) {
                
                dist[id[e.to]] = dist[id[e.from]] + e.weight;
                parent[e.to] = e.from;
            }
        }
    }

    if (dist[id[dest]] == INF) {
        cout << "No path exists\n";
        return 0;
    }

    cout << "Shortest Distance: " << dist[id[dest]] 
         << " (Bellman-Ford)\n";

    // Reconstruct path
    vector<char> path;
    for (char cur = dest; cur != src; cur = parent[cur])
        path.push_back(cur);

    path.push_back(src);
    reverse(path.begin(), path.end());

    cout << "Path: ";
    for (char c : path) cout << c << " ";
    cout << "\n";
}
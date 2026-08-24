#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    map<char, vector<pair<char,int>>> graph;

    graph['A'] = {{'B',1},{'E',1}};
    graph['B'] = {{'A',1},{'C',1}};
    graph['C'] = {{'B',1},{'G',1},{'J',4},{'F',3}};
    graph['D'] = {{'E',5},{'H',1},{'K',1},{'J',2}};
    graph['E'] = {{'A',1},{'G',1},{'D',5}};
    graph['F'] = {{'K',1},{'C',3}};
    graph['G'] = {{'H',1},{'E',1},{'C',1}};
    graph['H'] = {{'D',1},{'G',1}};
    graph['J'] = {{'D',2},{'C',4}};
    graph['K'] = {{'F',1},{'D',1}};

    map<char,int> id = {
        {'A',0},{'B',1},{'C',2},{'D',3},{'E',4},
        {'F',5},{'G',6},{'H',7},{'J',8},{'K',9}
    };

    char src, dest;
    cout << "Enter source: ";
    cin >> src;
    cout << "Enter destination: ";
    cin >> dest;

    if (!graph.count(src) || !graph.count(dest)) {
        cout << "Invalid input\n";
        return 0;
    }

    vector<int> dist(10, INF);
    map<char,char> parent;

    dist[id[src]] = 0;

    priority_queue<pair<int,char>, vector<pair<int,char>>, greater<>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();

        if (d > dist[id[node]]) continue;

        for (auto &nbr : graph[node]) {
            char next = nbr.first;
            int w = nbr.second;

            if (dist[id[node]] + w < dist[id[next]]) {
                dist[id[next]] = dist[id[node]] + w;
                parent[next] = node;
                pq.push({dist[id[next]], next});
            }
        }
    }

    if (dist[id[dest]] == INF) {
        cout << "No path exists\n";
        return 0;
    }

    cout << "Shortest Distance: " << dist[id[dest]] 
         << " (Dijkstra)\n";

    vector<char> path;
    for (char cur = dest; cur != src; cur = parent[cur])
        path.push_back(cur);

    path.push_back(src);
    reverse(path.begin(), path.end());

    cout << "Path: ";
    for (char c : path) cout << c << " ";
    cout << "\n";
}
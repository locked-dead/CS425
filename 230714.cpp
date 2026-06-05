#include <bits/stdc++.h>
#include <unordered_map>
#include <iostream>

using namespace std;

#define int long long
#define INF (int)1e9+7
typedef unordered_map<char, unordered_map<char, int>> Graph;

Graph graph = {
    {'A', {{'B', 1}, {'E', 1}}},
    {'B', {{'A', 1}, {'C', 1}}},
    {'C', {{'B', 1}, {'G', 1}, {'F', 3}, {'J', 4}}},
    {'D', {{'E', 5}, {'H', 1}, {'J', 2}, {'K', 1}}},
    {'E', {{'A', 1}, {'G', 1}, {'D', 5}}},
    {'F', {{'K', 1}, {'C', 3}}},
    {'G', {{'E', 1}, {'H', 1}, {'C', 1}}},
    {'H', {{'G', 1}, {'D', 1}}},
    {'J', {{'D', 2}, {'C', 4}}},
    {'K', {{'D', 1}, {'F', 1}}}
};

pair<vector<char>, int> dijkstra(const Graph& g, char src, char end) {
    unordered_map<char, int> dist;
    unordered_map<char, char> prev;
    
    for (const auto& pair : g) {
        dist[pair.first] = INF;
        prev[pair.first] = '\0';
    }
    dist[src] = 0;

    priority_queue<pair<int, char>, vector<pair<int, char>>, greater<pair<int, char>>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d == INF) break;
        if (d > dist[u]) continue;

        for (const auto& [v, w] : g.at(u)) {
            int nd = dist[u] + w;

            if (nd < dist[v]) {
                dist[v] = nd;
                prev[v] = u;
                pq.push({nd, v});
            }
        }
    }

    vector<char> path;
    char u = end;
    while (u != '\0') {
        path.push_back(u);
        u = prev[u];
    }
    reverse(path.begin(), path.end());

    if (dist[end] == INF) return {{}, INF};
    return {path, dist[end]};
}

struct Edge {
    char u, v;
    int w;
};

pair<vector<char>, int> bellman_ford(const Graph& g, char src, char end) {
    unordered_map<char, int> dist;
    unordered_map<char, char> prev;
    
    for (const auto& pair : g) {
        dist[pair.first] = INF;
        prev[pair.first] = '\0';
    }
    dist[src] = 0;

    vector<Edge> edges;
    for (const auto& [u, l] : g) {
        for (const auto& [v, w] : l) {
            edges.push_back({u, v, w});
        }
    }

    int V = g.size();
    for (int i = 0; i < V - 1; ++i) {
        for (const auto& edge : edges) {
            if (dist[edge.u] != INF && dist[edge.u] + edge.w < dist[edge.v]) {
                dist[edge.v] = dist[edge.u] + edge.w;
                prev[edge.v] = edge.u;
            }
        }
    }

    vector<char> path;
    char u = end;
    while (u != '\0') {
        path.push_back(u);
        u = prev[u];
    }
    reverse(path.begin(), path.end());

    if (dist[end] == INF) return {{}, INF};
    return {path, dist[end]};
}

signed main() {
    vector<char> nodes;
    for (const auto& pair : graph) {
        nodes.push_back(pair.first);
    }
    sort(nodes.begin(), nodes.end());

    cout << "Available nodes: ";
    for (size_t i = 0; i < nodes.size(); ++i) {
        cout << nodes[i] << (i < nodes.size() - 1 ? ", " : "");
    }
    cout << "\n";

    string source_str, dest_str;
    cout << "Enter the source node: ";
    cin >> source_str;
    cout << "Enter the destination node: ";
    cin >> dest_str;

    char source = toupper(source_str[0]);
    char destination = toupper(dest_str[0]);

    if (graph.find(source) == graph.end() || graph.find(destination) == graph.end()) {
        cout << "Invalid source or destination node.\n";
        return 0;
    }

    auto dijkstra_result = dijkstra(graph, source, destination);
    cout << "\n--- Dijkstra's Algorithm ---\n";
    if (dijkstra_result.second == INF) {
        cout << "No path found.\n";
    } else {
        cout << "Route: ";
        for (size_t i = 0; i < dijkstra_result.first.size(); ++i) {
            cout << dijkstra_result.first[i] << (i < dijkstra_result.first.size() - 1 ? " -> " : "");
        }
        cout << "\nCost: " << dijkstra_result.second << "\n";
    }

    auto bf_result = bellman_ford(graph, source, destination);
    cout << "\n--- Bellman-Ford Algorithm ---\n";
    if (bf_result.second == INF) {
        cout << "No path found.\n";
    } else {
        cout << "Route: ";
        for (size_t i = 0; i < bf_result.first.size(); ++i) {
            cout << bf_result.first[i] << (i < bf_result.first.size() - 1 ? " -> " : "");
        }
        cout << "\nCost: " << bf_result.second << "\n";
    }

    return 0;
}
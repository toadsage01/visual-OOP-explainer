#include<iostream>
#include<algorithm>
// #include<numeric>
#include<vector>
// #include<deque>
// #include<array>
#include<limits>
#include<queue>
#include<unordered_map>
#include<list>

using namespace std;

class Graph {
    public:
    unordered_map<int, list<pair<int, int>>> adj;

    // Add edge to the graph
    void addEdge(int u, int v, int weight=1, bool directed=false) {
        adj[u].push_back({v, weight});
        if(!directed) {
            adj[v].push_back({u, weight});
        }
    }

    // Remove edge from the graph
    void removeEdge(int u, int v, bool directed, int weight) {
        adj[u].remove_if([&](auto &p) { return p.first == v; });
        if(!directed) {
            adj[v].remove_if([&](auto &p) { return p.first == u; });
        }
    }

    // Print the adjacency list
    void print() {
        for(auto &node : adj) {
            cout << node.first << "-> ";
            for(auto &nbr : node.second) {
                cout << "(" << nbr.first << ", w = " << nbr.second << ") ";
            }
            cout << endl;
        }
    }

    // Count total no. of vertices
    int countVertices() {
        return adj.size();
    }

    // Count total no. of edges
    int countEdges(bool directed) {
        int sum = 0;
        for(auto &node : adj) {
            sum += node.second.size();
        }
        return directed ? sum : sum / 2;
    }

    // Check if an edge exists
    bool hasEdge(int u, int v) {
        for(auto &nbr : adj[u]) {
            if(nbr.first == v) return true;
        }
        return false;
    }

    // BFS traversal
    void bfs(int start) {
        unordered_map<int, bool> visited;
        queue<int> q;
        visited[start] = true;
        q.push(start);

        while(!q.empty()) {
            int node = q.front();
            q.pop();
            cout << node << " ";

            for(auto &nbr : adj[node]) {
                if(!visited[nbr.first]) {
                    visited[nbr.first] = true;
                    q.push(nbr.first);
                }
            }
        }
        cout << endl;
    }

    // DFS traversal
    void dfsHelper(int node, unordered_map<int, bool> &visited) {
        visited[node] = true;
        cout << node << " ";

        for(auto &nbr : adj[node]) {
            if(!visited[nbr.first]) {
                dfsHelper(nbr.first, visited);
            }
        }
    }

    void dfs(int start) {
        unordered_map<int, bool> visited;
        dfsHelper(start, visited);
        cout << endl;
    }

    void dijkstra(int src) {
        unordered_map<int, int> dist;
        for(auto &node : adj) dist[node.first] = numeric_limits<int>::max();
        dist[src] = 0;

        // min-heap pq storing {distance, node}
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        pq.push({0, src});

        while(!pq.empty()) {
            pair<int, int> top = pq.top();
            int d = top.first;
            int node = top.second;
            // auto[d, node] = pq.top(); // structured binding supported in c++ v17
            pq.pop();

            if(d > dist[node]) continue;

            // for(auto &[nbr, weight] : adj[node]) { c++17 supports
               for(auto &edge : adj[node]) {
                int nbr = edge.first;
                int weight = edge.second;
                if(dist[node] + weight < dist[nbr]) {
                    dist[nbr] = dist[node] + weight;
                    pq.push({dist[nbr], nbr});
                }
            }
        }

        for(auto &p : dist) {
            cout << "Node " << p.first << " -> Distance: " << p.second << "\n";
        }
    }

    // Detect cycle in undirected graph
    bool hasCycleUndirectedHelper(int node, int parent, unordered_map<int, bool> &visited) {
        visited[node] = true;
        for (auto &nbr : adj[node]) {
            if (!visited[nbr.first]) {
                if (hasCycleUndirectedHelper(nbr.first, node, visited)) return true;
            }
            else if (nbr.first != parent) {
                return true;
            }
        }
        return false;
    }

    bool hasCycleUndirected() {
        unordered_map<int, bool> visited;
        for (auto &node : adj) {
            if (!visited[node.first]) {
                if (hasCycleUndirectedHelper(node.first, -1, visited)) return true;
            }
        }
        return false;
    }

};

int main() {
    Graph g;
    
    g.addEdge(1, 9, 1, false);
    g.addEdge(2, 1,  1);
    g.addEdge(2, 9, 1, false);
    g.addEdge(1, 3, 1, false);
    g.addEdge(3, 9,  1);
    g.addEdge(9, 10, 1, false);
    g.addEdge(3, 10, 1, false);

    g.removeEdge(2, 9, 1, false);

    cout << "\nAdjacency List of graph: \n";
    g.print();

    cout << "\nTotal no. of vertices are " << g.countVertices();
    
    cout << "\nTotal no. of edges are " << g.countEdges(false);

    cout << "\nEdge between u(2) and v(10) exists: " << (g.hasEdge(2, 10) ? "True" : "False") <<"\n";

    int startNode = g.adj.begin()->first;   
    g.bfs(startNode);

    g.dfs(startNode);

    g.dijkstra(startNode);

    cout << "Cyclic: " << (g.hasCycleUndirected() ? "True" : "False") << "\n";

}
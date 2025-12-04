#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <string>
#include <climits>
#include <algorithm>

using namespace std;

struct Vertex {
    string name;
    int distance;
    string previous;
    
    Vertex(string n, int d = INT_MAX, string p = "") : name(n), distance(d), previous(p) {}
};

struct CompareVertex {
    bool operator()(const Vertex& a, const Vertex& b) {
        return a.distance > b.distance;
    }
};

class Graph {
private:
    map<string, map<string, int>> adjacencyList;
    vector<string> vertices;
    
public:
    void addVertex(string vertex) {
        if (find(vertices.begin(), vertices.end(), vertex) == vertices.end()) {
            vertices.push_back(vertex);
        }
    }
    
    void addEdge(string vertex1, string vertex2, int weight) {
        adjacencyList[vertex1][vertex2] = weight;
        adjacencyList[vertex2][vertex1] = weight;
    }
    
    // Dijkstra
    vector<string> dijkstra(string start, string end) {
        map<string, int> distances;
        map<string, string> previous;
        priority_queue<Vertex, vector<Vertex>, CompareVertex> pq;
        
        for (const string& vertex : vertices) {
            distances[vertex] = INT_MAX;
            previous[vertex] = "";
        }
        
        distances[start] = 0;
        pq.push(Vertex(start, 0));
        
        while (!pq.empty()) {
            Vertex current = pq.top();
            pq.pop();
            
            if (current.name == end) {
                break;
            }
            
            if (current.distance > distances[current.name]) {
                continue;
            }
            
            for (const auto& neighbor : adjacencyList[current.name]) {
                string neighborName = neighbor.first;
                int edgeWeight = neighbor.second;
                
                int newDistance = current.distance + edgeWeight;
                
                if (newDistance < distances[neighborName]) {
                    distances[neighborName] = newDistance;
                    previous[neighborName] = current.name;
                    pq.push(Vertex(neighborName, newDistance));
                }
            }
        }
        
        vector<string> path;
        string current = end;
        
        if (distances[end] == INT_MAX) {
            return path; 
        }
        
        while (current != "") {
            path.insert(path.begin(), current);
            current = previous[current];
        }
        
        return path;
    }
    
    int getPathDistance(const vector<string>& path) {
        if (path.size() < 2) return 0;
        
        int totalDistance = 0;
        for (size_t i = 0; i < path.size() - 1; i++) {
            totalDistance += adjacencyList[path[i]][path[i + 1]];
        }
        return totalDistance;
    }
    
    void displayVertices() {
        cout << "Kota yang tersedia : \n";
        for (size_t i = 0; i < vertices.size(); i++) {
            cout << i + 1 << ". " << vertices[i] << endl;
        }
    }
    
    string getVertexByIndex(int index) {
        if (index >= 1 && index <= static_cast<int>(vertices.size())) {
            return vertices[index - 1];
        }
        return "";
    }
};

int main() {
    Graph graph;
    
    graph.addVertex("Medan");
    graph.addVertex("Tebing Tinggi");
    graph.addVertex("Brastagi");
    graph.addVertex("Pematangsiantar");
    graph.addVertex("Sidikalang");
    graph.addVertex("Parapat");
    
    graph.addEdge("Medan", "Tebing Tinggi", 70);
    graph.addEdge("Medan", "Brastagi", 60);
    graph.addEdge("Tebing Tinggi", "Pematangsiantar", 50);
    graph.addEdge("Brastagi", "Sidikalang", 90);
    graph.addEdge("Brastagi", "Pematangsiantar", 80);
    graph.addEdge("Pematangsiantar", "Parapat", 45);
    graph.addEdge("Pematangsiantar", "Sidikalang", 65);
    graph.addEdge("Sidikalang", "Parapat", 120);
    
    string start, end;
    int startChoice, endChoice;
    
    graph.displayVertices();
    
    cout << "Masukkan kota awal (1-6): ";
    cin >> startChoice;
    start = graph.getVertexByIndex(startChoice);
    
    cout << "Masukkan kota tujuan (1-6): ";
    cin >> endChoice;
    end = graph.getVertexByIndex(endChoice);
    
    if (start.empty() || end.empty()) {
        cout << "Mohon masukkan kota yang benar";
        return 1;
    }
    
    if (start == end) {
        cout << "Kota awal dan tujuan tidak bisa sama";
        return 1;
    }
    
    cout << "\n Mencari jalan terpendek antara kota " << start << " ke " << end;
    
    vector<string> path = graph.dijkstra(start, end);
    
    if (path.empty()) {
        cout << "Tidak ada jalan di antara " << start << " dan " << end;
    } else {
        int totalDistance = graph.getPathDistance(path);
        
        cout << "\n Jalan terpendek ditemukan:";
        cout << "\n Jalan : ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) {
                cout << " -> ";
            }
        }
        cout << "\n Total jarak : " << totalDistance << " km";
    }
    
    return 0;
}

#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int vertex;
    Node* next;
};

Node* createNode(int v) {
    Node* newNode = new Node();
    newNode->vertex = v;
    newNode->next = nullptr;
    return newNode;
}

class Graph {
    int vertices;
    Node** adjList;
    bool* visited;

public:
    Graph(int v) {
        vertices = v;
        adjList = new Node*[vertices];
        visited = new bool[vertices];

        for (int i = 0; i < vertices; i++) {
            adjList[i] = nullptr;
            visited[i] = false;
        }
    }

    // Undirected graph: add edge in both directions.
    void addEdge(int src, int dest) {
        Node* newNode = createNode(dest);
        newNode->next = adjList[src];
        adjList[src] = newNode;

        newNode = createNode(src);
        newNode->next = adjList[dest];
        adjList[dest] = newNode;
    }

    void resetVisited() {
        for (int i = 0; i < vertices; i++) {
            visited[i] = false;
        }
    }

    void DFS(int start) {
        visited[start] = true;
        cout << start << " ";

        Node* temp = adjList[start];
        while (temp != nullptr) {
            int neighbor = temp->vertex;
            if (!visited[neighbor]) {
                DFS(neighbor);
            }
            temp = temp->next;
        }
    }

    void BFS(int start) {
        resetVisited();

        queue<int> q;
        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();
            cout << current << " ";

            Node* temp = adjList[current];
            while (temp != nullptr) {
                int neighbor = temp->vertex;
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
                temp = temp->next;
            }
        }
    }

    void display() {
        for (int i = 0; i < vertices; i++) {
            cout << "Vertex " << i << ":";
            Node* temp = adjList[i];
            while (temp != nullptr) {
                cout << " -> " << temp->vertex;
                temp = temp->next;
            }
            cout << endl;
        }
    }

    ~Graph() {
        for (int i = 0; i < vertices; i++) {
            Node* current = adjList[i];
            while (current != nullptr) {
                Node* next = current->next;
                delete current;
                current = next;
            }
        }
        delete[] adjList;
        delete[] visited;
    }
};

int main() {
    Graph g(6);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 4);
    g.addEdge(3, 5);
    g.addEdge(4, 5);

    cout << "Adjacency List:" << endl;
    g.display();

    cout << "\nDFS starting from vertex 0: ";
    g.resetVisited();
    g.DFS(0);
    cout << endl;

    cout << "BFS starting from vertex 0: ";
    g.BFS(0);
    cout << endl;

    return 0;
}

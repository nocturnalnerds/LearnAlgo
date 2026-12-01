#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <fstream>

using ll = long long int;

struct Point {
    ll x, y, z;
};

struct Edge {
    ll distSq;
    int u, v;

    bool operator<(const Edge& other) const {
        return distSq < other.distSq;
    }
};

struct DSU {
    std::vector<int> parent;
    std::vector<int> size;

    DSU(int n) {
        parent.resize(n);
        size.resize(n, 1);
        for (int i = 0; i < n; ++i) parent[i] = i;
    }

    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }

    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (size[root_i] < size[root_j]) std::swap(root_i, root_j);
            parent[root_j] = root_i;
            size[root_i] += size[root_j];
            return true; // Connection was successfully made
        }
        return false; // Already in the same circuit
    }
};

int main() {
    std::vector<Point> points;
    std::ifstream file("input.txt");

    if (!file.is_open()) {
        std::cerr << "File failed to open\n";
        return 1;
    }

    ll x, y, z;
    char d;
    while (file >> x >> d >> y >> d >> z) {
        points.push_back({x, y, z});
    }

    int n = points.size();

    // Generate all pairs
    std::vector<Edge> edges;
    edges.reserve((ll)n * (n - 1) / 2);

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            ll dx = points[i].x - points[j].x;
            ll dy = points[i].y - points[j].y;
            ll dz = points[i].z - points[j].z;
            ll distSq = dx * dx + dy * dy + dz * dz;
            edges.push_back({distSq, i, j});
        }
    }

    // Sort edges by distance
    std::sort(edges.begin(), edges.end());

    DSU dsu(n);
    int numComponents = n;
    ll result = 0;

    for (const auto& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            numComponents--;
            if (numComponents == 1) {
                // Last connection needed to merge everything into 1 circuit
                result = points[edge.u].x * points[edge.v].x;
                std::cout << "Last connection between points: " 
                          << "(" << points[edge.u].x << "," << points[edge.u].y << "," << points[edge.u].z << ") and "
                          << "(" << points[edge.v].x << "," << points[edge.v].y << "," << points[edge.v].z << ")\n";
                std::cout << "Product of X coordinates: " << result << std::endl;
                break;
            }
        }
    }

    return 0;
}
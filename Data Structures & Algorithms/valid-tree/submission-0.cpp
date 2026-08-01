class Solution {
public:
    bool dfs(int node, int parent, vector<vector<int>>& graph,
             vector<bool>& visited) {

        visited[node] = true;

        for (int neighbor : graph[node]) {

            // Ignore the edge back to the parent
            if (neighbor == parent)
                continue;

            // Visited neighbor that's not the parent -> cycle
            if (visited[neighbor])
                return false;

            // Visit unvisited neighbor
            if (!dfs(neighbor, node, graph, visited))
                return false;
        }

        return true;
    }

    bool validTree(int n, vector<vector<int>>& edges) {

        // A tree with n nodes must have exactly n-1 edges
        if (edges.size() != n - 1)
            return false;

        vector<vector<int>> graph(n);

        // Build undirected graph
        for (auto &e : edges) {
            graph[e[0]].push_back(e[1]);
            graph[e[1]].push_back(e[0]);
        }

        vector<bool> visited(n, false);

        // Detect cycle
        if (!dfs(0, -1, graph, visited))
            return false;

        // Check if graph is connected
        for (bool v : visited) {
            if (!v)
                return false;
        }

        return true;
    }
};
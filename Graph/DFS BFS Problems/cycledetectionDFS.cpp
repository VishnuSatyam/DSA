/*
# Revision Notes: Detect Cycle in Undirected Graph (DFS)

## 💡 The Core Intuition

The core idea of DFS is going deep into a graph from node to node.
If during this journey you hit a node that is **already visited**, there are only two possibilities:

1. **It's the node you just came from (your Parent):** This is just a normal undirected edge going back. Not a cycle.
2. **It's NOT your Parent:** This means you've reached a previously visited node through a completely *different* path. **This guarantees a cycle!**

## ⚙️ The Algorithm

1. **Initialize:** Create a `visited` array to keep track of visited nodes (initially all `false`).
2. **Handle Multiple Components:** Because a graph can be disconnected, run a loop through all nodes (`0` to `V-1`). If a node `i` is not visited, call the DFS function on it.
3. **The DFS Function — `dfs(node, parent, visited, adj)`:**
* Immediately mark the current `node` as `visited`.
* Loop through all `adjacent` nodes of the current `node`:
* **Case A (Unvisited):** If `adjacent` is not visited, recursively call `dfs(adjacent, node, visited, adj)`.
* *(Note: We pass the current `node` as the new `parent`)*.
* If this recursive call returns `true`, pass the `true` up the chain (return `true` immediately).


* **Case B (Visited & Not Parent):** If `adjacent` IS visited AND `adjacent != parent`, a cycle is found! Return `true` [[11:04](https://www.youtube.com/watch?v=zQ3zgFypzX4&t=664)].




4. **End of DFS:** If the loop finishes checking all adjacent nodes and no cycle is found, return `false`.

## 💻 Mental Walkthrough / Pseudocode

dfs(node, parent):
    mark visited[node] = true
    
    for adj in adjList[node]:
        if not visited[adj]:
            if dfs(adj, current_node) == true:
                return true
        else if adj != parent:
            return true  // Cycle Detected!
            
    return false

```

## ⏱️ Complexity Breakdown

* **Time Complexity:** **O(N + 2E)** + O(N).
* `O(N + 2E)` is the standard time to traverse an undirected graph in DFS (visiting every node and checking all degrees). The extra `O(N)` comes from the outer `for` loop used to handle disconnected components [[17:36](https://www.youtube.com/watch?v=zQ3zgFypzX4&t=1056)].


* **Space Complexity:** **O(N)**
* **O(N)** for the Recursion Stack (in the worst-case scenario where the graph is a single long line, the depth of recursion will be N) [[17:11](https://www.youtube.com/watch?v=zQ3zgFypzX4&t=1031)].
* **O(N)** for the `visited` array.



## ⚠️ Pitfalls to Remember During Interviews

* **Don't forget disconnected components:** Always wrap your initial DFS call in a loop to check for unvisited nodes. A cycle might exist in an isolated chunk of the graph
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
  private:
    bool dfs(int node, int parent, vector<int> &vis, vector<int> adj[]) {
        vis[node] = 1; // Mark the current node as visited
        
        // Traverse all adjacent nodes
        for (auto adjacentNode : adj[node]) {
            // Case A: Unvisited adjacent node
            if (!vis[adjacentNode]) {
                if (dfs(adjacentNode, node, vis, adj) == true) {
                    return true;
                }
            }
            // Case B: Visited adjacent node that is NOT the parent
            else if (adjacentNode != parent) {
                return true; 
            }
        }
        return false;
    }
    
  public:
    // Function to detect cycle in an undirected graph.
    bool isCycle(int V, vector<int> adj[]) {
        vector<int> vis(V, 0); 
        
        // Loop through all nodes to handle disconnected components
        for (int i = 0; i < V; i++) {
            if (!vis[i]) {
                // Initial parent is -1 since the starting node has no parent
                if (dfs(i, -1, vis, adj)) return true; 
            }
        }
        return false;
    }
};
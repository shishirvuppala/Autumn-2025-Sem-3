# Problem: Number of Minimum Paths in a Weighted Graph

You are given a undirected weighted graph consisting of n vertices (numbered from 0 to n−1) and m edges.  
Each edge connects two vertices u and v with a positive integer weight w.

Your task is to find, for each vertex i, the number of distinct shortest paths from a given source vertex s to vertex i.


## What You Need to Do

You have to write a function:
----
vector<long long> find_num_min_paths(vector<vector<pair<int, int>>> &graph, int source);
----
that returns a vector v such that:

v[i] = number of minimum-weight (shortest) paths from source to vertex i.
v[source] = 1 (there is exactly one path from a vertex to itself).

Since the number of paths can be large, return all results modulo 1000000007 (1e9 + 7).


## Input Format

The first line contains three integers:

n m source

n → number of vertices (0 to n−1)  
m → number of edges  
source → the source vertex index

The next m lines each contain three integers:

u v w

u and v → vertices connected by the edge  
w → positive integer weight of the edge

Note: The graph is undirected, meaning each edge connects both ways (u → v and v → u).

## Output Format

Done by main driver code (No need to change it)

Output n integers separated by spaces —  
v[i] represents the number of shortest paths from the source vertex to vertex i, modulo 1000000007.

## Example

### Input

5 7 0
0 1 2
0 2 4
0 4 6
1 2 1
1 3 7
2 4 3
3 4 1

### Output

1 1 1 2 2

### Explanation

dist[0]=0, count[0]=1.

dist[1]=2 via 0→1 → count[1]=1.

dist[2]=3 via 0→1→2 → count[2]=1.

dist[4]=6 has two shortest paths: 0→4 and 0→1→2→4 → count[4]=2.

dist[3]=7 is reached via 4 (edge 4→3 weight 1). Since 4 has 2 shortest ways, count[3]=2.


## Implementation Notes

You are free to use any efficient data structure (e.g., arrays, sets, multiset, queues, etc.) to store and process nodes.

You may assume all edge weights are positive (so Dijkstra’s algorithm or similar logic applies).

Use long long for distance and count variables to avoid overflow.

If a node is not reachable from the source then mark the distance as 0.

Make sure to apply the modulo operation (% 1e9 + 7) whenever updating path counts.

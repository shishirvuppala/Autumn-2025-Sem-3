#!/usr/bin/env python3
import os
import random
from pathlib import Path
from collections import deque

# ==============================
# CONFIGURATION
# ==============================
TESTS_FOLDER = "tests"
START_INDEX = 3

SMALL_RANGE = (50, 100)
MEDIUM_RANGE = (900, 1000)
LARGE_RANGE = (9000, 10000)

SEED = 1234

# Average degree ranges
SPARSE_ADEG = (2, 5)    # sparse graph average degree
MED_ADEG = (10, 50)     # medium connectivity
DENSE_ADEG = (0.5, 0.9) # dense: fraction of maximum edges

random.seed(SEED)

# ==============================
# HELPER FUNCTIONS
# ==============================

def generate_graph(V, avg_deg_min, avg_deg_max, dense=False):
    edges = set()
    if dense:
        max_edges = V*(V-1)//2
        fraction = random.uniform(avg_deg_min, avg_deg_max)
        num_edges = int(max_edges * fraction)
    else:
        avg_deg = random.randint(avg_deg_min, avg_deg_max)
        num_edges = V * avg_deg // 2

    while len(edges) < num_edges:
        u, v = random.randint(0, V-1), random.randint(0, V-1)
        if u != v:
            edges.add(tuple(sorted((u,v))))
    return V, list(edges)

def bfs_adj_list(V, edges, src):
    adj = [[] for _ in range(V)]
    
    for u, v in edges:
        adj[u].append(v)
        adj[v].append(u)
    
    visited = [False]*V
    order = []
    q = deque()
    visited[src] = True
    q.append(src)
    
    while q:
        u = q.popleft()
        order.append(u)
        for v in adj[u]:
            if not visited[v]:
                visited[v] = True
                q.append(v)
    return order

def bfs_adj_matrix(V, edges, src):
    mat = [[0]*V for _ in range(V)]
    for u,v in edges:
        mat[u][v] = 1
        mat[v][u] = 1
    visited = [False]*V
    order = []
    q = deque()
    visited[src] = True
    q.append(src)
    while q:
        u = q.popleft()
        order.append(u)
        for v in range(V):
            if mat[u][v] and not visited[v]:
                visited[v] = True
                q.append(v)
    return order

def has_edge_set(edges_set, u, v):
    return (min(u,v), max(u,v)) in edges_set

def write_test(V, edges, src, queries, index):
    folder = Path(TESTS_FOLDER)/f"test{index}"
    folder.mkdir(parents=True, exist_ok=True)
    
    # --- Input ---
    input_file = folder/"input.txt"
    with open(input_file, 'w') as f:
        f.write(f"{V}\n")
        f.write(f"{len(edges)}\n")
        for u,v in edges:
            f.write(f"{u+1} {v+1}\n")
        f.write(f"{src+1}\n")
        f.write(f"{len(queries)}\n")
        for u,v in queries:
            f.write(f"{u+1} {v+1}\n")
    
    # --- Output ---
    edges_set = set((min(u,v), max(u,v)) for u,v in edges)
    order_list = bfs_adj_list(V, edges, src)
    order_matrix = bfs_adj_matrix(V, edges, src)
    
    output_file = folder/"output.txt"
    with open(output_file, 'w') as f:
        f.write(" ".join(str(x+1) for x in order_list) + "\n")
        f.write(" ".join(str(x+1) for x in order_matrix) + "\n")
        for u,v in queries:
            f.write("yes\n" if has_edge_set(edges_set,u,v) else "no\n")

# ==============================
# MAIN LOOP
# ==============================
index = START_INDEX
for size_name, vrange in [('small', SMALL_RANGE), ('medium', MEDIUM_RANGE), ('large', LARGE_RANGE)]:
    V_min, V_max = vrange
    V = random.randint(V_min, V_max)
    
    # Sparse graph
    edges = generate_graph(V, SPARSE_ADEG[0], SPARSE_ADEG[1], dense=False)[1]
    src = random.randint(0, V-1)
    queries = [(random.randint(0,V-1), random.randint(0,V-1)) for _ in range(5)]
    write_test(V, edges, src, queries, index)
    print(f"Generated test{index} ({size_name} graph, sparse)")
    index += 1
    
    # Medium connectivity
    edges = generate_graph(V, MED_ADEG[0], MED_ADEG[1])[1]
    src = random.randint(0, V-1)
    queries = [(random.randint(0,V-1), random.randint(0,V-1)) for _ in range(5)]
    write_test(V, edges, src, queries, index)
    print(f"Generated test{index} ({size_name} graph, medium connectivity)")
    index += 1
    
    # Dense graph — only for small and medium
    if size_name != 'large':
        edges = generate_graph(V, DENSE_ADEG[0], DENSE_ADEG[1], dense=True)[1]
        src = random.randint(0, V-1)
        queries = [(random.randint(0,V-1), random.randint(0,V-1)) for _ in range(5)]
        write_test(V, edges, src, queries, index)
        print(f"Generated test{index} ({size_name} graph, dense)")
        index += 1

print("All testcases generated successfully!")



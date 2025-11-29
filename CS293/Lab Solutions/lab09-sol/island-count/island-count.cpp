#include "island-count.h"
// here T1 is a matrix (2D vector of int) and T2 is a matrix (2D vector of bool)

// validate
// check the indices and additional conditions after which you would use dfs
template <typename T1, typename T2> bool DFS::validate(T1& M, unsigned i, unsigned j, T2& v) {
    return (i >= 0 && i < M.size()) && (j >= 0 && j < M[0].size()) && (M[i][j] && !v[i][j]);
}

// dfs
// modify the data structure (matrix M and/or v) as needed
// you can solve this without modifying M
// use the row and col vectors to access neighbors of (i,j)
// validate the neighbour before you use dfs
template <typename T1, typename T2> void DFS::dfs(T1& M, unsigned i, unsigned j, T2& v) {
    v[i][j] = true;
    for (unsigned k = 0; k < 8; k++) {
        if (validate(M,i + row[k],j + col[k],v)) {
            dfs(M, i + row[k], j + col[k], v);
        }
    }
}


// count islands
int countIslands(std::vector<std::vector<int>> M) {
    // visited matrix
	std::vector<std::vector<bool>> visited(M.size(),std::vector<bool>(M[0].size(),0));
    for (unsigned i = 0; i < M.size(); i++) {
        for (unsigned j = 0; j < M[0].size(); j++) {
            visited[i][j] = false;
        }
    }
    int count = 0;
	for (unsigned i = 0; i < M.size(); ++i) {
		for (unsigned j = 0; j < M[0].size(); ++j) {
			if (M[i][j] && !visited[i][j]) {
                // unvisited island
                DFS D;
                // here both T1 and T2 are matrices
                D.dfs(M, i, j, visited);
                // island visited
				++count;
			}
        }
    }
	return count;
}

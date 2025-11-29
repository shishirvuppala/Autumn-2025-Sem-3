#include "compare.h"

using namespace std;


GraphA::GraphA(int V) : V(V), adj(V) {}

void GraphA::addEdge(int u, int v) 
{
    	adj[u].push_back(v);
    	adj[v].push_back(u);
}

void GraphA::bfs(int src, vector<int>& order) const 
{
    	order.clear();
    	order.reserve(V); //reserves memory so that no time is wasted on allocations and hence we get more accurate results for bfs
    	
    	vector<bool> visited(V, false);
    	queue<int> q;
    	visited[src] = true;
    	q.push(src);
    	
    	while (!q.empty()) 
    	{
        	int u = q.front(); q.pop();
        	order.push_back(u);
        	
        	for (int v : adj[u]) 
        	{
            		if (!visited[v]) 
            		{
                		visited[v] = true;
                		q.push(v);
            		}
        	}
    	}
}

bool GraphA::hasEdge(int u, int v) const 
{
    	for (int nei : adj[u]) 
    	{
        	if (nei == v)
        	{
        		return true;
    		}
    	}
    
    return false;
}

////////////////////////////////////////////////////////////////////////////////////

GraphM::GraphM(int V) : V(V), mat(V, vector<bool>(V, 0)) {}

void GraphM::addEdge(int u, int v) 
{
	mat[u][v] = 1;
    	mat[v][u] = 1;
}

void GraphM::bfs(int src, vector<int>& order) const 
{
    	order.clear();
    	order.reserve(V); //reserves memory so that no time is wasted on allocations and hence we get more accurate results for bfs
    	
    	vector<bool> visited(V, false);
    	queue<int> q;
    	visited[src] = true;
    	q.push(src);
    	
    	while (!q.empty()) 
    	{
        	int u = q.front(); q.pop();
        	order.push_back(u);
        
        	for (int v = 0; v < V; v++) 
        	{
            		if (mat[u][v] && !visited[v]) 
            		{
                		visited[v] = true;
                		q.push(v);
            		}
        	}
    	}
}

bool GraphM::hasEdge(int u, int v) const 
{
    return mat[u][v] == 1;
}


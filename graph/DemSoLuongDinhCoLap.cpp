#include <iostream>
#include <vector>

using namespace std;

struct Graph{
    int V;
    int E;
    vector<vector<int>> adj;
};

void CreateGraph(Graph &g, int v)
{
    g.V = v;
    g.E = 0;
    g.adj.assign(v, vector<int>());
}

void AddEdge(Graph &g, int u, int w)
{
    g.adj[u].push_back(w);
    g.adj[w].push_back(u);
    g.E++;
}

int DemSoDinhCoLap(const Graph &g)
{
    int count = 0;
    for(int i = 0; i < g.V; i++)
    {
        if(g.adj[i].size() == 0)
            count++;
    }
    return count;
}

int main()
{
    int v, e;
    cin >> v >> e;
    Graph g;
    CreateGraph(g, v);
    for(int i = 0; i < e; i++)
    {
        int u, w;
        cin >> u >> w;
        AddEdge(g, u, w);
    }
    cout << DemSoDinhCoLap(g);
    return 0;
}
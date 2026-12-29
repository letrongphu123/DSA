#include <iostream>
#include <vector>

using namespace std;

struct GRAPH{
    int V;
    int E;
    vector<vector<int>> adj;
};

void CreateGraph(GRAPH &g, int v)
{
    g.V = v;
    g.E = 0;
    g.adj.assign(v, vector<int>());
}

void AddEdge(GRAPH &g, int u, int w)
{
    g.adj[u].push_back(w);
    g.adj[w].push_back(u);
    g.E++;
}

void DFS(int p, const GRAPH &g, vector<bool> &visited)
{
    //danh dau diem hien tai la da duyet
    visited[p] = true;

    //duyet qua cac dinh ke cua diem hien tai
    for(auto next : g.adj[p])
    {
        //neu dinh do chua duoc duyet thi tiep tuc duyet cac dinh ke cua dinh do
        if(!visited[next])
            DFS(next, g, visited);
    }
}

int DemSoThanhPhanLienThong(const GRAPH &g)
{
    vector<bool> visited(g.V, false);
    int count = 0;

    for(int i = 0; i < g.V; i++)
    {
        if(!visited[i])
        {
            count++;
            DFS(i, g, visited);
        }
    }
    return count;
}

int main()
{
    int v, e;
    cin >> v >> e;
    GRAPH g;
    CreateGraph(g, v);
    for(int i = 0; i < e; i++)
    {
        int u, w;
        cin >> u >> w;
        AddEdge(g, u, w);
    }
    cout << DemSoThanhPhanLienThong(g);
    return 0;
}
#include <iostream>
#include <vector>
#include <map>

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

bool KiemTraCoDuongDi(int p, const Graph &g, int x, vector<bool> &visited)
{
    if(g.V == 0)
        return false;
    
    vector<int> v;
    v.push_back(p);
    visited[p] = true;

    while(!v.empty())
    {
        int a = v.front();
        v.erase(v.begin());

        if(a == x)
            return true;

        for(auto next : g.adj[a])
        if(!visited[next])
        {
            visited[next] = true;
            v.push_back(next);
        }
    }
    return false;
}

int main()
{
    int v, e;
    cin >> v >> e;
    Graph g;
    CreateGraph(g, v);
    map<int, int> kq;
    for(int i = 0; i < e; i++)
    {
        int u, w;
        cin >> u >> w;
        AddEdge(g, u, w);
    }

    for(int i = 1; i < v; i ++)
    {
        vector<bool> visited(v, 0);
        if(KiemTraCoDuongDi(i, g, 0, visited))
            kq.insert({i, 0});
    }
    
    if(kq.size() == 0)
        cout << "KHONG";
    else
        for(auto k : kq)
            cout <<  k.first << " ";
    return 0;
}
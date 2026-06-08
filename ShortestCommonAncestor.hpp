#pragma once
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;

class Digraph {
    std::vector<vector<int>> _adj;
    std::vector<int> _indegree;
    std::vector<int> _outdegree;
    int _E;

public:
    Digraph(int n) : _adj(n), _indegree(n), _outdegree(n), _E{0} {}


    int V() const {
        return _adj.size();
    }
    
    int E() const {
        return _E;
    }

    void addEdge(int v, int w) {
        validateVertex(v);
        validateVertex(w);
        _adj[v].push_back(w);
        _outdegree[v]++;
        _indegree[w]++;
        _E++;
    }

    const vector<int>& adj(int v) const {
        validateVertex(v);
        return _adj[v];
    }

    int indegree(int v) const {
        validateVertex(v);
        return _indegree[v];
    }

    int outdegree(int v) const {
        validateVertex(v);
        return _outdegree[v];
    }
    bool rooted()const{
        int r = 0;
        for(int i =0; i<V(); i++){
            if(outdegree(i)==0)r++;
            if(r>1)return false;
        }
        return r ==1;
    }

private:
    void validateVertex(int v) const {
        if (v < 0 || v >= V())
            throw invalid_argument("vertex " + std::to_string(v) + " is not between 0 and " + std::to_string((V()-1)));
    }

};
class ddfs {
private:
    vector<int> state;     
    vector<int> parent;   
    vector<int> edgeTo;    
    bool hasCycle;        
    int source;             
    vector<int> recursionStack; 

public:
    ddfs(const Digraph &G, int _s) 
        : state(G.V(), 0), 
          parent(G.V(), -1), 
          edgeTo(G.V(), -1), 
          hasCycle(false), 
          source(_s) {
        recursionStack.clear();
        dfs(G, _s);
    }

    bool isReachable(int v) const {
        return state[v] == 2;
    }

    vector<int> pathTo(int v) {
        vector<int> path;
        if (!isReachable(v)) return path;
        
        for (int x = v; x != -1; x = parent[x]) {
            path.push_back(x);
        }
        reverse(path.begin(), path.end());
        return path;
    }

    bool cycle() const {
        return hasCycle;
    }

    void printCyclePath(int cycleVertex) {
        cout << "Cycle detected at vertex: " << cycleVertex << endl;
        cout << "Cycle path: ";
        
    
        for (size_t i = 0; i < recursionStack.size(); ++i) {
            cout << recursionStack[i];
            if (i < recursionStack.size() - 1) {
                cout << " -> ";
            }
        }
        cout << " -> " << cycleVertex << endl;
    }

private:
    void dfs(const Digraph &G, int v) {
        state[v] = 1;         
        recursionStack.push_back(v);  
        
        for (int w : G.adj(v)) {
            if (state[w] == 0) {      
                parent[w] = v;
                dfs(G, w);
                if (hasCycle) return;   
            }
            else if (state[w] == 1) {    
                hasCycle = true;
                printCyclePath(w);      
                return;
            }
        }
        
        state[v] = 2;               
        recursionStack.pop_back(); 
    }
};

class ShortestCommonAncestor { 
    Digraph g;

    unordered_map<int,int> getAncestors(int v) const {
        unordered_map<int,int> dist;
        queue<int> q;
        dist[v] = 0;
        q.push(v);

        while (!q.empty()) {
            int x = q.front(); q.pop();
            int d = dist[x];
            for (int y : g.adj(x)) {
                if (!dist.count(y) || d + 1 < dist[y]) {
                    dist[y] = d + 1;
                    q.push(y);
                }
            }
        }
        return dist;
    }
public: 
    // Constructor takes a rooted DAG 
    ShortestCommonAncestor(const Digraph& G):g(G){
        ddfs dfsg(G,0);
        if(dfsg.cycle())throw invalid_argument("graph has cycle");
        if(!G.rooted())throw invalid_argument("graph not rooted");
    } 
 
    // length of shortest ancestral path between v and w 
    int length(int v, int w) const {
        if (v < 0 || v >= g.V() || w < 0 || w >= g.V()) throw invalid_argument("Vertex out of range");

        unordered_map<int,int>ancv = getAncestors(v);
        unordered_map<int,int>ancw = getAncestors(w);
        int dist = -1;
        for (auto &[key, dv] : ancv) {
            if (ancw.count(key)) {
                int total = dv + ancw[key];
                if (dist == -1 || total < dist) dist = total;
            }
        }
        return dist;
    }
    // a shortest common ancestor of v and w 
    int ancestor(int v, int w) const {
        if (v < 0 || v >= g.V() || w < 0 || w >= g.V()) throw invalid_argument("Vertex out of range");

        unordered_map<int,int>ancv = getAncestors(v);
        unordered_map<int,int>ancw= getAncestors(w);
        int dist = -1;
        int a= -1;
        for (auto &[key, dv] : ancv) {
            if (ancw.count(key)) {
                int total = dv + ancw[key];
                if (dist == -1 || total < dist) {
                    dist = total;
                    a = key;
                }
            }
        }
        return a;
    }

       // length of shortest ancestral path between subsets A and B 
    int lengthSubset(const std::vector<int>& subsetA, const std::vector<int>& subsetB) const {
        if(subsetA.size()==0||subsetB.size()==0) throw invalid_argument("empty subset");
        int l = -1;
        for (int x : subsetA) {
            if(x>g.V()|| x <0)throw invalid_argument("vertex out of bounds");
            for (int y : subsetB) {
                if(y>g.V()||y<0)throw invalid_argument("vertex out of bounds");
                int temp = length(x, y);
                if (temp >= 0 && (l == -1 || temp < l))
                    l = temp;
            }
        }
        return l;
    }
    // a shortest common ancestor of subsets A and B 
    int ancestorSubset(const std::vector<int>& subsetA, const std::vector<int>& subsetB) const {
        if(subsetA.size()==0||subsetB.size()==0) throw invalid_argument("empty subset");
        int dist = -1;
        int a = -1;
        for (int x : subsetA) {
            if(x>g.V()||x<0)throw invalid_argument("vertex out of bounds");
            for (int y : subsetB) {
                if(y>g.V()||y<0)throw invalid_argument("vertex out of bounds");
                int temp = length(x, y);
                if (temp >= 0 && (dist == -1 || temp < dist)) {
                    dist = temp;
                    a = ancestor(x, y);
                }
            }
        }
        return a;
    }
};
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include "wordnet.hpp"
#include <cstdlib>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "not enough arguments";
        return 1;
    }

    int n = atoi(argv[1]); 
    int m = atoi(argv[2]); 

    srand(time(0));

    vector<int> pathsA(n), pathsB(n);
    for (int i = 0; i < n; i++) pathsA[i] = rand() % m + 1;
    for (int i = 0; i < n; i++) pathsB[i] = rand() % m + 1;

    int SA = 0, SB = 0;
    for (int x : pathsA) SA += x;
    for (int x : pathsB) SB += x;
    int V = SA + SB + 1; 

    Digraph G(V);

    vector<int> subsetA;
    vector<int> subsetB;
    int next = 1; 

   auto addPath = [&](int len, vector<int>& subset) {
    int top    = next;            
    int bottom = next + len - 1; 

    if (bottom >= V) {
        cerr << "Error: path exceeds allocated vertices!\n";
        exit(1);
    }

    for (int v = top; v < bottom; v++)
        G.addEdge(v + 1, v);   

    G.addEdge(top, 0);

    subset.push_back(bottom);

    next+= len;
};

    for (int i = 0; i < n; i++) addPath(pathsA[i], subsetA);
    for (int i = 0; i < n; i++) addPath(pathsB[i], subsetB);



    ShortestCommonAncestor sca(G);

    int result = sca.lengthSubset(subsetA, subsetB);

    int expected = *min_element(pathsA.begin(), pathsA.end()) +*min_element(pathsB.begin(), pathsB.end());

    if (result != expected) cout << "Error! Got " << result << " expected " << expected << endl;
    else cout << "OK!" << endl;

    return 0;
}

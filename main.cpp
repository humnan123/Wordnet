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
#include "Outcast.hpp"
#include <cstdlib>
using namespace std;

    
int main(int argc, char* argv[]) {
    if (argc < 3) {
         cerr << "not enough arguments";
        return 1;
    }
    string s= argv[1];
    string h= argv[2];
  WordNet wn(s,h);
  Outcast oc(wn);

  cout<<"is AND_circuit in it? "<<wn.isNoun("AND_circuit")<<endl;
  cout<<"sca? "<<wn.sca("circuit","gate")<<endl;
  cout<<"distance? "<<wn.distance("circuit","gate")<<endl;

  vector<string> test = {"cat","dog","animal","mammal","vehicle","car","tree","plant","person","student","teacher","building","city","computer","keyboard","food","fruit","apple","tool","hammer"};
    cout<<"check outcast : "<<oc.outcast(test);
  
  return 0;
}
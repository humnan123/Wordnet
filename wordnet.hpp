#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include "ShortestCommonAncestor.hpp"
using namespace std;

class WordNet { 
    vector<string>synstring;
    unordered_map<string, vector<int>>synmap;
    Digraph G;
    ShortestCommonAncestor* scaobj;
    unordered_set<string>n;


string splitset(const string& line) {
    size_t comma = line.find(',');
    if (comma == string::npos) return "";
    size_t next = line.find(',', comma + 1);
    if (next == string::npos) next = line.size();
    return line.substr(comma + 1, next - comma - 1);
}
void splitnoun(const string line, int i) {
    string word="";
    for (char c : line) {
        if (c == ' ') {
            synmap[word].push_back(i);
            word="";
        } else {
            word+=c;
        }
        if (!word.empty())synmap[word].push_back(i);
    }
}
vector<int> splithyp(string line){
    vector<int>res;
    string x="";
     for (char c : line) {
        if (c == ',') {
            res.push_back(stoi(x));
            x="";
        } else {
            x+=c;
        }
    }
    if (!x.empty()) res.push_back(stoi(x));
    return res;

}
int makeset(const std::string& synsetsFile){
                if(synsetsFile=="")throw invalid_argument("file name not present");
                ifstream syn(synsetsFile);
                if(!syn.is_open())throw invalid_argument("synsets file not opened");
                int v=0;
                string sline;
                while(getline(syn,sline)){
                    string setline=splitset(sline);
                    synstring.push_back(setline);
                    splitnoun(setline, v);
                    v++;
                }
                return v;
}
public:

    // Constructor takes two input file names (synsets and hypernyms) 
    WordNet(const std::string& synsetsFile, const std::string& hypernymsFile):G(makeset(synsetsFile)){
                if(hypernymsFile=="")throw invalid_argument("file name not present");
                ifstream hyp(hypernymsFile);
                if(!hyp.is_open())throw invalid_argument("hypernyms file not opened");
                string line;
                while(getline(hyp,line)){
                    vector<int>x=splithyp(line);
                    for(int i =1; i<x.size();i++){
                        if (x.size() < 2) continue;
                        G.addEdge(x[0], x[i]);
                    }
                }
                scaobj = new ShortestCommonAncestor(G);
                auto it = synmap.begin();
                while(it!=synmap.end()){n.insert(it->first); it++;}
            }

 
    // returns all WordNet nouns 
    const std::unordered_set<std::string>& nouns() const{
        return n;    
    }
 
    // is the word a WordNet noun? 
    bool isNoun(const std::string& word) const{
        return synmap.find(word)!=synmap.end();
    } 
 
    // a synset (i.e., the synonym set) that is a shortest common ancestor of noun1 and noun2 
    std::string sca(const std::string& noun1, const std::string& noun2) const{
        if(!isNoun(noun1)||!isNoun(noun2))throw invalid_argument("not a noun");
        vector<int>v = synmap.at(noun1);
        vector<int>w = synmap.at(noun2);
        int val =scaobj->ancestorSubset(v,w);
        return synstring[val];
    }
 
    // distance between noun1 and noun2 
    int distance(const std::string& noun1, const std::string& noun2) const{
        if(!isNoun(noun1)||!isNoun(noun2))throw invalid_argument("not a noun");
        vector<int>v = synmap.at(noun1);
        vector<int>w = synmap.at(noun2);
        return scaobj->lengthSubset(v,w);
    }
    const Digraph& getgraph(){
        return G;
    }

}; 
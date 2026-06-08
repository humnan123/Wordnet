#pragma once
#include <stdexcept>
#include <iostream>
#include <fstream>
#include "wordnet.hpp"
using namespace std;

class Outcast {
    WordNet wordnet;

public:
// Constructor takes a WordNet object 
    Outcast(const WordNet& wn) : wordnet(wn) {}

    // given a vector of WordNet nouns, return the outcast (least related noun) 
    string outcast(const vector<string>& nouns) const {
        vector<int> dists(nouns.size(), 0);
        int max = 0;

        for (double i = 0; i < nouns.size(); ++i) {
            for (double j = 0; j < nouns.size(); ++j) {
                dists[i] += wordnet.distance(nouns[i], nouns[j]);
            }
            if (dists[i] > dists[max]) {
                max = i;
            }
        }
        return nouns[max];
    }
};

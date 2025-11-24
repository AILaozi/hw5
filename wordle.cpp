#ifndef RECCHECK
// For debugging
#include <iostream>
// For std::remove
#include <algorithm> 
#include <map>
#include <set>
#endif

#include "wordle.h"
#include "dict-eng.h"
using namespace std;


// Add prototypes of helper functions here
void wordleHelper (const std::string& in, const std::string& floating, int idx, std::string& curr, std::set<std::string>& results) {

    if (idx == in.size()) {
        if (floating.empty()) {
            results.insert(curr);
        }
        return;
    }

    if (in[idx] != '-') {
        curr.push_back(in[idx]);
        wordleHelper(in, floating, idx + 1, curr, results);
        curr.pop_back();
        return;
    }
    else {
        for (int i = 0; i < floating.size(); i++) {
            std::string temp = floating;
            char currChar = temp[i];
            temp.erase(temp.begin() + i);

            curr.push_back(currChar);
            wordleHelper(in, temp, idx + 1, curr, results);
            curr.pop_back();
        }
    }

    int num = 0;
    for (int i = idx; i < in.size(); i++) {
        if (in[i] == '-') {
            num += 1;
        }
    }

    if (num > floating.size()) {
        for (char i = 'a'; i <= 'z'; i++) {
            curr.push_back(i);
            wordleHelper(in, floating, idx + 1, curr, results);
            curr.pop_back();
        }
    }
    
}


// Definition of primary wordle function
std::set<std::string> wordle(
    const std::string& in,
    const std::string& floating,
    const std::set<std::string>& dict)
{
    // Add your code here
    std::string curr;
    std::set<std::string> results;
    std::set<std::string> finalResults;

    wordleHelper(in, floating, 0, curr, results);

    for (std::set<std::string>::iterator it = results.begin(); it != results.end(); ++it) {
        if (dict.find(*it) != dict.end()) {
            finalResults.insert(*it);
        }
    }

    return finalResults;

}

// Define any helper functions here

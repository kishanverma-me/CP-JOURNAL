#include "problem.h"
#include <iostream>
#include<string>
#include<vector>
using namespace std;

class Database{
    vector<Problem> problems;
    Database();
    void addProblem(const Problem& p);
    
};
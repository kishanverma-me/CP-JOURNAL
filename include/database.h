#pragma once
#include "problem.h"
#include <algorithm>
#include <iostream>
#include<string>
#include<vector>
#include <unordered_map>

using namespace std;
size_t getindex(int rating){
    return (rating-800)/100;
}
bool isvalid(int rating){
    return (rating>=800 && rating<=3700);
}
class Database{
    unordered_map<string ,Problem> problemmap;
    vector<vector<string>> ratingmap = vector<vector<string>>(30);

    public : 
    Database()=default;
    bool add(Problem& p){
        if(!isvalid(p.getrating())){
            return 0;
        }
        if(problemmap.find(p.getid()) != problemmap.end()){
            return 0;
        }
        problemmap[p.getid()]=p;
        ratingmap[getindex(p.getrating())].push_back(p.getid());
        return 1;
    }
    bool del(string problem_code){
        if(problemmap.find(problem_code)==problemmap.end()){
            return 0;
        }
        Problem p = problemmap[problem_code];
        problemmap.erase(problem_code);
        size_t index = getindex(p.getrating());
        auto& vec = ratingmap[index];
        vec.erase(remove(vec.begin(), vec.end(), problem_code), vec.end());
        return 1;
    }
    vector<string> getbyratingrange(int low,int high){
        vector<string> result;
        if(low>high || high<800 || low>3700){
            return {};
        }
        low=((low+99)/100) * 100;
        high=((high)/100) * 100;

        low=max(800,low);high=min(3700,high);
        if(!isvalid(low) || !isvalid(high)){
            return {};
        }
        for(int i=low;i<=high;i+=100){
            size_t index=getindex(i);
            for(auto& c:ratingmap[index]){
                result.push_back(c);
            }
        }
        return result;
    }
    Problem* getbyid(string problem_code){
        if(problemmap.find(problem_code)==problemmap.end()){
            return {};
        }
        return &problemmap[problem_code];
    }
    unordered_map<string, Problem> getall(){
        return problemmap;
    }
};
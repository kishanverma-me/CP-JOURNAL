#pragma once
#include <string>
#include <vector>
using namespace std; 

class Problem {
    private:
	int rating = 0;
	string problem_code;
	int id;
	int time_taken_minutes = 0;
	vector<string> tags;
	bool self_solved = false;
	string extra_notes;
    string date;

    public:
    Problem() = default;
    Problem(string problem_code, int rating,int timetaken,bool self) {
        this->problem_code=problem_code;
        this->self_solved=self;
        this->time_taken_minutes=timetaken;
        this->rating=rating;
    }
    int getrating() const {
        return this->rating;
    }
    string getid() const {
        return this->problem_code;
    }
    int gettime() const {
        return this->time_taken_minutes;
    }
    bool isselfsolved() const {
        return this->self_solved;
    }
    const vector<string>& gettags() const {
        return this->tags;
    }
    string getnotes() const {
        return this->extra_notes;
    }
    string getdate() const {
        return this->date;
    }
    void setdate(string s){
        this->date=s;        
    }
    void addtag(string tag){
        this->tags.push_back(tag);
    }
    void addnotes(string notes){
        this->extra_notes=notes;
    }
    bool isvalidrating(int rating){
        return (rating>=800 && rating<=3500);
    }
    
};
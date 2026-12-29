#include<iostream>
#include "problem.h"
using namespace std;

int problemcount=0;

void add(){
    cout<<"Enter Problem code, rating, time taken, self solved(1/0) :\n";
        string problem_code;
        int rating;
        int timetaken;
        bool self;
        cin>>problem_code;
        cin>>rating;
        cin>>timetaken;
        cin>>self;
        Problem p(problem_code,rating,timetaken,self);
        cout << "Tags : ";
        int t;cin>>t;
        while(t--){
            string tg;cin>>tg;
            p.addtag(tg);
        }
        cout<<"Enter Notes : ";
        string notes;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, notes);
        p.addnotes(notes);
        problemcount++;
}
int main(){
    while(1){
    cout<<"> ";
    string input;
    cin>>input;
    if(input=="add"){
        add();
    }else if(input=="exit"){
        return 0;
    }else if(input=="list"){
        cout<<"Total Problems Solved : "<<problemcount << "\n";
    }else{
        cout<<"Invalid Command\n";
    }
}
}
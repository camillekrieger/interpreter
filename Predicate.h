#pragma once
#include <vector>
#include "Parameter.h"
using namespace std;

class Predicate {
    // schemes, facts, queries
public:
    Predicate(const string name, const vector<Parameter> parameters) : name(name), parameters(parameters) { }
    Predicate(){}

    string name;
    vector<Parameter> parameters;

    string getName(){
        return name;
    }

    vector<Parameter> getParameters(){
        return parameters;
    }

    string toString(){
        string predStr;
        predStr += name;
        predStr += "(";
        int paramlength = parameters.size();
        for (auto it = parameters.begin(); it != parameters.end(); it++){
            Parameter p = *it;
            string paramObj = p.toString();
            predStr += paramObj;
            if (paramlength > 1){
                predStr += ",";
                paramlength--;
            }
        }
        predStr += ")";
        return predStr;
    }
    // function to return a string of the predicate
private: 
    
};
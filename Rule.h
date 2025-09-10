#pragma once
#include <vector>
#include "Predicate.h"
using namespace std;

class Rule {
    // head predicate and list of predicates
public:
    Rule(){}
    Rule(const Predicate headPred, vector<Predicate> rules) : headPred(headPred), rules(rules) { }
    
    Predicate headPred;
    vector<Predicate> rules;

    vector<Predicate> getRuleVector(){
        return rules;
    }

    Predicate getHead(){
        return headPred;
    }

    void addBodyPredicate(Predicate pred){
        rules.push_back(pred);
    }

    string toString(){
        //returns string of rule
        string rStr;
        rStr += headPred.toString();
        rStr += " :- ";
        int rulelength = rules.size();
        for (auto it = rules.begin(); it != rules.end(); it++){
            Predicate p = *it;
            string predObj = p.toString();
            rStr += predObj;
            if (rulelength > 1){
                rStr += ",";
                rulelength--;
            }
        }
        return rStr;
    }

private:
};
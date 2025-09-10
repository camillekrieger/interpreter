#pragma once
#include <vector>
#include "Tokens.h"
#include "Predicate.h"
#include "Rule.h"
using namespace std;

class DatalogProgram {
public:
    DatalogProgram(){}

    void addScheme(Predicate item){
        schemeList.push_back(item);
    }

    void addFact(Predicate item){
        factList.push_back(item);
    }

    void addRule(Rule item){
        ruleList.push_back(item);
    }

    void addQuery(Predicate item){
        queryList.push_back(item);
    }

    vector<Predicate> getScheme(){
        return schemeList;
    }

    vector<Predicate> getFacts(){
        return factList;
    }

    vector<Predicate> getQueries(){
        return queryList;
    }

    vector<Rule> getRules(){
        return ruleList;
    }

    void toString(){
        int lengthSchemes = schemeList.size();
        cout << "Schemes(" << lengthSchemes << "):" << endl;
        string schemeStr;
        for (auto it = schemeList.begin(); it != schemeList.end(); it++){
            schemeStr += "  ";
            Predicate t = *it;
            string schemeObj = t.toString();
            schemeStr += schemeObj;
            schemeStr += "\n";
        }
        cout << schemeStr;
        int lengthFacts = factList.size();
        cout << "Facts(" << lengthFacts << "):" << endl;
        if (lengthFacts > 0){
            string factStr;
            for (auto it = factList.begin(); it != factList.end(); it++){
                factStr += "  ";
                Predicate f = *it;
                string schemeObj = f.toString();
                factStr += schemeObj;
                factStr += ".";
                factStr += "\n";
            }
            cout << factStr;
        }
        int lengthRules = ruleList.size();
        cout << "Rules(" << lengthRules << "):" << endl;
        if (lengthRules > 0){
            string ruleStr;
            for (auto it = ruleList.begin(); it != ruleList.end(); it++){
                ruleStr += "  ";
                Rule r = *it;
                string schemeObj = r.toString();
                ruleStr += schemeObj;
                ruleStr += ".";
                ruleStr += "\n";
            }
            cout << ruleStr;
        }
        int lengthQuery = queryList.size();
        cout << "Queries(" << lengthQuery << "):" << endl;
        string queryStr;
        for (auto it = queryList.begin(); it != queryList.end(); it++){
            queryStr += "  ";
            Predicate q = *it;
            string schemeObj = q.toString();
            queryStr += schemeObj;
            queryStr += "?";
            queryStr += "\n";
        }
        cout << queryStr;
    }
        //returns string of Datalog Program

private:
    vector<Predicate> schemeList;
    vector<Predicate> factList;
    vector<Rule> ruleList;
    vector<Predicate> queryList;
};
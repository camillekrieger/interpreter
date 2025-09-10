#pragma once
#include <vector>
#include "Tokens.h"
#include <ostream>
#include <iostream>
#include "Scanners.h"
#include "Parameter.h"
#include "Predicate.h"
#include "Rule.h"
#include "DatalogProgram.h"
#include <stdexcept>
#include <algorithm>
#include <set>
using namespace std;

class Parser {
public:
    Parser(const vector<Token>& tokens) : tokens(tokens) { }

    TokenType tokenType() const {
        return tokens.at(0).getType();
    }
    void advanceToken() {
        tokens.erase(tokens.begin());
    }
    DatalogProgram parse(){
        try {
            return datalogProgram();
        } catch (const string& e) {
            // Handle the exception
            cout << "Failure!" << endl << "  " << e << endl;
        }
    }

    void match(TokenType t) {
        // cout << "match: " << t << endl;
    // add code for matching token type t
        if (tokens.at(0).getType() == t){
            advanceToken();
        }
        else if (tokens.at(0).getType() == COMMENT){
            advanceToken();
            match(t);
        }
        else{
            throw tokens.at(0).toString();
        }
    }
    void idList(vector<Parameter>& plist) {
        if (tokenType() == COMMA) {
            match(COMMA);
            plist.push_back(Parameter(tokens.at(0).getValue(), true));
            match(ID);
            idList(plist);
        } else {
            // lambda
        }
    }
    Predicate scheme() {
    // add code for parsing a 'scheme'
    // scheme -> ID LEFT_PAREN ID idList RIGHT_PAREN
        if (tokenType() == ID){
            Predicate p = Predicate();
            p.name = tokens.at(0).getValue();
            match(ID);
            match(LEFT_PAREN);
            Parameter paras = parameter();
            //parameter list gets all the other parameters
            schemeidList = {};
            vector<Parameter> plist;
            idList(plist);
            p.parameters.push_back(paras);
            for (auto it = plist.begin(); it != plist.end(); it++){
                p.parameters.push_back(*it);
            }
            match(RIGHT_PAREN);
            return p;
        }
        else{
            throw tokens.at(0).toString();
        }
    }
    DatalogProgram datalogProgram(){
        DatalogProgram d = DatalogProgram();
        match(SCHEMES);
        match(COLON);
        //make a vector of scheme predicates
        d.addScheme(scheme());
        //add to that vector
        vector<Predicate> sL = schemeLister();
        for (auto it = sL.begin(); it != sL.end(); it++){
            d.addScheme(*it);
        }
        //push back to d your schemes
        match(FACTS);
        match(COLON);
        if (tokenType() == ID){
            d.addFact(fact());
            vector<Predicate> fL = factList();
            for (auto it = fL.begin(); it != fL.end(); it++){
                d.addFact(*it);
            }
        }
        match(RULES);
        match(COLON);
        if (tokenType() == ID){
            d.addRule(rule());
            vector<Rule> rL = ruleList();
            for (auto it = rL.begin(); it != rL.end(); it++){
                d.addRule(*it);
            }
        }
        match(QUERIES);
        match(COLON);
        d.addQuery(query());
        vector<Predicate> qL = queryList();
        for (auto it = qL.begin(); it != qL.end(); it++){
            d.addQuery(*it);
        }
        match(END);
        return d;
        // cout << "Success!" << endl;
        // d.toString();
        // sort(domain.begin(), domain.end());
        // set<string> s;
        // for (auto it = domain.begin(); it != domain.end(); it++){
        //     s.insert(*it);
        // }
        // cout << "Domain(" << s.size() << "):" << endl;
        // for (auto it = s.begin(); it != s.end(); it++){
        //     cout << "  " << *it << endl;
        // }
    }
    Predicate fact(){
        Predicate p = Predicate();
        p.name = tokens.at(0).getValue();
        match(ID);
        match(LEFT_PAREN);
        domain.push_back(tokens.at(0).getValue());
        Parameter paras = parameter();
        p.parameters.push_back(paras);
        vector<string> strlst = stringList();
        for (auto it = strlst.begin(); it != strlst.end(); it++){
                string t = *it;
                p.parameters.push_back(Parameter(t, false));
                domain.push_back(*it);
            }
        match(RIGHT_PAREN);
        match(PERIOD);
        return p;
    }
    Rule rule(){
        Rule r = Rule();
        Predicate hP = headPredicate();
        r.headPred = hP;
        match(COLON_DASH);
        Predicate p = predicate();
        vector<Predicate> pList = predicateList();
        r.rules.push_back(p);
        for (auto it = pList.begin(); it != pList.end(); it++){
            r.rules.push_back(*it);
        }
        match(PERIOD);
        return r;
    }
    Predicate query(){
        Predicate p = Predicate();
        p.name = tokens.at(0).getValue();
        match(ID);
        match(LEFT_PAREN);
        Parameter paras = parameter();
        vector<Parameter> plist = parameterLister();
        p.parameters.push_back(paras);
        for (auto it = plist.begin(); it != plist.end(); it++){
                p.parameters.push_back(*it);
            }
        idList(plist);
        match(RIGHT_PAREN);
        match(Q_MARK);
        return p;
    }
    Predicate headPredicate(){
        Predicate p = Predicate();
        p.name = tokens.at(0).getValue();
        match(ID);
        match(LEFT_PAREN);
        Parameter par = parameter();
        vector<Parameter> pL = parameterLister();
        p.parameters.push_back(par);
        p.parameters.insert(p.parameters.end(), pL.begin(), pL.end());
        idList(pL);
        match(RIGHT_PAREN);
        return p;
    }
    Predicate predicate(){
        Predicate p = Predicate();
        p.name = tokens.at(0).getValue();
        match(ID);
        match(LEFT_PAREN);
        Parameter par = parameter();
        vector<Parameter> pL = parameterLister();
        p.parameters.push_back(par);
        p.parameters.insert(p.parameters.end(), pL.begin(), pL.end());
        match(RIGHT_PAREN);
        return p;
    }
    vector<Predicate> predicateList(){
        vector<Predicate> predlst;
        if (tokenType() == COMMA){
            match(COMMA);
            predlst.push_back(predicate());
            vector<Predicate> nextp = predicateList();
            predlst.insert(predlst.end(), nextp.begin(), nextp.end());
        }
        else{
            //lambda
        }
        return predlst;
    }
    vector<Parameter> parameterLister(){
        vector<Parameter> parameterList;
        if (tokenType() == COMMA){
            match(COMMA);
            parameterList.push_back(parameter());
            vector<Parameter> nextpara = parameterLister();
            parameterList.insert(parameterList.end(), nextpara.begin(), nextpara.end());
        }
        else{
            //lambda
        }
        return parameterList;
    }
    vector<Predicate> schemeLister(){
        vector<Predicate> schemeList;
        if (tokenType() == ID){
            schemeList.push_back(scheme());
            vector<Predicate> nextscheme = schemeLister();
            schemeList.insert(schemeList.end(), nextscheme.begin(), nextscheme.end());
        }
        else{
            //lambda
        }
        return schemeList;
    }
    vector<string> stringList(){
        vector<string> sL;
        if (tokenType() == COMMA){
            match(COMMA);
            sL.push_back(tokens.at(0).getValue());
            match(STRING);
            vector<string> nextstring = stringList();
            sL.insert(sL.end(), nextstring.begin(), nextstring.end());
        }
        else{
            //lambda
        }
        return sL;
    }
    vector<Predicate> factList(){
        vector<Predicate> fList;
        if (tokenType() == COMMENT){
            advanceToken();
        }
        if (tokenType() == ID){
            fList.push_back(fact());
            vector<Predicate> nextf = factList();
            fList.insert(fList.end(), nextf.begin(), nextf.end());
        }
        else{
            //lambda
        }
        return fList;
    }
    vector<Predicate> queryList(){
        vector<Predicate> qList;
        if (tokenType() == ID){
            qList.push_back(query());
            vector<Predicate> nextq = queryList();
            qList.insert(qList.end(), nextq.begin(), nextq.end());
        }
        else{
            //lambda
        }
        return qList;
    }
    vector<Rule> ruleList(){
        vector<Rule> rList;
        if (tokenType() == COMMENT){
            advanceToken();
        }
        if (tokenType() == ID){
            rList.push_back(rule());
            vector<Rule> nextrule = ruleList();
            rList.insert(rList.end(), nextrule.begin(), nextrule.end());
        }
        else{
            //lambda
        }
        return rList;
    }
    Parameter parameter(){
        if (tokenType() == STRING){
            Parameter t = Parameter(tokens.at(0).getValue(), false);
            match(STRING);
            return t;
        }
        else if (tokenType() == ID){
            Parameter t = Parameter(tokens.at(0).getValue(), true);
            match(ID);
            return t;
        }
        else{
            throw tokens.at(0).toString();
        }
    }

private:
    vector<Token> tokens;
    vector<string> domain;
    vector<Parameter> schemeidList;
}; 
#pragma once
#include "Database.h"
#include "DatalogProgram.h"
#include "Relation.h"
#include "Predicate.h"
#include "Parameter.h"
#include "Tuple.h"
#include "Scheme.h"
#include <map>
#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include "Graph.h"
#include "Node.h"
#include <algorithm>
#include <unordered_set>
#include <stack>
using namespace std;

class Interpreter{
    private:
        DatalogProgram datalog;
        Database database;

    public:
        Interpreter(const DatalogProgram& datalog, const Database& database) : datalog(datalog), database(database) {}

        void interpretSchemes(){
            for (Predicate scheme : datalog.getScheme()){
                string name = scheme.getName();
                vector<string> new_schemes;
                for (Parameter par : scheme.getParameters()){
                    new_schemes.push_back(par.toString());
                }
                Relation new_relation(name, new_schemes);
                database.addRelation(new_relation);
            }
        }

        void interpretFacts(){
            for (Predicate fact : datalog.getFacts()){
                //iterate through the map
                string name = fact.getName();
                auto it = database.database.find(name);
                if (it != database.database.end()){
                    Relation& relation = it->second;
                    vector<string> new_paras;
                    for (Parameter par : fact.getParameters()){
                        new_paras.push_back(par.toString());
                    }
                    relation.addTuple(new_paras);
                    // database.addRelation(pair.second);
                }
            }
        }

        void interpretQueries(){
            cout << "Query Evaluation" << endl;
            for (Predicate query : datalog.getQueries()){
                vector<int> ColumnIndexes;
                map<string, int> seenBefore;
                vector<string> NewNames;
                vector<Parameter> parameters = query.getParameters();
                string name = query.getName();
                Relation relation = database.getRelation(name);
                Relation new_relation = relation;
                for (int i = 0; i < parameters.size(); i++){
                    if (parameters[i].isVariable()){
                        //have you seen variable before?
                        string par = parameters[i].getValue();
                        if (seenBefore.find(par) != seenBefore.end()){
                            new_relation = new_relation.selectType2(seenBefore[par], i);
                        }
                        else{
                            seenBefore[par] = i;
                            ColumnIndexes.push_back(i);
                            NewNames.push_back(par);
                        }
                    }
                    else{
                        new_relation = new_relation.select(i, parameters[i].getValue());
                    }
                }
                Relation new_temp_relation = new_relation.project(ColumnIndexes);
                Relation result = new_temp_relation.rename(NewNames);
                cout << query.toString() << "? ";
                if (result.getSize() == 0){
                    cout << "No" << endl;
                }
                else{
                    cout << "Yes(" << result.getSize() << ")" << endl;
                    string answer = result.toString();
                    if (answer != "\n"){
                        istringstream iss(answer);
                        string line;
                        while (getline(iss, line)) {
                            // Add two spaces before each line
                            cout << "  " << line << endl;
                        }
                    }
                }
            }
        }

        void evalRule(int i){
            Rule rule = datalog.getRules()[i];
            vector<Relation> right_side_rules;
            int before_rule_count = database.getRelation(rule.getHead().getName()).getSize();
            for (Predicate predicate : rule.getRuleVector()){
                vector<int> ColumnIndexes;
                map<string, int> seenBefore;
                vector<string> NewNames;
                vector<Parameter> parameters = predicate.getParameters();
                string name = predicate.getName();
                Relation relation = database.getRelation(name);
                Relation new_relation = relation;
                for (int i = 0; i < parameters.size(); i++){
                    if (parameters[i].isVariable()){
                        //have you seen variable before?
                        string par = parameters[i].getValue();
                        if (seenBefore.find(par) != seenBefore.end()){
                            new_relation = new_relation.selectType2(seenBefore[par], i);
                        }
                        else{
                            seenBefore[par] = i;
                            ColumnIndexes.push_back(i);
                            NewNames.push_back(par);
                        }
                    }
                    else{
                        new_relation = new_relation.select(i, parameters[i].getValue());
                    }
                }
                Relation new_temp_relation = new_relation.project(ColumnIndexes);
                Relation result = new_temp_relation.rename(NewNames);
                right_side_rules.push_back(result);
            }
            Relation first_relation;
            if (right_side_rules.size() > 0){
                for (int i = 0; i < right_side_rules.size(); i++){
                    if (i == 0){
                        first_relation = right_side_rules[i];
                    }
                    else{
                        first_relation = first_relation.join(right_side_rules[i]);
                    }
                }
            }
            Predicate head = rule.getHead();
            vector<Parameter> column_names = head.getParameters();
            vector<int> column_indexes;
            Scheme relation_name = first_relation.getScheme();
            for (int i = 0; i < column_names.size(); i++) {
                for (int j = 0; j < relation_name.size(); j++) {
                    // Assuming Parameter has a member variable 'name' of type string
                    if (column_names[i].getValue() == relation_name[j]) { // Comparing first character
                        column_indexes.push_back(j);
                        break;  // No need to continue checking this character if found
                    }
                }
            }
            Relation projected = first_relation.project(column_indexes);
            vector<string> new_names;
            for (auto& item : column_names){
                new_names.push_back(item.getValue());
            }
            Relation renamed = projected.rename(new_names);
            string name = head.getName();
            Relation actual_renamed = renamed.rename(database.getRelation(name).getScheme());
            Relation final_relation = database.getRelation(name).unionize(actual_renamed);
            database.replaceRelation(final_relation);
            cout << rule.toString() << "." << endl;
            if (before_rule_count != database.getRelation(rule.getHead().getName()).getSize()){
                // string answer = database.getRelation(rule.getHead().getName()).toString();
                set<Tuple> answer = database.getRelation(rule.getHead().getName()).getNewTuples();
                Scheme answer_scheme = database.getRelation(rule.getHead().getName()).getScheme();
                for (const Tuple& tup : answer){
                    cout << "  " << tup.toString(answer_scheme) << endl;
                }
            }
        }

        void interpretRules(){
            cout << "Dependency Graph" << endl;
            vector<Rule> rules;
            for (auto& rulePair : datalog.getRules()) {
                string headName = rulePair.getHead().getName();
                Predicate p = Predicate();
                p.name = headName;
                Rule rule = Rule();
                rule.headPred = p;
                vector<Predicate> bodyNames = rulePair.getRuleVector();
                for (auto& bodyName : bodyNames){
                    Predicate b = Predicate();
                    b.name = bodyName.getName();
                    rule.addBodyPredicate(b);
                }
                rules.push_back(rule);
            }
            Graph graph = Interpreter::makeGraph(rules);
            cout << graph.toString();
            cout << endl;

            Graph graphReverse(rules.size());
            vector<Rule> reverseRules;
            for (auto& pair : graph.getNodes()) {
                int nodeID = pair.first;
                Node node = pair.second;
                vector<int> newNodes = node.declassifyNodes();
                for (int i = 0; i < newNodes.size(); i++){
                    graphReverse.addEdge(newNodes[i], nodeID);
                }
            }

            graphReverse.dfsForest();
            stack<int> rorder = graphReverse.getReverseOrder();

            set<int> visited;
            vector<set<int>> sccs;
            while(!rorder.empty()){
                if (visited.find(rorder.top()) == visited.end()){
                    set<int> scc = graph.dfs(rorder.top(), visited);
                    sccs.push_back(scc);
                }
                rorder.pop();
            }

            cout << "Rule Evaluation" << endl;
            int before_count = database.getSize();
            int after_count = 0;
            // int total_count = 0;
            set<int> rules_visited;
            map<int,Node> graph_data = graph.getNodes();
            for (set<int> s : sccs){
                after_count = 0;
                // while (before_count != after_count){
                    // before_count = database.getSize();
                    int total_count = 0;
                    string curr_scc;
                    int num = 0;
                    for (int k : s){
                        curr_scc += "R";
                        curr_scc += to_string(k);
                        if (num < (s.size() - 1)){
                            curr_scc += ",";
                        }
                        num++;
                    }
                    cout << "SCC: " << curr_scc << endl;
                    // go through dependency graph to see if it relies on itself
                        bool self = false;
                        while (before_count != after_count){
                            before_count = database.getSize();
                            total_count++;
                            for (int i : s){
                                evalRule(i);
                                rules_visited.insert(i);
                                for (int node : graph_data[i].getAdjacentNodeIDs()){
                                    if (i == node){
                                        self = true;
                                    }
                                    else{
                                        continue;
                                    }
                                }
                            }
                            if (!self && s.size() == 1){
                                break;
                            }
                            after_count = database.getSize();
                        }
                    cout << to_string(total_count) << " passes: " << curr_scc << endl;
                }
            // }
            // cout << endl;
            // cout << "Schemes populated after " << total_count << " passes through the Rules." << endl;
            cout << endl;
        }

          static Graph makeGraph(const vector<Rule>& rules) {
            Graph graph(rules.size());
            // add code to add edges to the graph for the rule dependencies
            int n = 0;
            for (Rule r : rules){
                Predicate h = r.getHead();
                for (Predicate b : r.getRuleVector()){
                    int q = 0;
                    for (Rule r : rules){
                        Predicate h = r.getHead();
                        if (h.getName() == b.getName()){
                            graph.addEdge(n, q);
                        }
                        q++;
                    }
                }
                n++;
            }
            return graph;
        }
};
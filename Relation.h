#pragma once
#include "Scheme.h"
#include "Tuple.h"
#include <set>
#include <sstream>
#include <iostream>
#include "Header.h"
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Relation {

 private:

    string name;
    Scheme scheme;
    set<Tuple> tuples;
    Header columns;
    int size = 0;
    set<Tuple> tuples_to_print;

 public:

    Relation(const string& name, const Scheme& scheme)
        : name(name), scheme(scheme) {}

    Relation() {}

    void addTuple(const Tuple& tuple) {
        tuples.insert(tuple);
        size++;
    }

    string getName() const {
        return name;
    }

    Scheme getScheme() const {
        return scheme;
    }

    set<Tuple> getTuples() const {
        return tuples;
    }

    int getSize(){
        return size;
    }

    string toString() const {
        stringstream out;
        // add code to print the Tuples, one per line
            for (const auto& tup : tuples){
                for (int i = 0; i < scheme.size(); i++){
                    int n = 0;
                    for (const auto& element : tup){
                        if (n == i){
                            out << scheme.at(i);
                            out << "=";
                            out << element;
                            if (i != scheme.size() - 1){
                                out << ", ";
                            }
                        }
                        n++;
                    }
                }
                out << "\n";
            } 
        return out.str();
    }

    Relation select(int index, const string& value) const {
        Relation result(name, scheme);
        // add tuples to the result if they meet the condition
        for (const auto& tup : tuples){
            int n = 0;
            for (const auto& element : tup){
                if (n == index){
                    if (element == value){
                        result.addTuple(tup);
                    }
                    //add tuple to result
                }
                n++;
            }
        }
        return result;
    }

    Relation selectType2(int index1, int index2) const {
        Relation result(name, scheme);
        string value;
        for (const auto& tup : tuples){
            int n = 0;
            for (const auto& element : tup){
                if (n == index1){
                    value = element;
                }
                else if (n == index2){
                    if (element == value){
                        result.addTuple(tup);
                    }
                }
                n++;
            }
        }
        return result;
    }

    Relation project(const vector<int>& columns) const {
        //project function
        Scheme new_scheme;
        for (auto& it : columns){
            new_scheme.push_back(scheme.at(it));
        }
        Relation result(name, new_scheme);
        for (const auto& tup : tuples){
            vector<string> new_tuple;
            for (int i : columns){
                int n = 0;
                for (const auto& element : tup){
                    if (n == i){
                        new_tuple.push_back(element);
                    }
                    n++;
                }
            }
            result.addTuple(new_tuple);
        }
        return result;
    }

    Relation rename(const vector<string>& new_names) const {
        //rename function
        Relation result(name, new_names);
        for (const auto& tup : tuples){
            result.addTuple(tup);
        }
        return result;
    }

    static bool joinable(const Scheme& leftScheme, const Scheme& rightScheme, const Tuple& leftTuple, const Tuple& rightTuple) {
        // add code to test whether the tuples are joinable
        bool joins = false;
        for (unsigned leftIndex = 0; leftIndex < leftScheme.size(); leftIndex++) {
            const string& leftName = leftScheme.at(leftIndex);
            const string& leftValue = leftTuple.at(leftIndex);
            for (unsigned rightIndex = 0; rightIndex < rightScheme.size(); rightIndex++) {
                const string& rightName = rightScheme.at(rightIndex);
                const string& rightValue = rightTuple.at(rightIndex);
                if (leftName == rightName){
                    if (leftValue == rightValue){
                        joins = true;
                    }
                    else{
                        joins = false;
                        return joins;
                    }
                }
                else{
                    joins = true;
                }
            }
        }
        return joins;
    }

    Relation join(const Relation& right) {
        const Relation& left = *this;
        set<Tuple> leftTuple = left.getTuples();
        set<Tuple> rightTuple = right.getTuples();
        Scheme rightScheme = right.getScheme();
        Scheme leftScheme = left.getScheme();
        Scheme newScheme = joinSchemes(leftScheme, rightScheme);
        Relation result(left.getName(), newScheme);
        // add code to complete the join operation
        for (const auto& leftTup : leftTuple){
            for (const auto& rightTup : rightTuple){
                if (joinable(leftScheme, rightScheme, leftTup, rightTup)){
                    Tuple newTuples = joinTuples(leftTup, rightTup, leftScheme, rightScheme);
                    result.addTuple(newTuples);
                }
            }
        }
        return result;
    }

    Scheme joinSchemes(const Scheme& left, const Scheme& right){
        //code to join schemes
        Scheme newScheme;
        for (const auto& leftitem : left){
            newScheme.push_back(leftitem);
        }
        for (const auto& rightitem : right){
            if (find(newScheme.begin(), newScheme.end(), rightitem) == newScheme.end()) {
                newScheme.push_back(rightitem);
            }
        }
        return newScheme;
    }

    Tuple joinTuples(const Tuple& left, const Tuple& right, const Scheme& leftScheme, const Scheme& rightScheme){
        //code to join tuples
        vector<string> newTuple;
        for (int i = 0; i < left.size(); i++){
            newTuple.push_back(left[i]);
        }
        vector<int> indexes;
        for (int i=0; i < rightScheme.size(); i++){
            if (find(leftScheme.begin(), leftScheme.end(), rightScheme[i]) == leftScheme.end()){
                indexes.push_back(i);
            }
        }
        for (const auto& index : indexes){
            newTuple.push_back(right[index]);
        }
        return newTuple;
    }

    Relation unionize(Relation& new_rule_relation){
        Relation& left = *this;
        tuples_to_print.clear();
        set<Tuple> new_tuples = new_rule_relation.getTuples();
        for (Tuple tup : new_tuples){
            if (tuples.insert(tup).second){
                left.addTuple(tup);
                tuples_to_print.insert(tup);
            }
        }
        return left;
    }

    set<Tuple> getNewTuples(){
        return tuples_to_print;
    }
};

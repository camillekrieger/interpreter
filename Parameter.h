#pragma once
#include <vector>
using namespace std;

class Parameter {
public:
    Parameter(const string name, bool isID) : name(name), isID(isID) { }
    string name;
    bool isID;
    string toString(){
        return name;
    }

    bool isVariable(){
        return isID;
    }

    string getValue(){
        return name;
    }

private:

};
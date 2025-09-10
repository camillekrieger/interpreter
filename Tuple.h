#pragma once
#include <vector>
#include "Scheme.h"
#include <string>
#include <sstream>
using namespace std;

class Tuple : public vector<string> {

 public:

  Tuple(vector<string> values) : vector<string>(values) { }

  string toString(const Scheme& scheme) const {
    const Tuple& tuple = *this;
    stringstream out;
    // fix the code to print "name=value" pairs
    for (int i = 0; i != scheme.size(); i++){
      out << scheme.at(i);
      out << "=";
      out << tuple.at(i);
      if (i != scheme.size() - 1){
        out << ", ";
      }
    }
    return out.str();
  }

  private:
    vector<string> rows;

};

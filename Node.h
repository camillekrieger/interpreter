#pragma once
#include <set>
#include <ostream>
#include <string>
using namespace std;

class Node {

 private:

  set<int> adjacentNodeIDs;
  bool visited = false;
  int node_size = 0;

 public:

  void addEdge(int adjacentNodeID) {
    adjacentNodeIDs.insert(adjacentNodeID);
    node_size++;
  }

  vector<int> declassifyNodes(){
    vector<int> newNodes;
    for (int n : adjacentNodeIDs){
      newNodes.push_back(n);
    }
    return newNodes;
  }

  const set<int>& getAdjacentNodeIDs() const {
        return adjacentNodeIDs;
    }

  void visit(){
    visited = true;
  }

  int getSize(){
    return node_size;
  }

  string toString(){
    string node_string;
    int n = 0;
    for (int item : adjacentNodeIDs){
        node_string += "R";
        node_string += to_string(item);
        if (n == (adjacentNodeIDs.size() - 1)){
            continue;
        }
        else{
            node_string += ",";
        }
        n++;
    }
    return node_string;
  }

};
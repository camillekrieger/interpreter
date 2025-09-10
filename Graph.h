#pragma once
#include "Node.h"
#include <map>
#include <string>
#include <algorithm>
#include <stack>
using namespace std;

class Graph {

private:
  map<int,Node> nodes;
  int graph_size = 0;
  stack<int> reverseorder;

public:

  Graph(int size) {
    for (int nodeID = 0; nodeID < size; nodeID++){
      nodes[nodeID] = Node();
      graph_size++;
    }
  }

  stack<int> getReverseOrder(){
    return reverseorder;
  }

  int getSize(){
    return graph_size;
  }

  void addEdge(int fromNodeID, int toNodeID) {
    nodes[fromNodeID].addEdge(toNodeID);
  }

  map<int,Node> getNodes(){
    return nodes;
  }

  set<int> dfs(int curr_node, set<int>& visited){
    set<int> result;
    result.insert(curr_node);
    set<int> adj_nodes = nodes[curr_node].getAdjacentNodeIDs();
    visited.insert(curr_node);
    nodes[curr_node].visit();
    for (int n : adj_nodes){
      if (visited.find(n) == visited.end()){
        set<int> sub_graph = dfs(n, visited);
        result.insert(sub_graph.begin(), sub_graph.end());
      }
    }
    reverseorder.push(curr_node);
    return result;
  }

  void dfsForest(){
      vector<set<int>> strong_components;
      set<int> visited;
      for (int i = 0; i < graph_size; i++){
        if (visited.find(i) == visited.end()){
          strong_components.push_back(dfs(i, visited));
        }
      }
  }

  string toString(){
    string graph_string;
    for (auto& pair: nodes) {
      int nodeID = pair.first;
      Node node = pair.second;
      graph_string += "R";
      graph_string += to_string(nodeID);
      graph_string += ":";
      graph_string += node.toString();
      graph_string += "\n";
    }
    return graph_string;
  }

};
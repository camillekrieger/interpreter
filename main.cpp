#include "Scheme.h"
#include "Tuple.h"
#include <vector>
#include <ostream>
#include <iostream>
#include "Relation.h"
#include "Interpreter.h"
#include "Parser.h"
#include "Tokens.h"
#include "Scanners.h"
#include <fstream>
#include <sstream>
#include "Node.h"
#include "Graph.h"
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
  ifstream in;
  in.open(argv[1]);
  stringstream ss;
  ss << in.rdbuf();
  string input = ss.str();
  in.close();
  Scanner s = Scanner(input);
  vector<Token> tokens = s.scanToken();
  Parser p(tokens);
  DatalogProgram d = p.parse();
  Database db;
  Interpreter i = Interpreter(d, db);
  i.interpretSchemes();
  i.interpretFacts();
  i.interpretRules();
  i.interpretQueries();
  return 0;
};

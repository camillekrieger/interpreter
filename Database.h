#pragma once
#include <map>
#include "Relation.h"
#include <string>
using namespace std;

class Database {
    private:
        Relation relation;
        
    public:
        Database(const Relation& relation) : relation(relation) {}

        map<string, Relation> database;

        Database() {}

        void addRelation(const Relation& new_relation) {
            string name = new_relation.getName();
            database.emplace(name, new_relation);
        }

        void replaceRelation(const Relation& relation){
            database[relation.getName()] = relation;
        }

        Relation getRelation(string RelationName){
            return database[RelationName];
        }

        int getSize(){
            int tuple_num = 0;
            for (auto it = database.begin(); it != database.end(); ++it) {
                set<Tuple> tuples = it->second.getTuples();
                for (const auto& tup : tuples){
                    tuple_num++;
                }
            }
            return tuple_num;
        }
};
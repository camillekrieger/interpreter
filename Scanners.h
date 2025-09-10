#pragma once
#include "Tokens.h"
#include <cctype>
#include <vector>
using namespace std;

class Scanner {
public:
    Scanner(const string& input) : input(input), linenum(1) { }

    vector<Token> scanToken() {
    // while the first character of the input is whitespace remove the first character from the input
    // if the first character of the input is a comma make a COMMA token (with type, value, and line number), and remove the comma character from the input
        while (!input.empty()){
            if (isspace(input.at(0))){
                if (input.at(0) == '\n'){
                    linenum++;
                }
                if (input.length() > 0){
                    input = input.substr(1);
                }
            }
            else if (input.length() > 0 && input.at(0) == ','){
                TokenType type = COMMA;
                string value = ",";
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
            }
            else if (input.length() > 0 && input.at(0) == '.'){
                TokenType type = PERIOD;
                string value = ".";
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
            }
            else if (input.length() > 0 && input.at(0) == '?'){
                TokenType type = Q_MARK;
                string value = "?";
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
            }
            else if (input.length() > 0 && input.at(0) == '('){
                TokenType type = LEFT_PAREN;
                string value = "(";
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
            }
            else if (input.length() > 0 && input.at(0) == ')'){
                TokenType type = RIGHT_PAREN;
                string value = ")";
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
            }
            else if (input.length() > 0 && input.at(0) == ':'){
                if (input.at(1) == '-'){
                    TokenType type = COLON_DASH;
                    string value = ":-";
                    int line = linenum;
                    if (input.length() > 0){
                        input = input.substr(2);
                    }
                    Token out = Token(type, value, line);
                    tokens.push_back(out);
                }
                else{
                    TokenType type = COLON;
                    string value = ":";
                    int line = linenum;
                    if (input.length() > 0){
                        input = input.substr(1);
                    }
                    Token out = Token(type, value, line);
                    tokens.push_back(out);
                }
            }
            else if (input.length() > 0 && input.at(0) == '*'){
                TokenType type = MULTIPLY;
                string value = "*";
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
            }
            else if (input.length() > 0 && input.at(0) == '+'){
                TokenType type = ADD;
                string value = "+";
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
            }
            else if (input.length() > 0 && input.at(0) == 'S'){
                if (input.at(1) == 'c'){
                    if (input.at(2) == 'h'){
                        if (input.at(3) == 'e'){
                            if (input.at(4) == 'm'){
                                if (input.at(5) == 'e'){
                                    if (input.at(6) == 's'){
                                        if (!isalpha(input.at(7))){
                                            TokenType type = SCHEMES;
                                            string value = "Schemes";
                                            int line = linenum;
                                            if (input.length() > 0){
                                                input = input.substr(7);
                                            }
                                            Token out = Token(type, value, line);
                                            tokens.push_back(out);
                                        }
                                        else{
                                            scanid();
                                        }
                                    }
                                    else{
                                        scanid();
                                    }
                                }
                                else{
                                    scanid();
                                }
                            }
                            else{
                                scanid();
                            }
                        }
                        else{
                            scanid();
                        }
                    }
                    else{
                        scanid();
                    }
                }
                else{
                    scanid();
                }
            }
            else if (input.length() > 0 && input.at(0) == 'F'){
                if (input.at(1) == 'a'){
                    if (input.at(2) == 'c'){
                        if (input.at(3) == 't'){
                            if (input.at(4) == 's'){
                                if (!isalpha(input.at(5))){
                                    TokenType type = FACTS;
                                    string value = "Facts";
                                    int line = linenum;
                                    if (input.length() > 0){
                                        input = input.substr(5);
                                    }
                                    Token out = Token(type, value, line);
                                    tokens.push_back(out);
                                }
                                else{
                                    scanid();
                                }
                            }
                            else{
                                scanid();
                            }
                        }
                        else{
                            scanid();
                        }
                    }
                    else{
                        scanid();
                    }
                }
                else{
                    scanid();
                } 
            }
            else if (input.length() > 0 && input.at(0) == 'R'){
                if (input.at(1) == 'u'){
                    if (input.at(2) == 'l'){
                        if (input.at(3) == 'e'){
                            if (input.at(4) == 's'){
                                if (!isalpha(input.at(5))){
                                    TokenType type = RULES;
                                    string value = "Rules";
                                    int line = linenum;
                                    if (input.length() > 0){
                                        input = input.substr(5);
                                    }
                                    Token out = Token(type, value, line);
                                    tokens.push_back(out);
                                }
                                else{
                                    scanid();
                                }
                            }
                            else{
                                scanid();
                            }
                        }
                        else{
                            scanid();
                        }
                    }
                    else{
                        scanid();
                    }
                }
                else{
                    scanid();
                }
            }
            else if (input.length() > 0 && input.at(0) == 'Q'){
                if (input.at(1) == 'u'){
                    if (input.at(2) == 'e'){
                        if (input.at(3) == 'r'){
                            if (input.at(4) == 'i'){
                                if (input.at(5) == 'e'){
                                    if (input.at(6) == 's'){
                                        if (!isalpha(input.at(7))){
                                            TokenType type = QUERIES;
                                            string value = "Queries";
                                            int line = linenum;
                                            if (input.length() > 0){
                                                input = input.substr(7);
                                            }
                                            Token out = Token(type, value, line);
                                            tokens.push_back(out);
                                        }
                                        else{
                                            scanid();
                                        }
                                    }
                                    else{
                                        scanid();
                                    }
                                }
                                else{
                                    scanid();
                                }
                            }
                            else{
                                scanid();
                            }
                        }
                        else{
                            scanid();
                        }
                    }
                    else{
                        scanid();
                    }
                }
                else{
                    scanid();
                }
            }
            else if (input.length() > 0 && isalpha(input.at(0))){
                scanid();
            }
            else if (input.length() > 0 && input.at(0) == '\''){
                scanstring();
            }
            else if (input.length() > 0 && input.at(0) == '#'){
                scancomment();
            }
            else{
                //if it doesn't match a token, return undefined
                TokenType type = UNDEFINED;
                char valuechar = input.at(0);
                string value(1, valuechar);
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
            }
        }
        TokenType type = END;
        string value = "";
        int line = linenum;
        Token out = Token(type, value, line);
        tokens.push_back(out);
        return tokens;
    }

    void scanid(){
        string true_id;
        true_id = true_id + input.at(0);    
        if (input.length() > 0){
            input = input.substr(1);
        }
        while (isalpha(input.at(0)) || isdigit(input.at(0))){
            true_id = true_id + input.at(0); 
            if (input.length() > 0){
                    input = input.substr(1);
                }
        }
        TokenType type = ID;
        string value = true_id;
        int line = linenum;
        Token out = Token(type, value, line);
        tokens.push_back(out);
    }

    void scanstring(){
        string true_string;
        true_string += input.at(0);
        int add_nl;
        add_nl = 0;
        if (input.length() > 0){
            input = input.substr(1);
        }
        while (!input.empty()){
            true_string += input.at(0);
            if (input.length() > 0 && input.at(0) == '\''){
                if (input.at(1) == '\''){
                    true_string += input.at(1);
                    if (input.length() > 1){
                        input = input.substr(2);
                    }
                }
                else{
                    TokenType type = STRING;
                    string value = true_string;
                    int line = linenum;
                    if (input.length() > 0){
                        input = input.substr(1);
                    }
                    Token out = Token(type, value, line);
                    tokens.push_back(out);
                    break;
                }
            }
            if (input.at(0) == '\n'){
                add_nl++;
            }
            if (input.length() > 0){
                input = input.substr(1);
            }
        }
        if (input.empty()){
            TokenType type = UNDEFINED;
            string value = true_string;
            int line = linenum;
            if (input.length() > 0){
                input = input.substr(1);
            }
            Token out = Token(type, value, line);
            tokens.push_back(out);
        }
        linenum += add_nl;
    }

    void scancomment(){
        string true_com;
        true_com += input.at(0);
        if (input.length() > 0){
            input = input.substr(1);
        }
        while (input.at(0) != '\0'){  
            if (input.at(0) == '\n'){
                TokenType type = COMMENT;
                string value = true_com;
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
                linenum++;
                break;
            }
            else if (input.length() <= 0){
                TokenType type = UNDEFINED;
                string value = true_com;
                int line = linenum;
                if (input.length() > 0){
                    input = input.substr(1);
                }
                Token out = Token(type, value, line);
                tokens.push_back(out);
                break;
            }
            true_com += input.at(0);
            input = input.substr(1);
        }
    }

private:
    string input;
    int linenum;
    vector<Token> tokens;
};
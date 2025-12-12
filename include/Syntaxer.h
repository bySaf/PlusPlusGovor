#ifndef GRAMMAR__PARSER_H_
#define GRAMMAR__PARSER_H_

#include "Lexer.h"
#include <vector>
#include <set>
#include <functional>
using namespace std;

class Syntaxer {
 public:
  explicit Syntaxer(string data);
  void analyze();

 private:
  Lexer lex_;

  std::string generate_error(TokenType expected);
  std::string generate_error(vector<TokenType> expected);
  std::string generate_text(string expected);

  bool match(TokenType t);
  bool match(initializer_list<TokenType> ts);
  bool match(TokenType t, const function<void()>& fn);
  bool match(initializer_list<TokenType> ts, const function<void()>& fn);

  void expect(TokenType);
  void expect(initializer_list<TokenType>);
  void expect(TokenType, const function<void()>& fn);

  void optional(TokenType, const function<void()>& fn);
  void optional(initializer_list<TokenType> ts, const function<void()>& fn);

  void repeat(TokenType, const function<void()>& fn);
  void repeat(initializer_list<TokenType> ts, const function<void()>& fn);

  void integer_();
  void double_();
  void name_();
  void logic_();
  void type_();

  void expr_();
  void assign_();
  void or_();
  void and_();
  void rel_();
  void add_();
  void mul_();
  void unary_();
  void primary_();
  void array_access_();
  void func_call_();

  void statement_();
  void block_();
  void if_();
  void while_();
  void do_while_();
  void for_();
  void break_();
  void continue_();
  void return_();

  void program_();
  void definition_();
  void var_init_();
  void func_init_();
  void param_list_();
  void param_();
};

#endif

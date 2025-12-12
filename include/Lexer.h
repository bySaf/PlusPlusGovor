#ifndef GRAMMAR__LEXER_H_
#define GRAMMAR__LEXER_H_

#include <string>
#include <unordered_map>
using namespace std;

enum class TokenType {
  TYPE,
  LOGIC,
  IDENT,
  INTEGER,
  DOUBLE,
  STRING,
  CHAR,

  PLUS,
  MINUS,
  MULTIPLY,
  DIVIDE,
  INT_DIVIDE,

  ASSIGN,
  EQUALS,
  NOT_EQUALS,
  LESS,
  GREATER,
  LESS_EQUAL,
  GREATER_EQUAL,

  AND,
  OR,
  NOT_OP,

  LEFT_PAREN,
  RIGHT_PAREN,
  LEFT_BRACKET,
  RIGHT_BRACKET,
  COMMA,
  SEMICOLON,

  KW_IF,
  KW_ELSE,
  KW_WHILE,
  KW_DO,
  KW_FOR,
  KW_RETURN,
  KW_BREAK,
  KW_CONTINUE,

  END,
  END_OF_FILE,
  UNKNOWN,
  LEFT_BRACE,
  RIGHT_BRACE
};





struct Token {
  TokenType type;
  string lexeme;
  int line;
  int column;
};

class Lexer {
 public:
  explicit Lexer(string data);

  Token gc();
  int get_line_();
  const Token& current() const { return cur_; }

 private:
  string data_;
  size_t pos_ = 0;
  int line_ = 1;
  int col_ = 1;
  Token cur_{TokenType::END_OF_FILE, "", 1, 1};
  unordered_map<string, TokenType> kw_;

  char ch() const;
  char peek() const;
  void adv();
  void skip_ws();
  void skip_comment();

  Token read_number();
  Token read_string();
  Token read_char();

  bool is_ident_start(char c) const;
  bool is_ident_part(char c) const;
  Token read_ident_or_kw();
};

#endif

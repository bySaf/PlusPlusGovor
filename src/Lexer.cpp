#include "../include/Lexer.h"
#include <cctype>



Lexer::Lexer(string data) : data_(std::move(data)) {
  kw_ = {
      {"if", TokenType::KW_IF},
      {"else", TokenType::KW_ELSE},
      {"while", TokenType::KW_WHILE},
      {"do", TokenType::KW_DO},
      {"for", TokenType::KW_FOR},
      {"return", TokenType::KW_RETURN},
      {"break", TokenType::KW_BREAK},
      {"continue", TokenType::KW_CONTINUE},

      {"если", TokenType::KW_IF},
      {"иначе", TokenType::KW_ELSE},
      {"пока", TokenType::KW_WHILE},
      {"работай", TokenType::KW_DO},
      {"цикл", TokenType::KW_FOR},
      {"вернуть", TokenType::KW_RETURN},
      {"вернись", TokenType::KW_RETURN},
      {"прервать", TokenType::KW_BREAK},
      {"остановись", TokenType::KW_BREAK},
      {"продолжить", TokenType::KW_CONTINUE},
      {"продолжи", TokenType::KW_CONTINUE},

      {"int", TokenType::TYPE},
      {"double", TokenType::TYPE},
      {"bool", TokenType::TYPE},
      {"string", TokenType::TYPE},
      {"char", TokenType::TYPE},
      {"void", TokenType::TYPE},
      {"auto", TokenType::TYPE},

      {"целое", TokenType::TYPE},
      {"вещественное", TokenType::TYPE},
      {"правда", TokenType::TYPE},
      {"массив", TokenType::TYPE},
      {"строка", TokenType::TYPE},
      {"символ", TokenType::TYPE},
      {"дело", TokenType::TYPE},

      {"true", TokenType::LOGIC},
      {"false", TokenType::LOGIC},
      {"да", TokenType::LOGIC},
      {"нет", TokenType::LOGIC}
  };
}

char Lexer::ch() const {
  if (pos_ >= data_.size()) return '\0';
  return data_[pos_];
}

char Lexer::peek() const {
  if (pos_ + 1 >= data_.size()) return '\0';
  return data_[pos_ + 1];
}

void Lexer::adv() {
  if (ch() == '\n') {
    line_++;
    col_ = 1;
  } else {
    col_++;
  }
  pos_++;
}

void Lexer::skip_ws() {
  while (isspace(static_cast<unsigned char>(ch()))) adv();
}

void Lexer::skip_comment() {
  if (ch() == '/' && peek() == '/') {
    while (ch() != '\n' && ch() != '\0') adv();
  } else if (ch() == '/' && peek() == '*') {
    adv();
    adv();
    while (ch() != '\0') {
      if (ch() == '*' && peek() == '/') {
        adv();
        adv();
        break;
      }
      adv();
    }
  }
}

bool Lexer::is_ident_start(char c) const {
  unsigned char uc = static_cast<unsigned char>(c);
  return isalpha(uc) || uc == '_' || uc >= 128;
}

bool Lexer::is_ident_part(char c) const {
  unsigned char uc = static_cast<unsigned char>(c);
  return isalnum(uc) || uc == '_' || uc >= 128;
}

Token Lexer::read_number() {
  string s;
  int sl = line_;
  int sc = col_;
  bool dbl = false;

  while (isdigit(static_cast<unsigned char>(ch())) || ch() == '.') {
    if (ch() == '.') {
      if (dbl) break;
      dbl = true;
    }
    s += ch();
    adv();
  }

  return Token{dbl ? TokenType::DOUBLE : TokenType::INTEGER, s, sl, sc};
}

Token Lexer::read_string() {
  string s;
  int sl = line_;
  int sc = col_;
  char q = ch();
  adv();

  while (ch() != q && ch() != '\0') {
    if (ch() == '\\') {
      adv();
      if (ch() == 'n') s += '\n';
      else if (ch() == 't') s += '\t';
      else if (ch() == 'r') s += '\r';
      else if (ch() == '"') s += '"';
      else if (ch() == '\'') s += '\'';
      else if (ch() == '\\') s += '\\';
      else s += ch();
    } else {
      s += ch();
    }
    adv();
  }
  if (ch() == q) adv();

  return Token{TokenType::STRING, s, sl, sc};
}

Token Lexer::read_char() {
  string s;
  int sl = line_;
  int sc = col_;
  char q = ch();
  adv();

  if (ch() == '\\') {
    adv();
    if (ch() == 'n') s = "\\n";
    else if (ch() == 't') s = "\\t";
    else if (ch() == 'r') s = "\\r";
    else if (ch() == '\'') s = "\\'";
    else if (ch() == '\\') s = "\\\\";
    else s = string(1, ch());
  } else {
    s = string(1, ch());
  }
  adv();
  if (ch() == q) adv();

  return Token{TokenType::CHAR, s, sl, sc};
}

Token Lexer::read_ident_or_kw() {
  string s;
  int sl = line_;
  int sc = col_;

  while (is_ident_part(ch())) {
    s += ch();
    adv();
  }

  auto it = kw_.find(s);
  if (it != kw_.end()) return Token{it->second, s, sl, sc};
  return Token{TokenType::IDENT, s, sl, sc};
}


int Lexer::get_line_(){
  return line_;
}

Token Lexer::gc() {
  while (true) {
    skip_ws();
    if (ch() == '/' && (peek() == '/' || peek() == '*')) {
      skip_comment();
      continue;
    }
    break;
  }

  int sl = line_;
  int sc = col_;

  if (ch() == '\0') {
    cur_ = Token{TokenType::END_OF_FILE, "", sl, sc};
    return cur_;
  }

  if (isdigit(static_cast<unsigned char>(ch()))) {
    cur_ = read_number();
    return cur_;
  }

  if (ch() == '"') {
    cur_ = read_string();
    return cur_;
  }

  if (ch() == '\'') {
    cur_ = read_char();
    return cur_;
  }

  if (is_ident_start(ch())) {
    cur_ = read_ident_or_kw();
    return cur_;
  }

  char c = ch();
  switch (c) {
    case '+':
      adv();
      cur_ = Token{TokenType::PLUS, "+", sl, sc};
      break;
    case '-':
      adv();
      cur_ = Token{TokenType::MINUS, "-", sl, sc};
      break;
    case '*':
      adv();
      cur_ = Token{TokenType::MULTIPLY, "*", sl, sc};
      break;
    case '/':
      if (peek() == '/') {
        adv();
        adv();
        cur_ = Token{TokenType::INT_DIVIDE, "//", sl, sc};
      } else {
        adv();
        cur_ = Token{TokenType::DIVIDE, "/", sl, sc};
      }
      break;
    case '=':
      if (peek() == '=') {
        adv();
        adv();
        cur_ = Token{TokenType::EQUALS, "==", sl, sc};
      } else {
        adv();
        cur_ = Token{TokenType::ASSIGN, "=", sl, sc};
      }
      break;
    case '!':
      if (peek() == '=') {
        adv();
        adv();
        cur_ = Token{TokenType::NOT_EQUALS, "!=", sl, sc};
      } else {
        adv();
        cur_ = Token{TokenType::END, "!", sl, sc};
      }
      break;
    case '<':
      if (peek() == '=') {
        adv();
        adv();
        cur_ = Token{TokenType::LESS_EQUAL, "<=", sl, sc};
      } else {
        adv();
        cur_ = Token{TokenType::LESS, "<", sl, sc};
      }
      break;
    case '>':
      if (peek() == '=') {
        adv();
        adv();
        cur_ = Token{TokenType::GREATER_EQUAL, ">=", sl, sc};
      } else {
        adv();
        cur_ = Token{TokenType::GREATER, ">", sl, sc};
      }
      break;
    case '&':
      if (peek() == '&') {
        adv();
        adv();
        cur_ = Token{TokenType::AND, "&&", sl, sc};
      } else {
        adv();
        cur_ = Token{TokenType::UNKNOWN, "&", sl, sc};
      }
      break;
    case '|':
      if (peek() == '|') {
        adv();
        adv();
        cur_ = Token{TokenType::OR, "||", sl, sc};
      } else {
        adv();
        cur_ = Token{TokenType::UNKNOWN, "|", sl, sc};
      }
      break;
    case '(':
      adv();
      cur_ = Token{TokenType::LEFT_PAREN, "(", sl, sc};
      break;
    case ')':
      adv();
      cur_ = Token{TokenType::RIGHT_PAREN, ")", sl, sc};
      break;
    case '[':
      adv();
      cur_ = Token{TokenType::LEFT_BRACKET, "[", sl, sc};
      break;
    case ']':
      adv();
      cur_ = Token{TokenType::RIGHT_BRACKET, "]", sl, sc};
      break;
    case ',':
      adv();
      cur_ = Token{TokenType::COMMA, ",", sl, sc};
      break;
    case '{':
      adv();
      cur_ = Token{TokenType::LEFT_BRACE, "{", sl, sc};
      break;
    case '}':
      adv();
      cur_ = Token{TokenType::RIGHT_BRACE, "}", sl, sc};
      break;
    case ';':
      adv();
      cur_ = Token{TokenType::SEMICOLON, ";", sl, sc};
      break;
    default:
      adv();
      cur_ = Token{TokenType::UNKNOWN, string(1, c), sl, sc};
      break;
  }

  return cur_;
}

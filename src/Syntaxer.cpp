#include "../include/Syntaxer.h"
#include "../include/Lexer.h"

#include <stdexcept>

std::string to_string(TokenType type) {
  switch (type) {
    case TokenType::TYPE:            return "TYPE";
    case TokenType::LOGIC:           return "LOGIC";
    case TokenType::IDENT:           return "IDENT";
    case TokenType::INTEGER:         return "INTEGER";
    case TokenType::DOUBLE:          return "DOUBLE";
    case TokenType::STRING:          return "STRING";
    case TokenType::CHAR:            return "CHAR";

    case TokenType::PLUS:            return "PLUS";
    case TokenType::MINUS:           return "MINUS";
    case TokenType::MULTIPLY:        return "MULTIPLY";
    case TokenType::DIVIDE:          return "DIVIDE";
    case TokenType::INT_DIVIDE:      return "INT_DIVIDE";

    case TokenType::ASSIGN:          return "ASSIGN";
    case TokenType::EQUALS:          return "EQUALS";
    case TokenType::NOT_EQUALS:      return "NOT_EQUALS";
    case TokenType::LESS:            return "LESS";
    case TokenType::GREATER:         return "GREATER";
    case TokenType::LESS_EQUAL:      return "LESS_EQUAL";
    case TokenType::GREATER_EQUAL:   return "GREATER_EQUAL";

    case TokenType::AND:             return "AND";
    case TokenType::OR:              return "OR";
    case TokenType::NOT_OP:          return "NOT_OP";

    case TokenType::LEFT_PAREN:      return "LEFT_PAREN";
    case TokenType::RIGHT_PAREN:     return "RIGHT_PAREN";
    case TokenType::LEFT_BRACKET:    return "LEFT_BRACKET";
    case TokenType::RIGHT_BRACKET:   return "RIGHT_BRACKET";
    case TokenType::COMMA:           return "COMMA";
    case TokenType::SEMICOLON:       return "SEMICOLON";

    case TokenType::KW_IF:           return "KW_IF";
    case TokenType::KW_ELSE:         return "KW_ELSE";
    case TokenType::KW_WHILE:        return "KW_WHILE";
    case TokenType::KW_DO:           return "KW_DO";
    case TokenType::KW_FOR:          return "KW_FOR";
    case TokenType::KW_RETURN:       return "KW_RETURN";
    case TokenType::KW_BREAK:        return "KW_BREAK";
    case TokenType::KW_CONTINUE:     return "KW_CONTINUE";

    case TokenType::END:             return "END";
    case TokenType::END_OF_FILE:     return "END_OF_FILE";
    case TokenType::UNKNOWN:         return "UNKNOWN";
    case TokenType::LEFT_BRACE:      return "LEFT_BRACE";
    case TokenType::RIGHT_BRACE:     return "RIGHT_BRACE";
  }
  return "UNDEFINED";
}

std::string to_string(vector<TokenType> types){
  string ans = "" + to_string(types[0]);
  for (int i = 1; i < types.size(); i++){
    ans+=", " + to_string(types[i]);
  }
  return ans;
}


std::string Syntaxer::generate_text(string expected){
  string ans = "На строке " + to_string(lex_.get_line_());
  ans += " обнаружена синтаксическая ошибка. Ожидалось " + expected;
  ans += ", но получено " + to_string(lex_.current().type);
  return ans;
}


std::string Syntaxer::generate_error(TokenType expected) {
  return generate_text(to_string(expected));
}

std::string Syntaxer::generate_error(vector<TokenType> expected){
  return generate_text(to_string(expected));
}


Syntaxer::Syntaxer(string data) : lex_(std::move(data)) {}


bool Syntaxer::match(TokenType t, const function<void()> &fn) {
  if (lex_.current().type == t) {
    lex_.gc();
    fn();
    return true;
  }
  return false;
}

bool Syntaxer::match(TokenType t) {
  return lex_.current().type == t;
}

bool Syntaxer::match(initializer_list<TokenType> ts, const function<void()> &fn) {
  for (TokenType t : ts) {
    if (lex_.current().type == t) {
      lex_.gc();
      fn();
      return true;
    }
  }
  return false;
}

bool Syntaxer::match(initializer_list<TokenType> ts) {
  for (TokenType t : ts) {
    if (lex_.current().type == t) {
      return true;
    }
  }
  return false;
}

void Syntaxer::expect(TokenType t) {
  if (lex_.current().type == t) {
    lex_.gc();
    return;
  }
  throw runtime_error(generate_error(t));
}

void Syntaxer::expect(initializer_list<TokenType> ts) {
  for (TokenType t : ts) {
    if (lex_.current().type == t) {
      lex_.gc();
      return;
    }
  }

  throw runtime_error(generate_error(ts));
}

void Syntaxer::expect(TokenType t, const function<void()> &fn) {
  if (lex_.current().type != t) {

    throw runtime_error(generate_error(t));
  }
  lex_.gc();
  fn();
}

void Syntaxer::optional(TokenType t, const function<void()> &fn) {
  if (lex_.current().type == t) {
    lex_.gc();
    fn();
  }
}

void Syntaxer::optional(initializer_list<TokenType> ts, const function<void()> &fn) {
  for (TokenType t : ts) {
    if (lex_.current().type == t) {
      lex_.gc();
      fn();
      return;
    }
  }
}

void Syntaxer::repeat(TokenType t, const function<void()> &fn) {
  while (lex_.current().type == t) {
    lex_.gc();
    fn();
  }
}

void Syntaxer::repeat(initializer_list<TokenType> ts, const function<void()> &fn) {
  while (true) {
    bool ok = false;
    for (TokenType t : ts) {
      if (lex_.current().type == t) {
        ok = true;
        break;
      }
    }
    if (!ok) break;
    lex_.gc();
    fn();
  }
}

void Syntaxer::analyze() {
  lex_.gc();
  program_();
}


void Syntaxer::integer_() {
  expect(TokenType::INTEGER);
}

void Syntaxer::double_() {
  expect(TokenType::DOUBLE);
}

void Syntaxer::logic_() {
  expect(TokenType::LOGIC);
}

void Syntaxer::name_() {
  expect(TokenType::IDENT);
}

void Syntaxer::type_() {
  expect(TokenType::TYPE);
}

void Syntaxer::break_() {
  expect(TokenType::KW_BREAK);
}

void Syntaxer::continue_() {
  expect(TokenType::KW_CONTINUE);
}

void Syntaxer::return_(){
  expect(TokenType::KW_RETURN);
}


void Syntaxer::expr_() {
  assign_();
  repeat(TokenType::COMMA, [&] { assign_(); });
}

void Syntaxer::assign_() {
  or_();
  optional(TokenType::ASSIGN, [&] { assign_(); });
}

void Syntaxer::or_() {
  and_();
  repeat(TokenType::OR, [&] { and_(); });
}

void Syntaxer::and_() {
  rel_();
  repeat(TokenType::AND, [&] { rel_(); });
}

void Syntaxer::rel_() {
  add_();
  optional({TokenType::EQUALS, TokenType::NOT_EQUALS,
            TokenType::GREATER, TokenType::GREATER_EQUAL,
            TokenType::LESS, TokenType::LESS_EQUAL},
           [&] { add_(); });
}

void Syntaxer::add_() {
  mul_();
  repeat({TokenType::PLUS, TokenType::MINUS}, [&] { mul_(); });
}

void Syntaxer::mul_() {
  unary_();
  repeat({TokenType::MULTIPLY, TokenType::DIVIDE, TokenType::INT_DIVIDE},
         [&] { unary_(); });
}

void Syntaxer::unary_() {
  if (!match({TokenType::PLUS, TokenType::MINUS, TokenType::NOT_OP},
             [&] { unary_(); })) {
    primary_();
  }
}

void Syntaxer::primary_() {
  switch (lex_.current().type) {
    case TokenType::INTEGER:
      integer_();
      break;
    case TokenType::DOUBLE:
      double_();
      break;
    case TokenType::LOGIC:
      logic_();
      break;
    case TokenType::IDENT: {
      name_();
      switch (lex_.current().type) {
        case TokenType::LEFT_BRACKET:
          array_access_();
          break;
        case TokenType::LEFT_PAREN:
          func_call_();
          break;
        default:
          break;
      }
      break;
    }
    case TokenType::LEFT_PAREN:
      expect(TokenType::LEFT_PAREN);
      expr_();
      expect(TokenType::RIGHT_PAREN);
      break;
    default:
      vector<TokenType> expect = {TokenType::INTEGER, TokenType::DOUBLE,
      TokenType::LOGIC, TokenType::IDENT, TokenType::LEFT_PAREN};
      throw runtime_error(generate_error(expect));

  }
}

void Syntaxer::array_access_() {
  expect(TokenType::LEFT_BRACKET);
  expr_();
  expect(TokenType::RIGHT_BRACKET);
}

void Syntaxer::func_call_() {
  expect(TokenType::LEFT_PAREN);
  if (lex_.current().type != TokenType::RIGHT_PAREN) {
    expr_();
  }
  expect(TokenType::RIGHT_PAREN);
}


void Syntaxer::statement_() {
  switch (lex_.current().type) {
    case TokenType::KW_IF:
      if_();
      break;
    case TokenType::KW_WHILE:
      while_();
      break;
    case TokenType::KW_DO:
      do_while_();
      break;
    case TokenType::KW_FOR:
      for_();
      break;
    case TokenType::KW_BREAK:
      break_();
      break;
    case TokenType::KW_CONTINUE:
      continue_();
      break;
    case TokenType::KW_RETURN:
      expect(TokenType::KW_RETURN);
      if (lex_.current().type != TokenType::END &&
          lex_.current().type != TokenType::SEMICOLON) {
        expr_();
      }
      break;
    case TokenType::LEFT_BRACE:
      block_();
      break;
    default:
      expr_();
      break;
  }
  expect({TokenType::END, TokenType::SEMICOLON});
}

void Syntaxer::block_() {
  expect(TokenType::LEFT_BRACE);
  while (lex_.current().type != TokenType::RIGHT_BRACE &&
      lex_.current().type != TokenType::END_OF_FILE) {
    if (!match(TokenType::TYPE, [&] { definition_(); })) {
      statement_();
    }
  }
  expect(TokenType::RIGHT_BRACE);
}

void Syntaxer::if_() {
  expect(TokenType::KW_IF);
  expect(TokenType::LEFT_PAREN);
  expr_();
  expect(TokenType::RIGHT_PAREN);
  block_();
  optional(TokenType::KW_ELSE, [&] { block_(); });
}

void Syntaxer::while_() {
  expect(TokenType::KW_WHILE);
  expect(TokenType::LEFT_PAREN);
  expr_();
  expect(TokenType::RIGHT_PAREN);
  block_();
}

void Syntaxer::do_while_() {
  expect(TokenType::KW_DO);
  block_();
  expect(TokenType::KW_WHILE);
  expect(TokenType::LEFT_PAREN);
  expr_();
  expect(TokenType::RIGHT_PAREN);
}

void Syntaxer::for_() {
  expect(TokenType::KW_FOR);
  expect(TokenType::LEFT_PAREN);


  if (lex_.current().type != TokenType::SEMICOLON) {
    type_();
    name_();
    var_init_();
  }

  expect(TokenType::SEMICOLON);

  if (lex_.current().type != TokenType::SEMICOLON) {
    expr_();
  }

  expect(TokenType::SEMICOLON);

  if (lex_.current().type != TokenType::RIGHT_PAREN) {
    expr_();
  }
  expect(TokenType::RIGHT_PAREN);

  block_();
}


void Syntaxer::program_() {
  while (lex_.current().type != TokenType::END_OF_FILE) {
    if (!match(TokenType::TYPE, [&] { definition_(); })) {
      statement_();
    }
  }
}

void Syntaxer::definition_() {
  name_();
  if (lex_.current().type == TokenType::LEFT_PAREN) {
    func_init_();
  } else {
    var_init_();
    expect(TokenType::END);
  }
}

void Syntaxer::var_init_() {
  match(TokenType::ASSIGN, [&]{expr_();});
}

void Syntaxer::func_init_() {
  param_list_();
  block_();
}

void Syntaxer::param_list_() {
  expect(TokenType::LEFT_PAREN);
  if (lex_.current().type == TokenType::TYPE) {
    param_();
    repeat(TokenType::COMMA, [&] { param_(); });
  }
  expect(TokenType::RIGHT_PAREN);
}

void Syntaxer::param_() {
  type_();
  name_();
}

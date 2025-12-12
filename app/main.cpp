#include <iostream>
#include <cassert>
#include <stdexcept>
#include <fstream>

#include "../include/Lexer.h"
#include "../include/Syntaxer.h"

using namespace std;

void l1() {
  Lexer lx("целое x = 42!");
  Token t = lx.gc();
  assert(t.type == TokenType::TYPE && t.lexeme == "целое");
  t = lx.gc();
  assert(t.type == TokenType::IDENT && t.lexeme == "x");
  t = lx.gc();
  assert(t.type == TokenType::ASSIGN && t.lexeme == "=");
  t = lx.gc();
  assert(t.type == TokenType::INTEGER && t.lexeme == "42");
  t = lx.gc();
  assert(t.type == TokenType::END && t.lexeme == "!");
  t = lx.gc();
  assert(t.type == TokenType::END_OF_FILE);
}

void l2() {
  Lexer lx("if (x > 0) дело y = x + 1!");
  Token t = lx.gc();
  assert(t.type == TokenType::KW_IF && t.lexeme == "if");
  t = lx.gc();
  assert(t.type == TokenType::LEFT_PAREN);
  while (t.type != TokenType::END_OF_FILE) {
    t = lx.gc();
  }
}

void l3() {
  Lexer lx("правда a = да && нет!");
  Token t = lx.gc();
  assert(t.type == TokenType::TYPE && t.lexeme == "правда");
  t = lx.gc();
  assert(t.type == TokenType::IDENT && t.lexeme == "a");
  t = lx.gc();
  assert(t.type == TokenType::ASSIGN);
  t = lx.gc();
  assert(t.type == TokenType::LOGIC && (t.lexeme == "да" || t.lexeme == "true"));
}


void syntax_ok(const string& src) {
  Syntaxer s(src);
  s.analyze();
}

void syntax_fail(const string& src) {
  bool failed = false;
  try {
    Syntaxer s(src);
    s.analyze();
  } catch (const runtime_error&) {
    failed = true;
  }
  assert(failed && "ожидали синтаксическую ошибку, но парсер не упал");
}

void s1() {
  syntax_ok("целое x = 42!");
  syntax_ok("вещественное y = 1.5! x = 1!");
  syntax_ok("правда f = да! f = нет!");
}

void s2() {
  syntax_ok(
      "целое x = 0!"
      "if (x < 10) {x = x + 1!}!"
      "while (x < 20) {x = x + 2!}!"
  );
}


void s3() {
  syntax_fail("целое x = !");
  syntax_fail("if x < 10) x = 1!");
  syntax_fail("целое x = 1");
  syntax_fail("x = + !");
}

void stress(){
  l1();
  l2();
  l3();
  cout << "lexer ok\n";

  s1();
  s2();
  s3();

  cout << "syntaxer ok\n";
}
int main() {

  stress();

  ifstream MyReadFile("main.txt");
  string txt;
  string full;

  while (getline (MyReadFile, txt)) {
    full+=txt;
    full+='\n';
  }

  MyReadFile.close();

  Syntaxer s(full);
  s.analyze();
  return 0;
}

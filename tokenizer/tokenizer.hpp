#pragma once

#include "token.hpp"
#include <algorithm>
#include <cctype>
#include <string>

enum class State {
  Data,                       // Default: reading plain text, watching for '<'
  TagOpen,                    // Just saw '<', deciding what tag starts
  EndTagOpen,                 // Saw '</', closing tag starting
  TagName,                    // Reading 'div', 'p', 'h1', etc.
  BeforeAttributeName,        // Saw whitespace after tag name (e.g. '<div ')
  AttributeName,              // Reading attribute key (e.g. 'class')
  AfterAttributeName,         // Finished key, waiting for '='
  BeforeAttributeValue,       // Saw '=', waiting for '"' or "'"
  AttributeValueDoubleQuoted, // Inside "..."
  AttributeValueSingleQuoted, // Inside '...'
  AttributeValueUnquoted,     // Inside unquoted attribute value
  AfterAttributeValueQuoted,  // Hit closing quote, expecting space or '>'
  SelfClosingStartTag,        // Saw '/' inside tag (e.g. '<img />')
  MarkupDeclarationOpen,      // Saw '<!' (entry for comments & DOCTYPE)
  Comment,                    // Inside <!-- ... -->
  DOCTYPE                     // Inside <!DOCTYPE ...>
};

class Cursor {
private:
  std::string input;
  size_t pos = 0; // position in a unsigned integer so only positive

public:
  explicit Cursor(std::string source)
      : input(std::move(source)), pos(0) {
  } // take the input file as a inpput and put the cursor as the first position
    // of that file

  bool is_eof() const {
    return pos >= input.length();
  } // does the file ends or not

  char peek() const { // don't advance just give the character
    if (is_eof())
      return '\0';     // if ended then don't do a thing
    return input[pos]; // if not then get that element
  }

  char advance() {
    if (is_eof())
      return '\0';
    return input[pos++]; // advance and gimme the next element
  }

  void reconsume() { // when we write the tagname it doesn't get that this will
                     // be the tagname untill it reach one so let say <h1>
    // 1. < tagOpen
    // 2. h it's tagName
    // 3. 1 will actual start writting the tag name so the h is gone for good
    // 3. or it can reconcise and back then write h first then
    // 4. now it reaches the 1 and write that too
    // 5. > finally end
    if (pos > 0) {
      pos--;
    }
  }

  //  check if upcoming text matches a word (e.g. "DOCTYPE" or "--")
  // check the token match with stored thing or
  bool starts_with_case_insensitive(const std::string &prefix) const {
    if (pos + prefix.length() > input.length())
      return false;
    for (size_t i = 0; i < prefix.length(); ++i) {
      if (std::tolower(input[pos + i]) != std::tolower(prefix[i])) {
        return false;
      }
    }
    return true;
  }

  void advance_by(size_t count) {
    pos = std::min(pos + count, input.length());
  };
};

class Tokenizer {
private:
  Cursor cursor;             // curser
  State state = State::Data; // use this for the token data type finder
  Token current_token;       // current token that will be written via cursor
  std::vector<Token>
      tokens; // list of token that are gonna be apppended from token

  void emit(Token token) {
    tokens.push_back(token);
    current_token = Token{};
  }
  // Push a single text character
  void emit_character(char c) {
    Token t;
    t.type = TokenType::Character;
    t.data = std::string(1, c);
    tokens.push_back(t);
  }

public:
  explicit Tokenizer(std::string html) : cursor(std::move(html)) {}

  std::vector<Token> tokenize() {
    while (!cursor.is_eof()) {

      char c = cursor.advance();
      switch (state) {
      case State::Data:
        if (c == '<') {
          state = State::TagOpen;
        } else {
          emit_character(c);
        }
        break;
      case State::TagOpen:
        if (c == '/') { // if it end
          state = State::EndTagOpen;
        } else if (c == '!') { // only for DOCTYPE
          state = State::MarkupDeclarationOpen;
        } else if (std::isalpha(c)) {
          current_token = Token{}; // if a character , and not a whitespace then
                                   // take it as a token in a temp
          current_token.type = TokenType::StartTag;
          state = State::TagName;
          // after seeing  a character after < then
          // and  Token is a StartTag then convert this
          // one as a TagName and reconsume so we can
          // also get that chr
          cursor.reconsume(); // Reconsume so TagName gets the first letter!
        } else {
          // if used in a anormal txt then don't consider it as a token and
          // count it as a Data
          emit_character('<');
          cursor.reconsume();
          state = State::Data;
        }
        break;
      default:
        break;
      }
    }
    Token eof;
    eof.type = TokenType::EOFToken;
    emit(eof); // insert eof

    return tokens;
  }
};

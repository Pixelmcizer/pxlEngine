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
    if (!tokens.empty() && tokens.back().type == TokenType::Character) {
      tokens.back().data += c; // Append to existing token!
    } else {
      Token t;
      t.type = TokenType::Character;
      t.data = std::string(1, c);
      tokens.push_back(t);
    }
  }

public:
  explicit Tokenizer(std::string html) : cursor(std::move(html)) {}

  std::vector<Token> tokenize() {
    while (!cursor.is_eof()) { // parse the file

      char c = cursor.advance(); // the current chr after a advance this will
                                 // iterate every break
      switch (state) {
      case State::Data:
        if (c == '<') { // ohh i got a < so it means a tag
          state = State::TagOpen;
        } else {
          emit_character(c);
          // if not geetting < then just push and continue further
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
      case State::EndTagOpen:
        if (std::isalpha(c)) { // is a chr
          current_token = Token{};
          current_token.type = TokenType::EndTag;
          state = State::TagName;
          cursor.reconsume(); // found a chr , step back bruhh
                              // but keep the state as  Tag name
                              // we don't want iv instead of div
        } else if (c == '>') {
          state = State::Data;
        }
        break;

      case State::TagName:
        if (std::isspace(c)) {
          state = State::BeforeAttributeName; // if find space after a tag name
                                              // then it will think that there
                                              // will be a atr here
        } else if (c == '/') { // after tag with no atribute to play with like
                               // me and is lonely like me so no closing tag ,
                               // self closing tag ;  :
          state = State::SelfClosingStartTag;
        } else if (c == '>') { // bruhh after tagname let say "<div>"  after v
                               // there is a >
          emit(current_token);
          state = State::Data;
        } else {
          current_token.data +=
              std::tolower(c); // inserting v after di in token data
        }
        break;

      case State::BeforeAttributeName:
        if (std::isspace(c)) { // take this and wait for some actual chr or
                               // token to appear
          break;
        } else if (c == '/') { // this define that the current tag will be a
                               // self closing tag
          state = State::SelfClosingStartTag;
        } else if (c == '>') { // the current tag is done working no more thing
                               // appear in this tag
          emit(current_token);
          state = State::Data; //
        } else {
          // Prepare the attribute pair {key, value} and reconsume first char
          current_token.attributes.push_back({"", ""});
          state = State::AttributeName;
          cursor.reconsume();
        }
        break;

      case State::AttributeName:
        if (c == '=') { // now it's gonna value of that atribute after { or "
          state = State::BeforeAttributeValue;
        } else if (std::isspace(c)) { // wait for it man , may be it is just a
                                      // bool kind of atr , no need for
          state = State::AfterAttributeName;
        } else if (c == '/') { //
          state = State::SelfClosingStartTag;
        } else if (c == '>') {
          emit(current_token);
          state = State::Data;
        } else {
          current_token.attributes.back().first += std::tolower(c);
        }
        break;

      case State::AfterAttributeName:
        if (std::isspace(c)) {
          break;
        } else if (c == '=') {
          state = State::BeforeAttributeName;
        } else if (c == '/') {
          state = State::SelfClosingStartTag;
        } else if (c == '>') {
          emit(current_token);
          state = State::Data;
        } else {
          current_token.attributes.push_back({"", ""});
          state = State::AttributeName;
          cursor.reconsume();
        }
        break;

      case State::BeforeAttributeValue: {
        if (std::isspace(c)) {
          break;
        }
        if (c == '"') {
          state = State::AttributeValueDoubleQuoted;
        } else if (c == '\'') {
          state = State::AttributeValueSingleQuoted;
        } else if (c == '>') {
          emit(current_token);
          state = State::Data;
        } else {
          state = State::AttributeValueUnquoted;
          cursor.reconsume();
        }
        break;
      }

      case State::AttributeValueDoubleQuoted:
        if (c == '"') {
          // this one is after the value the closing ' " 'qoutation
          state = State::AfterAttributeValueQuoted;
        } else { // insert in the value part of the attribute
          current_token.attributes.back().second += c;
        }
        break;

      case State::AfterAttributeValueQuoted:
        if (std::isspace(c)) {
          state =
              State::BeforeAttributeName; // e.g. <div class="box" id="app"> and
                                          // waiting for another atribute so it
                                          // goes to beforeAtribute
        } else if (c == '/') {            // is selfclosing with atribute
          state = State::SelfClosingStartTag;
        } else if (c == '>') { // just ended this tag
          emit(current_token);
          state = State::Data;
        }
        break;

      case State::SelfClosingStartTag: // after / their is only 2 cases that can
                                       // be possible either it can end or it
                                       // can wait for space before end
        if (c == '>') {
          current_token.selfClosing = true;
          emit(current_token);
          state = State::Data;
        } else {
          cursor.reconsume();
          state = State::BeforeAttributeName;
        }
        break;

      case State::MarkupDeclarationOpen:
        cursor.reconsume();
        if (cursor.starts_with_case_insensitive("DOCTYPE")) {
          cursor.advance_by(7); // skip "DOCTYPE"
          current_token = Token{};
          current_token.type = TokenType::DOCTYPE;
          state = State::DOCTYPE;
        } else if (cursor.starts_with_case_insensitive("--")) {
          cursor.advance_by(2); // skip "--"
          current_token = Token{};
          current_token.type = TokenType::Comment;
          state = State::Comment;
        } else {
          state = State::Data;
        }
        break;

      case State::Comment:
        if (c == '-' && cursor.starts_with_case_insensitive("->")) {
          cursor.advance_by(2); // eat "->"
          emit(current_token);
          state = State::Data;
        } else {
          current_token.data += c;
        }
        break;

      case State::DOCTYPE:
        if (c == '>') {
          emit(current_token);
          state = State::Data;
        } else if (!std::isspace(c)) {
          current_token.data += std::tolower(c); // captures "html"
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

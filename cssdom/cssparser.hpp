// things to do
// => if has nothing cancel
// => if found whitespace remove it
// => if fount a word take it as current_style.selector untill u hit "{"
// => once hit "{" leave it and move ahead and take every thing exclude the
//  whitespace and gulp everything as a properties.name unitll u hit ":"
// => once  u hit ":" move and gulp everything as that properties.value unitll u
// hit ";"
// => then gulp everything as that properties.value unitll u hit ";"
// => once u hit ";" and then if the next is "}" then end the property if not
// then take everything as a properties.value
//  current_style.property.push_back({prop_name, trim(prop_value)});

#pragma once

// i just come to know why this pragma "once" is very imp it is bcz it make that
// when  this .hpp convert from GNU into .o file it only does this  once without
// this it will actual compile this various time

#include "stylesheet.hpp"
#include <cctype>
#include <cstddef>
#include <string>

class CSSparser {
private:
  std::string input;
  size_t pos = 0; // a non negative "size_t" int

  bool is_eof() const { return pos >= input.length(); } // did it end

  char peek() const {
    return is_eof() ? '\0' : input[pos];
  } // just smell don't eat it

  char advance() { return is_eof() ? '\0' : input[pos++]; } // smell and yeat it

  void skip_whitespace() {
    while (!is_eof() && std::isspace(peek())) {
      advance();
      // Skip spaces, tabs, and newlines
    }
  }

  std::string consume_until(
      char delimiter) { // will yeat untill it found the given thing maybe ":"
    std::string result;
    while (!is_eof() && peek() != delimiter) {
      result += advance(); // this is basically a way to get the string
    }
    return trim(result);
  }

  std::string trim(const std::string &str) const {
    size_t first =
        str.find_first_not_of(" \t\n\r"); // first one not to be a space, from "
                                          //     color    :   #fff  " trim color
                                          //     out :-{ from in the binigin
    if (first == std::string::npos) // if first is not found then return empty
      return "";
    size_t last = str.find_last_not_of(" \t\n\r"); // last one not to be a space
    return str.substr(first, (last - first + 1));
  }

public:
  explicit CSSparser(std::string source) : input(std::move(source)), pos(0) {}

  StyleSheet parse() {  // parser func of return type StyleSheet
    StyleSheet sheet;   // a var of type StyleSheet to take data from
    while (!is_eof()) { // if is ended then don't go further , it is a test case
      skip_whitespace(); // we don't like whites
      if (is_eof())      // if nothing remaining then leave the sheet
        break;
      Style current_style; // if not create a current_style a temp style of an
                           // individual style

      current_style.selector =
          consume_until('{'); // the .h1 or #h1 or h1  E.G => h1{color : red}
      if (peek() == '{')      // if incounter this then move on
        advance();

      while (!is_eof() &&
             peek() != '}') { // if found "}" nor eof then break if not then
                              // take that stuff as a name of field
        skip_whitespace();
        if (peek() == '}')
          break;
        std::string prop_name =
            consume_until(':'); // take everything as a name of a prop
        if (peek() == ':')
          advance();
        skip_whitespace();

        std::string prop_value = ""; // init of that prop_name
        while (!is_eof() && peek() != ';' && peek() != '}') {
          prop_value += advance();
        }
        if (peek() == ';')
          advance();
        if (!prop_name.empty() &&
            !prop_value.empty()) { // take everything if u don't find ";"
          current_style.property.push_back(
              {prop_name,
               trim(prop_value)}); // nd push everything into
                                   // current_style.property<string, string>[]
        }
      }
      if (peek() == '}')
        advance();
      if (!current_style.selector.empty()) {
        sheet.styles.push_back(current_style);
      }
    }
    return sheet;
  }
};

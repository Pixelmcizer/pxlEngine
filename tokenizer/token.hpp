#pragma once

#include <string>
#include <vector>

enum class TokenType {
  DOCTYPE,
  StartTag,
  EndTag,
  Comment,
  Character,
  EOFToken
};

struct Token {
  TokenType type;
  std::string data;
  std::vector<std::pair<std::string, std::string>> attributes;
  bool selfClosing = false;
  bool forceQuirks = false;
};

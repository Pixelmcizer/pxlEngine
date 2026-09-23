#pragma once

#include <string>
#include <vector>

enum class TokenType {
  DOCTYPE,   // for HTML5
  StartTag,  // < continue with a chr
  EndTag,    // < and / continue with a chr
  Comment,   // :-(
  Character, // any data other then the tag itself
  EOFToken   // File is parssed, suckfully
};

struct Token {
  TokenType type; // type
  std::string
      data; // the actuall data need to specifiy predifne for future sambhav
  std::vector<std::pair<std::string, std::string>>
      attributes; // all the atribute , need to be predefine for each predefine
                  // tag
  bool selfClosing = false; // bruhh
  bool forceQuirks = false; // this is only for DOCTYPE
};

#include "../dom/tree_builder.hpp"
#include "tokenizer.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

int main() {
  std::ifstream file("example.html");
  if (!file.is_open()) {
    file.open("tokenizer/example.html");
  }

  if (!file.is_open()) {
    std::cerr << "Error: Could not open example.html\n";
    return 1;
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  std::string html = buffer.str();

  Tokenizer tokenizer(html);
  std::vector<Token> tokens = tokenizer.tokenize();

  TreeBuilder builder;
  std::shared_ptr<Node> dom_root = builder.build(tokens);

  TreeBuilder::print_tree(dom_root);

  // How to access the stylesheet in main():
  const StyleSheet &sheet = builder.get_stylesheet();

  for (const auto &style : sheet.styles) {
    std::cout << style.selector << " {\n";
    for (const auto &prop : style.property) {
      std::cout << "  " << prop.name << ": " << prop.value << ";\n";
    }
    std::cout << "}\n\n";
  }

  return 0;
}

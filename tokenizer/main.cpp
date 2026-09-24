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

  std::cout << "\n================= DOM TREE =================\n\n";
  TreeBuilder::print_tree(dom_root);
  std::cout << "\n============================================\n";

  return 0;
}

#pragma once

#include "../cssdom/cssparser.hpp"
#include "../tokenizer/token.hpp"
#include "node.hpp"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class TreeBuilder {
private:
  std::shared_ptr<Node> document;
  std::vector<std::shared_ptr<Node>> stack;

  bool is_self_closing_element(const std::string &tag) const {
    return tag == "img" || tag == "br" || tag == "hr" || tag == "input" ||
           tag == "meta" || tag == "link";
  }

public:
  std::shared_ptr<Node> build(const std::vector<Token> &tokens) {

    document = std::make_shared<Node>();
    document->type = NodeType::Document;
    document->data = "#document";
    stack.push_back(document);

    // postFixing from vector to tree
    for (const auto &token : tokens) {
      switch (token.type) {

      case TokenType::StartTag: {
        auto element =
            std::make_shared<Node>(); // auto bcz it will assign type , as of
                                      // right now it doesn't know
        element->type = NodeType::Element; // now that  assign the type from
                                           // token to element node
        element->data = token.data;
        element->attributes = token.attributes;

        if (element->has_attribute("style")) {
          std::string inline_css =
              "* { " + element->get_attribute("style") + " }";
          CSSparser css_parser(inline_css);
          StyleSheet sheet = css_parser.parse();
          if (!sheet.styles.empty()) {
            element->styles = sheet.styles[0].property;
          }
        }

        // Append to the current open element (top of stack)
        if (!stack.empty()) {
          stack.back()->append_child(element);
        }

        // Only push to stack if it's NOT self-closing and NOT a void tag
        if (!token.selfClosing && !is_self_closing_element(token.data)) {
          stack.push_back(element);
        }
        break;
      }

      case TokenType::EndTag: {
        // Pop until we find the matching start tag
        for (int i = stack.size() - 1; i > 0; --i) {
          if (stack[i]->data == token.data) {
            while (stack.size() > i) {
              stack.pop_back();
            }
            break;
          }
        }
        break;
      }

      case TokenType::Character: {
        // Skip pure blank whitespace between tags for cleaner tree output
        bool is_all_whitespace = true;
        for (char ch : token.data) {
          if (!std::isspace(ch)) {
            is_all_whitespace = false;
            break;
          }
        }
        if (is_all_whitespace)
          break;

        // Append text node to the current open element
        if (!stack.empty()) {
          auto text_node = std::make_shared<Node>();
          text_node->type = NodeType::Text;
          text_node->data = token.data;
          stack.back()->append_child(text_node);
        }
        break;
      }

      case TokenType::Comment: {
        if (!stack.empty()) {
          auto comment_node = std::make_shared<Node>();
          comment_node->type = NodeType::Comment;
          comment_node->data = token.data;
          stack.back()->append_child(comment_node);
        }
        break;
      }

      case TokenType::DOCTYPE:
      case TokenType::EOFToken:
        break;
      }
    }

    return document;
  }

  // Pretty printer to visualize the tree
  static void print_tree(const std::shared_ptr<Node> &node, int depth = 0) {
    if (!node)
      return;

    std::string indent(depth * 2, ' ');

    if (node->type == NodeType::Document) {
      std::cout << indent << "#document\n";
    } else if (node->type == NodeType::Element) {
      std::cout << indent << "<" << node->data;
      for (const auto &attr : node->attributes) {
        std::cout << " " << attr.first;
        if (!attr.second.empty()) {
          std::cout << "=\"" << attr.second << "\"";
        }
      }
      std::cout << ">\n";
      if (!node->styles.empty()) {
        std::cout << indent << "  {styles:";
        for (const auto &prop : node->styles) {
          std::cout << " " << prop.name << ": " << prop.value << ";";
        }
        std::cout << "}\n";
      }
    } else if (node->type == NodeType::Text) {
      std::cout << indent << "\"" << node->data << "\"\n";
    } else if (node->type == NodeType::Comment) {
      std::cout << indent << "<!--" << node->data << "-->\n";
    }

    for (const auto &child : node->children) {
      print_tree(child, depth + 1);
    }
  }
};

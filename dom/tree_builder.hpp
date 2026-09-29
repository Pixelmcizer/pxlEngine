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
  bool inside_style = false;
  std::string style_buffer = "";
  StyleSheet stylesheet;

  bool is_self_closing(Tag tag) const {
    switch (tag) {
    case Tag::Img:
    case Tag::Br:
    case Tag::Hr:
    case Tag::Input:
    case Tag::Meta:
    case Tag::Link:
      return true;
    default:
      return false;
    }
  }

  std::string
  propertiesVectorToInlineString(const std::vector<Property> &property) {
    std::string properties;

    for (size_t i = 0; i < property.size(); ++i) {
      if (i > 0) {
        properties += "; ";
      }

      properties += property[i].name + ":" + property[i].value;
    }

    return properties;
  }

public:
  std::shared_ptr<Node> build(const std::vector<Token> &tokens) {
    // make_shared is a helper that create a obj with it's pointer so that we
    // can use  ->
    document = std::make_shared<Node>();
    document->type =
        NodeType::Document; // document->type resamble the meaning
                            // as the (*document).type as it refer to obj with
                            // the pointer and not the obj it self so it doesn't
                            // get confused and fumble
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

        // this was build,
        // // this block of code take class or id of that element and convert
        // into
        // // inline css for dom , i don't  know should i do this or no

        // // class
        // if (element->has_attribute("class")) {
        //   std::string class_attr = element->get_attribute("class");
        //   std::string expected_class = "." + class_attr;
        //   std::string inline_css;
        //   for (int i = 0; i < stylesheet.styles.size(); i++) {
        //     if (stylesheet.styles[i].selector == expected_class) {
        //       inline_css =
        //           propertiesVectorToInlineString(stylesheet.styles[i].property);
        //     }
        //   }
        // }

        // // id
        // if (element->has_attribute("id")) {
        //   std::string class_attr = element->get_attribute("id");
        //   std::string expected_class = "#" + class_attr;
        //   std::string inline_css;
        //   for (int i = 0; i < stylesheet.styles.size(); i++) {
        //     if (stylesheet.styles[i].selector == expected_class) {
        //       inline_css =
        //           propertiesVectorToInlineString(stylesheet.styles[i].property);
        //     }
        //   }
        // }

        // if is <style> tag then do inside_style = true so that now the
        // character tag consider if true then it will take everything inside
        // the style_buffer instead of taking it as the character and convert it
        // as a data token
        // and when it hit the token.data as style in endtag then inside_style
        // will be false

        if (token.data == "style") {
          inside_style = true;
          style_buffer = "";
        }

        // Append to the current open element (top of stack)
        if (!stack.empty()) {
          stack.back()->append_child(element);
        }

        // Only push to stack if it's NOT self-closing and NOT a void tag

        if (!token.selfClosing && !is_self_closing(string_to_tag(token.data))) {
          stack.push_back(element);
        }
        break;
      }

      case TokenType::EndTag: {
        // Pop until we find the matching start tag
        //
        //
        if (token.data == "style") {
          inside_style = false;

          CSSparser css_parser(style_buffer);
          stylesheet = css_parser.parse();
        }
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

        if (inside_style) {
          style_buffer += token.data;
          break;
        };

        // this will remain true unless a chr come and it turns it false
        bool is_all_whitespace = true;

        for (char ch : token.data) {
          //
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

  const StyleSheet &get_stylesheet() const { return stylesheet; }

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

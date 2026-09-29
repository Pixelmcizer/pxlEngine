#pragma once

#include "../cssdom/stylesheet.hpp"
#include "../dom/node.hpp"
#include "../dom/tree_builder.hpp"
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

class StyleResolver {
private:
  const StyleSheet *stylesheet = nullptr;
  std::vector<std::string> classes_split(const std::string &class_attr) {

    std::vector<std::string> classes;

    std::istringstream iss(
        class_attr);   // cretae a string stream on the basis of whitespace,
                       // cretaing streem of class string token
    std::string token; // the individual token temp

    while (iss >>
           token) { // this fuunction iss >> token increment the internal
                    // pointer of iss and assign the next token into token
      if (!token.empty()) {
        classes.push_back(token);
      }
    }

    return classes;
  } // this return classes vector

  // bool matches_selector(const std::shared_ptr<Node> &node,
  //                       const std::string &selector) {

  //   if (node->has_attribute("class")) {
  //     const std::vector<std::string> classes =
  //         classes_split(node->get_attribute("class"));
  //     for (const auto &cls : classes) {
  //       if ("." + cls == selector) {
  //         return true;
  //         break;
  //       }
  //     }
  //   } else if (node->has_attribute("id")) {
  //     const std::vector<std::string> classes =
  //         classes_split(node->get_attribute("id"));
  //     for (const auto &cls : classes) {
  //       if ("#" + cls == selector) {
  //         return true;
  //         break;
  //       }
  //     }
  //   } else if (node->data == selector) {
  //     return true;
  //   }

  //   else {
  //     return false;
  //   }
  // };
  //
  // this is for matching if this attribute is actually a tag or id or class
  bool matches_selector(const std::shared_ptr<Node> &node,
                        const std::string &selector) {
    // no unnessasary looping
    if (selector.empty() || node->type != NodeType::Element) {
      return false;
    }

    // for class selector
    if (selector.front() == '.') {
      if (!node->has_attribute("class"))
        return false;
      std::string target_class = selector.substr(1); // removes the '.'
      auto classes = classes_split(node->get_attribute("class"));
      for (const auto &cls : classes) {
        if (cls == target_class)
          return true;
      }
      return false;
    }

    // for id selector
    if (selector.front() == '#') {
      if (!node->has_attribute("id"))
        return false;
      std::string target_id = selector.substr(1); // removes the '#'
      return node->get_attribute("id") == target_id;
    }

    // 3. Tag selector e.g  "h1", predifine css
    return node->data == selector;
  }

  // this is for merging every css , if a tag is h1 has a id nd also a cls
  void merge_properties(std::vector<Property> &target,
                        const std::vector<Property> &source) {
    for (const auto &source_props : source) {
      bool already_have_css_property = false;

      // if it found any props already present in target from source
      for (auto &target_props : target) {
        if (target_props.name == source_props.name) {
          target_props.value = source_props.value;
          already_have_css_property = true;
          break;
        }
      }

      if (!already_have_css_property) {
        target.push_back(source_props);
      }
    }
  };

  // the actual use of matching and merging
  void resolve_node(const std::shared_ptr<Node> &node) {
    // priority of the styles is tag -> id/class -> inline
    //
    // if Document | Comment | Text
    if (node->type != NodeType::Element)
      return;

    // helper
    std::vector<Property> inline_css = node->styles;
    std::vector<Property> final_css_boss;

    // first try the tags
    for (const auto style : stylesheet->styles) {
      if (!style.selector.empty() && style.selector.front() != '.' &&
          style.selector.front() != '#') {
        if (matches_selector(node, style.selector)) {
          merge_properties(final_css_boss, style.property);
        };
      }
    }

    // second try tag
    for (const auto style : stylesheet->styles) {
      if (!style.selector.empty() && style.selector.front() == '.') {
        if (matches_selector(node, style.selector)) {
          merge_properties(final_css_boss, style.property);
        };
      }
    }

    // third try class
    for (const auto style : stylesheet->styles) {
      if (!style.selector.empty() && style.selector.front() == '#') {
        if (matches_selector(node, style.selector)) {
          merge_properties(final_css_boss, style.property);
        };
      }
    }

    // finaly inline
    merge_properties(final_css_boss, inline_css);
  };

  void walk_tree(const std::shared_ptr<Node> &node) {};

public:
  void resolve(const std::shared_ptr<Node> &root, const StyleSheet &sheet) {};
};

#pragma once

#include "../cssdom/stylesheet.hpp"
#include <memory>
#include <string>
#include <utility>
#include <vector>

enum class NodeType { Document, Element, Text, Comment };

enum class Tag {
  Unknown,
  Html,
  Head,
  Body,
  Div,
  P,
  H1,
  H2,
  // (self-closing) tags:
  Img,
  Br,
  Hr,
  Input,
  Meta,
  Link
};

inline Tag string_to_tag(const std::string &str) {
  if (str == "html")
    return Tag::Html;
  if (str == "head")
    return Tag::Head;
  if (str == "body")
    return Tag::Body;
  if (str == "div")
    return Tag::Div;
  if (str == "p")
    return Tag::P;
  if (str == "h1")
    return Tag::H1;
  if (str == "h2")
    return Tag::H2;
  if (str == "img")
    return Tag::Img;
  if (str == "br")
    return Tag::Br;
  if (str == "hr")
    return Tag::Hr;
  if (str == "input")
    return Tag::Input;
  if (str == "meta")
    return Tag::Meta;
  if (str == "link")
    return Tag::Link;
  return Tag::Unknown; // Fallback
}

struct Node {
  NodeType type;
  std::string data;
  std::vector<std::pair<std::string, std::string>> attributes;
  std::vector<Property> styles;

  Node *parent = nullptr; // by default for the firt elent it has to be null,
                          // bcz it doesn't have any parent node
  std::vector<std::shared_ptr<Node>> children;
  void append_child(std::shared_ptr<Node> child) {
    child->parent = this;
    children.push_back(child);
  };

  //  this will return that is it <div> or <div style={}>
  bool has_attribute(const std::string &key) const {
    for (const auto &attr : attributes) {
      if (attr.first == key)
        return true;
    }
    return false;
  }

  //  this will return the atrribute with key key = "src" | "class" | "href"
  //  .....
  std::string get_attribute(const std::string &key) const {

    for (const auto &attr :
         attributes) { // this will loop through each and every attribute
      if (attr.first == key)
        return attr.second;
    }
    return "";
  }

  // get the style for it of what property we give
  std::string get_style(const std::string &property_name) const {
    for (const auto &prop : styles) {
      if (prop.name == property_name)
        return prop.value;
    }
    return "";
  }
};

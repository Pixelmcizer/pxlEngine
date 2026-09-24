#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>

enum class NodeType { Document, Element, Text, Comment };

struct Node {
  NodeType type;
  std::string data;
  std::vector<std::pair<std::string, std::string>> attributes;
  Node *parent = nullptr; // by default for the firt elent it has to be null,
                          // bcz it doesn't have any parent node
  std::vector<std::shared_ptr<Node>> children;
  void append_child(std::shared_ptr<Node> child) {
    child->parent = this;
    children.push_back(child);
  };
};

#pragma once

#include <string>
#include <vector>

struct Property {    // a single property let say width : "69px"
  std::string name;  // name of the property
  std::string value; // value of the property
};

struct Style { // it can be a class, an id, or a direct style block
  std::string selector;
  std::vector<Property> property;
};
// eg
//
// h1 {
//  fontsize : "64px"
//  }
//
// .h1 {
//  fontsize : "64px"
//  }
//
// #h1 {
//  fontsize : "64px"
//  }

struct StyleSheet { // bruhh don't need to discribe this man
  std::vector<Style> styles;
};

#include <cassert>
#include "terrain.h"

// Constructor
Terrain::Terrain()
  : ttype(PLAIN) {}

std::string Terrain::getSymbol() {
  switch (ttype) {
  case PLAIN:
      return "  ";
  case OCEAN:
    return "~~";
  case MOUNTAIN:
    return "/\\";
  case WATER:
    return "\\/";
  default:
    break;
  }

  // assert(false);
  return "";
}

// 设置类型
void Terrain::setTtype(std::string t){
  if (t == "O") {
    ttype = OCEAN;
  } else if (t == "M") {
    ttype = MOUNTAIN;
  } else if(t=="P"){
    ttype = PLAIN;
  } else if(t=="W"){
    ttype = WATER;
  }
}
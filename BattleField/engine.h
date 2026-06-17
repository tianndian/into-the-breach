#ifndef ENGINE_H_INCLUDED
#define ENGINE_H_INCLUDED

#include <iostream>
#include "field.h"

// display mode used in function displayField
enum dp_mode {
  DP_DEFAULT,DP_USE, DP_MOVE,DP_ATTACK,
};

// load terrains and units into field
void loadMap(std::istream& is, Field& field);

// Main loop for playing the game
void play(Field& field, std::istream& is, std::ostream& os);
//检查胜利
bool checkwin(Field& field,std::ostream& os);
//玩家回合
void playerturn(Field& field ,std::istream& is,std::ostream& os);
//ai回合
void aiturn(Field& field,std::ostream& os);
//展示战场
void displayField(std::ostream& os, const Field& field,
                  const Grid<bool>& grd = Grid<bool>(), dp_mode dp = DP_DEFAULT);

#endif // ENGINE_H_INCLUDED
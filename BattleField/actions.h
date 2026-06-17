#ifndef ACTIONS_H_INCLUDED
#define ACTIONS_H_INCLUDED

/******* Actions of Units ********/

#include <vector>
#include "field.h"


/** Actions **/
enum Action {SKIP,MOVE,ATTACK,};

/** Attack Types **/
enum AttackType {CLOSE, FAR };

// Get actions that can be performed by a unit
std::vector<Action> getActions(Unit* u);

// Check if there is only SKIP
bool isAllSkip(const std::vector<Action>& acts);


//移动单位
void moveUnit(Field& field, Unit* u, int trow, int tcol);
//打击单位
void attackUnit(Field& field, Unit* u, Unit* tu);
//打击地形
void attackTerrain(Field& field,Unit* u,int trow,int tcol);
//击退判定
void jitui(Field& field ,Unit* u,Unit* tu);
//地形伤害判定
void dx_shanghai(Field& field,Unit* tu,int trow,int tcol);
//打击伤害判定
void dj_shanghai(Field& field,Unit* u,Unit* tu);
//碰撞伤害判定
void pz_shanghai(Field& field,Unit* uer,Unit*uee);
//缴械效果判定
void jiaoxie(Field& field ,Unit* u,Unit* tu);
//死亡判定
void isdie(Field& field,Unit* tu);
/** Selection **/

// Result of selecting units
enum SelectUResult {SELECTU_SUCCESS, SELECTU_NO_UNIT,
  SELECTU_WRONG_SIDE, SELECTU_NO_ACTABLE};

// Select a unit and return a value
// Return false if I/O failed
// Otherwise, return a message for selection together with the unit
// SELECTU_SUCCESS:     Succeed in selecting a unit
// SELECTU_NO_UNIT:     no unit at (row, col)
// SELECTU_WRONG_SIDE:  Unit at (row, col) is not on our side
// SELECTU_NO_ACTABLE:  no more actable units in this turn
SelectUResult selectUnit(const Field& field, bool side,
                int row, int col, Unit*& u);


#endif // ACTIONS_H_INCLUDED

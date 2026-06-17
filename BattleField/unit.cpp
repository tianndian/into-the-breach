#include <string>
#include <cassert>
#include "unit.h"

using namespace std;

// Constructor
Unit::Unit(UnitType t, bool sd, int row, int col)
    : type(t), side(sd), urow(row), ucol(col)
    {
        switch (type)
        {
        case SOLDIER:
            hp=2;
            break;
        case TANK:
            hp=3;
            break;
        case BEE:
            hp=3;
            break;
        case FIGTERJET:
            hp=2;
            break;
        case HYDRALISK:
            hp=1;
            break;
        default:
            hp=0;
            break;
        }
        mable=1;
        aable=1;
        usable=1;
        jiaoxie=0;
    }

// Get the symbol of the unit
string Unit::getSymbol() const
{
    switch (type)
    {
    case SOLDIER:
        return "S";
        break;
    case TANK:
        return "T";
        break;
    case BEE:
        return "b";
        break;
    case FIGTERJET:
        return "F";
        break;
    case HYDRALISK:
        return "h";
        break;
    default:
        break;
    }
    return "";
}

// Get the coordinate of the current unit
int Unit::getRow() const
{
    return urow;
}

int Unit::getCol() const
{
    return ucol;
}

// Set the coordinates
void Unit::setCoord(int row, int col)
{
    urow = row;
    ucol = col;
}

//Set the type
void Unit::setType(std::string u){
    if(u=="S"){
        type=SOLDIER;
    }else if(u=="T"){
        type=TANK;
    }else if(u=="B"){
        type=BEE;
    }else if(u=="F"){
        type=FIGTERJET;
    }else if(u=="H"){
        type=HYDRALISK;
    }
}

// 已改
void Unit::move(int row, int col) {
    setCoord(row, col);
}

bool Unit::getSide() const
{
    return side;
}

// Get movement point
int Unit::getMovPoints() const
{
    switch (type)
    {
    case SOLDIER:
        return 3;
        break;
    case TANK:
        return 2;
        break;
    case BEE:
        return 4;
        break;
    case FIGTERJET:
        return 5;
        break;
    case HYDRALISK:
        return 3;
        break;
    default:
        return 0;
        break;
    }
}

//查询血量
int Unit::getHp() const
{
    return hp;
}

//修改血量
void Unit::setHp(int atk){
    hp-=atk;
}

//查询攻击力
int Unit::getAtk() const
{
        switch (type)
    {
    case SOLDIER:
        return 1;
        break;
    case TANK:
        return 1;
        break;
    case BEE:
        return 2;
        break;
    case FIGTERJET:
        return 2;
        break;
    case HYDRALISK:
        return 1;
        break;
    default:
        return 0;
        break;
    }
}

void Unit::urenew(){
    mable=1;
    aable=1;
    usable=1;
    if(jiaoxie>0) jiaoxie--;
}
//可使用
bool Unit::getUsable() const{
    return usable;
}

//可移动
bool Unit::getMable() const{
    return mable;
}
void Unit::setMable(){
    mable=!mable;
    usable=(aable||mable);
}

//可攻击
bool Unit::getAable() const{
    return aable && !jiaoxie;
}

void Unit::setAable(){
    aable=!aable;
    usable=(aable||mable);
}

bool Unit::getJiaoxie() const{
    return jiaoxie>0;
}
void Unit::setJiaoxie(int it){
    jiaoxie=it;
}
#include <cassert>
#include "field.h"

// Constructor
Field::Field(int h, int w)
    : units(h, w), terrains(h, w) {}


// Destructor
// Reclaim all the units
Field::~Field()
{
    for (size_t i = 0; i < units.numRows(); i++)
    for (size_t j = 0; j < units.numCols(); j++)
        if (units[i][j] != nullptr)
            delete units[i][j];
}

// Get the height of the field
size_t Field::getHeight() const
{
    return units.numRows();
}

// Get the width of the field
size_t Field::getWidth() const
{
    return units.numCols();
}

// Get the unit at row and col
Unit* Field::getUnit(int row, int col) const
{
    assert (units.inBounds(row, col));

    return units[row][col];
}

//设置unit
void Field::setUnit(int row,int col,std::string u){
    assert (units.inBounds(row,col));
    if(units[row][col]==nullptr){
        if(u=="S"){
            units[row][col]=new Unit(SOLDIER,true,row,col);
        }else if(u=="T"){
            units[row][col]=new Unit(TANK,true,row,col);
        }else if(u=="B"){
            units[row][col]=new Unit(BEE,false,row,col);
        }else if(u=="F"){
            units[row][col]=new Unit(FIGTERJET,true,row,col);
        }else if(u=="H"){
            units[row][col]=new Unit(HYDRALISK,false,row,col);
        }
    }
    else units[row][col]->setType(u);
}
void Field::deleteUnit(Unit* u){
    int row=u->getRow(),col=u->getCol();
    assert(units.inBounds(row,col));
    if(units[row][col]!=nullptr){
        delete units[row][col];
        units[row][col]=nullptr;
    }
}

// Get the terrain at row and col
Terrain Field::getTerrain(int row, int col) const
{
    return terrains[row][col];
}

//设置terrain
void Field::setTerrain(int row,int col,std::string t){
    assert (terrains.inBounds(row,col));
    terrains[row][col].setTtype(t);
}

bool Field::moveUnit(int srow, int scol, int trow, int tcol)
{
    assert (units.inBounds(srow, scol));
    assert (units.inBounds(trow, tcol));

    if (srow == trow && scol == tcol) return true;
    if (units[trow][tcol] != nullptr) return false;
    units[trow][tcol] = units[srow][scol];
    units[trow][tcol]->setCoord(trow, tcol);
    units[srow][scol] = nullptr;
    return true;
}
//刷新玩家方
bool Field::renew(){
    int h=getHeight();
    int w=getWidth();
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            Unit* it=getUnit(i,j);
            if(it!=nullptr && it->getSide()){
                it->urenew();
                if(it->getJiaoxie()){
                    it->setAable();
                    it->setJiaoxie(false);
                }
            }
        }
    }
    return true;
}
#ifndef FIELD_H_INCLUDED
#define FIELD_H_INCLUDED

#include "Grid.h"
#include "terrain.h"
#include "unit.h"

/* Battle field */
class Field {
public:
    // Constructor
    Field(int h, int w);
    // Destructor
    ~Field();

    // Get the height and width of the field
    size_t getHeight() const;
    size_t getWidth() const;

    // Get the unit at row and col
    Unit* getUnit(int row, int col) const;
    //设置unit at row ans col
    void setUnit(int row,int col,std::string u);
    void deleteUnit(Unit* u);

    // Get the terrain at row and col
    Terrain getTerrain(int row, int col) const;
    //设置terrain at row and col
    void setTerrain(int row,int col,std::string t);

    // Move a unit to a different coordinate
    // Return false if the target coordinate is already occupied
    bool moveUnit(int srow, int scol, int trow, int tcol);

    bool renew();

private:
    // Store the units
    Grid<Unit*> units;
    // Store the terrains
    Grid<Terrain> terrains;
};

#endif // FIELD_H_INCLUDED

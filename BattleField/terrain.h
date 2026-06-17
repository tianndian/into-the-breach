#ifndef TERRAIN_H_INCLUDED
#define TERRAIN_H_INCLUDED

#include <string>

// TerrainType
enum TerrainType {PLAIN, MOUNTAIN, OCEAN, WATER};

class Terrain {
public:
    Terrain();

    std::string getSymbol();
    //设置类型
    void setTtype(std::string t);
    //返回类型
    TerrainType getTtype(){
        return ttype;
    }

private:
    TerrainType ttype;
};

#endif // TERRAIN_H_INCLUDED

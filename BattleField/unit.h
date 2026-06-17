#ifndef UNITS_H_INCLUDED
#define UNITS_H_INCLUDED

#include <string>

/* Type of Units */
enum UnitType {SOLDIER,TANK,BEE,FIGTERJET,HYDRALISK};

/* Class for units */
class Unit {
public:
    Unit(UnitType u, bool sd, int row, int col);

    // UnitType information
    std::string getSymbol() const;

    // Get the coordinate of the current unit
    int getRow() const;
    int getCol() const;

    // Set the coordinates
    void setCoord(int row, int col);
    //设置类型
    void setType(std::string u);
    // unit performs move action
    void move(int row, int col);

    // Check which side the unit belongs to
    bool getSide() const;

    // Get movement point, which depends on unit type
    int getMovPoints() const;
    //血量
    int getHp() const;
    void setHp(int atk);
    //攻击力
    int getAtk() const;
    //可使用
    void urenew();
    bool getUsable() const;
    //可移动
    bool getMable() const;
    void setMable();
    //可攻击
    bool getAable() const;
    void setAable();
    bool getJiaoxie() const;
    void setJiaoxie(int it);
private:
    UnitType type;
    bool side;
    int urow, ucol;
    int hp;
    bool usable;
    bool mable;
    bool aable;
    int jiaoxie;
};

#endif // UNITS_H_INCLUDED

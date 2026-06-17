#include "actions.h"
#include "unit.h"
#include <cmath>
#include <cassert>
#include <vector>
using namespace std;

// Get actions that can be performed by a unit
vector<Action> getActions(Unit* u)
{
    vector<Action> acts;
    acts.push_back(MOVE);
    acts.push_back(ATTACK);
    acts.push_back(SKIP);
    return acts;
}

// Check if there is only skip
bool isAllSkip(const vector<Action>& acts)
{
    for (size_t i = 0; i < acts.size(); i++)
        if (acts[i] != SKIP)
            return false;
    return true;
}

//移动单位
void moveUnit(Field& field, Unit* u, int trow, int tcol)
{
    assert(u != NULL);
    int srow = u->getRow();
    int scol = u->getCol();

    assert(field.getUnit(srow, scol) == u);
    assert(field.moveUnit(srow, scol, trow, tcol));
}
//打击地形
void attackTerrain(Field& field,Unit* u,int trow,int tcol){
    string syp=u->getSymbol();
    if(syp=="T"){
        TerrainType ttype=field.getTerrain(trow,tcol).getTtype();
        if(ttype==MOUNTAIN){
            field.setTerrain(trow,tcol,"P");
        }
    }else if(syp=="F"){
        // BattleMech splash on empty cell
        vector<int> r={0,0,1,-1};
        vector<int> c={1,-1,0,0};
        for(int i=0;i<4;i++){
            int x=trow+r[i],y=tcol+c[i];
            if(x>=0&&x<8&&y>=0&&y<8){
                Unit* splash=field.getUnit(x,y);
                if(splash!=nullptr){
                    int dx=x-trow, dy=y-tcol;
                    int px=x, py=y;
                    if(dx==0 && dy>0) py=y+1;
                    else if(dx==0 && dy<0) py=y-1;
                    else if(dy==0 && dx>0) px=x+1;
                    else if(dy==0 && dx<0) px=x-1;
                    else continue;
                    if(px<0||px>=8||py<0||py>=8) continue;
                    Unit* obs=field.getUnit(px,py);
                    if(obs!=nullptr) pz_shanghai(field,splash,obs);
                    else dx_shanghai(field,splash,px,py);
                }
            }
        }
    }
}
//打击单位(仅仅在己方回合)
void attackUnit(Field& field, Unit* u, Unit* tu){
    assert(u !=nullptr);
    assert(tu!=nullptr);
    int srow = u->getRow();
    int scol = u->getCol();
    string syp=u->getSymbol();
    if(syp=="S"){
        dj_shanghai(field,u,tu);
    }else if(syp=="T"){
        int tu_r=tu->getRow(),tu_c=tu->getCol();
        jitui(field,u,tu);
        // tu might have been deleted by jitui collision; verify it survived
        bool tu_ok=false;
        int dr5[5]={0,0,0,1,-1},dc5[5]={0,1,-1,0,0};
        for(int k=0;k<5&&!tu_ok;k++){
            int r=tu_r+dr5[k],c=tu_c+dc5[k];
            if(r>=0&&r<(int)field.getHeight()&&c>=0&&c<(int)field.getWidth())
                if(field.getUnit(r,c)==tu) tu_ok=true;
        }
        if(tu_ok) dj_shanghai(field,u,tu);
    }else if(syp=="b"){
        dj_shanghai(field,u,tu);
    }else if(syp=="F"){
        int trow=tu->getRow(),tcol=tu->getCol();
        dj_shanghai(field,u,tu);
        // Splash always fires from original target position
        // (main target might be dead, but splash still happens)
        vector<int> r={0,0,1,-1};
        vector<int> c={1,-1,0,0};
        for(int i=0;i<4;i++){
            int x=trow+r[i],y=tcol+c[i];
            if(x>=0&&x<8&&y>=0&&y<8){
                Unit* splash=field.getUnit(x,y);
                if(splash!=nullptr){
                    // Push splash away from target's original position
                    int dx=x-trow, dy=y-tcol;
                    int px=x, py=y;
                    if(dx==0 && dy>0) py=y+1;
                    else if(dx==0 && dy<0) py=y-1;
                    else if(dy==0 && dx>0) px=x+1;
                    else if(dy==0 && dx<0) px=x-1;
                    else continue;
                    if(px<0||px>=8||py<0||py>=8) continue;
                    Unit* obs=field.getUnit(px,py);
                    if(obs!=nullptr) pz_shanghai(field,splash,obs);
                    else dx_shanghai(field,splash,px,py);
                }
            }
        }
    }else if(syp=="h"){
        int tu_r=tu->getRow(),tu_c=tu->getCol();
        jitui(field,u,tu);
        // tu might have been deleted by jitui collision; verify it survived
        bool tu_ok=false;
        int dr5[5]={0,0,0,1,-1},dc5[5]={0,1,-1,0,0};
        for(int k=0;k<5&&!tu_ok;k++){
            int r=tu_r+dr5[k],c=tu_c+dc5[k];
            if(r>=0&&r<(int)field.getHeight()&&c>=0&&c<(int)field.getWidth())
                if(field.getUnit(r,c)==tu) tu_ok=true;
        }
        if(tu_ok){
            dj_shanghai(field,u,tu);
            jiaoxie(field,u,tu);
        }
    }
}
//死亡判定
void isdie(Field& field,Unit* tu){
    int tu_hp=tu->getHp();
    if(tu_hp<=0){
        field.deleteUnit(tu);
    }
}
//打击伤害判定
void dj_shanghai(Field& field,Unit* u,Unit* tu){
    int atk=u->getAtk();
    // BattleMech: heal friendly units, damage enemies
    if(u->getSymbol()=="F" && tu->getSide()){
        tu->setHp(-atk);   // hp -= (-atk) = hp + atk → heal
    } else {
        tu->setHp(atk);    // hp -= atk → damage
    }
    isdie(field,tu);
}
//碰撞伤害判定
void pz_shanghai(Field& field,Unit* uer,Unit* uee){
    uer->setHp(1);
    uee->setHp(1);
    isdie(field,uer);
    isdie(field,uee);
}
//地形伤害
void dx_shanghai(Field& field,Unit* tu,int trow,int tcol){
    Terrain t=field.getTerrain(trow,tcol);
    TerrainType ttype=t.getTtype();
    switch (ttype)
    {
    case PLAIN:
        moveUnit(field,tu,trow,tcol);
        break;
    case MOUNTAIN:
        tu->setHp(1);
        field.setTerrain(trow,tcol,"P");
        isdie(field,tu);
        break;
    case OCEAN:
        if(tu->getSymbol()=="S" || tu->getSymbol()=="T" || tu->getSymbol()=="h"){
            tu->setHp(tu->getHp());
            isdie(field,tu);
        }else if(tu->getSymbol()=="b" || tu->getSymbol()=="F"){
            moveUnit(field,tu,trow,tcol);
        }
        break;
    case WATER:
        // Water walkable for land, blocked for air — push fails, no damage
        if(tu->getSymbol()!="b" && tu->getSymbol()!="F"){
            moveUnit(field,tu,trow,tcol);
        }
        break;
    default:
        break;
    }
}
//击退判定
void jitui(Field& field ,Unit* au,Unit* tu){
    int arow=au->getRow(),acol=au->getCol();
    int trow=tu->getRow(),tcol=tu->getCol();
    if(arow-trow==0){
        if(acol<tcol){
            if(tcol+1>=field.getWidth()){
                return;
            }else if(field.getUnit(trow,tcol+1)!=nullptr){
                pz_shanghai(field,tu,field.getUnit(trow,tcol+1));
            }else {
                dx_shanghai(field,tu,trow,tcol+1);
            }
        }else if(acol>tcol){
            if(tcol-1<0){
                return;
            }else if(field.getUnit(trow,tcol-1)!=nullptr){
                pz_shanghai(field,tu,field.getUnit(trow,tcol-1));
            }else {
                dx_shanghai(field,tu,trow,tcol-1);
            }
        }

    }else if(acol-tcol==0){
        if(arow<trow){
            if(trow+1>=field.getHeight()){
                return;
            }else if(field.getUnit(trow+1,tcol)!=nullptr){
                pz_shanghai(field,tu,field.getUnit(trow+1,tcol));
            }else {
                dx_shanghai(field,tu,trow+1,tcol);
            }
        }else if(arow>trow){
            if(trow-1<0){
                return;
            }else if(field.getUnit(trow-1,tcol)!=nullptr){
                pz_shanghai(field,tu,field.getUnit(trow-1,tcol));
            }else {
                dx_shanghai(field,tu,trow-1,tcol);
            }
        }
    }
}
//缴械
void jiaoxie(Field& field,Unit* u,Unit* tu){
    if(u->getSymbol()=="h" && tu!=nullptr){
        tu->setJiaoxie(2);  // disarmed for one full turn
    }
}
// Select unit
SelectUResult selectUnit(const Field& field, bool side, int row, int col, Unit*& u)
{
    u = field.getUnit(row, col);
    if (u == nullptr)
        return SELECTU_NO_UNIT;
    if (u->getSide() != side)
        return SELECTU_WRONG_SIDE;

    return SELECTU_SUCCESS;
}

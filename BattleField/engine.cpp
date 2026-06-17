#include <iomanip>
#include <vector>
#include "engine.h"
#include "terrain.h"
#include "unit.h"
#include "actions.h"
#include "algorithms.h"

using namespace std;

void printHLine(ostream& os, int n);
string getDpSymbol(dp_mode dp);
Grid<int> getFieldCosts(const Field& field, Unit* u);
bool performMove(ostream& os, istream& is, Field& field, Unit* u);
bool performAttack(ostream& os,istream& is,Field& field ,Unit* u);
bool performAction(Field& field, istream& is, ostream& os, Unit* u, Action act);
bool performUse(ostream& os, istream& is, Field& field);

void loadMap(std::istream& is, Field& field) {
    int nt,nu; is>>nt>>nu;
    while(nt--){ int r,c; string t; is>>r>>c>>t; field.setTerrain(r,c,t); }
    while(nu--){ int r,c; string u; is>>r>>c>>u; field.setUnit(r,c,u); }
}

void play(Field& field, istream& is, ostream& os)
{
	while (true)
	{
		displayField(os, field);
        bool come=checkwin(field,os);
        if(come) break;
        if (!is) break;
        playerturn(field,is,os);
        aiturn(field,os);
	}
}

bool checkwin(Field& field,std::ostream& os){
    int mark=0,h=field.getHeight(),w=field.getWidth();
    for(int i=0;i<h && !mark;i++)
        for(int j=0;j<w && !mark;j++){
            Unit* it=field.getUnit(i,j);
            if(it!=nullptr && !it->getSide()) mark=1;
        }
    if(mark){
        int biaoji=0;
        for(int i=0;i<h && !biaoji;i++)
            for(int j=0;j<w && !biaoji;j++){
                Unit* it=field.getUnit(i,j);
                if(it!=nullptr && it->getSide()) biaoji=1;
            }
        if(biaoji) return false;
        else { os<<"Failed"<<endl; return true; }
    }else { os<<"Won"<<endl; return true; }
}

bool chackplay(Field& field){
    int h=field.getHeight(),w=field.getWidth();
    for(int i=0;i<h;i++)
        for(int j=0;j<w;j++){
            Unit* it=field.getUnit(i,j);
            if(it!=nullptr && it->getSide()) return true;
        }
    return false;
}

void aiturn(Field& field,std::ostream& os){
    int h=field.getHeight(),w=field.getWidth();
    // Reset enemy units at start of AI turn
    for(int i=0;i<h;i++)
        for(int j=0;j<w;j++){
            Unit* it=field.getUnit(i,j);
            if(it!=nullptr && !it->getSide()) it->urenew();
        }
    for(int i=h-1;i>=0;i--)
        for(int j=w-1;j>=0;j--){
            Unit* it=field.getUnit(i,j);
            if(it==nullptr || it->getSide()) continue;
            if(!it->getUsable()) continue;     // your usable check: skip double-processing
            if(!chackplay(field)) continue;
            int ai_x=it->getRow(),ai_y=it->getCol();
            int play_x,play_y,dis=100;
            Grid<bool> grd=searchReachable(getFieldCosts(field,it),it->getRow(),it->getCol(),it->getMovPoints());
            for(int m=0;m<h;m++)
                for(int n=0;n<w;n++){
                    Unit* mid=field.getUnit(m,n);
                    if(mid!=nullptr && mid->getSide())
                        for(int x=0;x<h;x++)
                            for(int y=0;y<w;y++)
                                if(grd[x][y] && abs(m-x)+abs(n-y)<dis){
                                    dis=abs(m-x)+abs(n-y);
                                    ai_x=x; ai_y=y; play_x=m; play_y=n;
                                }
                }
            moveUnit(field,it,ai_x,ai_y);
            // your attack logic: scan attackable cells after moving
            Grid<bool> atk_grd=searchAttackable(field,field.getUnit(ai_x,ai_y));
            Unit* target=nullptr;
            for(int m=0;m<h&&!target;m++)
                for(int n=0;n<w&&!target;n++)
                    if(atk_grd[m][n]){
                        Unit* tu=field.getUnit(m,n);
                        if(tu!=nullptr && tu->getSide()) target=tu;
                    }
            if(target) attackUnit(field,field.getUnit(ai_x,ai_y),target);
            it->setMable(); it->setAable();
        }
    // Water terrain damage
    Grid<int> waterDmg(h,w,0);
    for(int i=0;i<h;i++) for(int j=0;j<w;j++)
        if(field.getTerrain(i,j).getTtype()==WATER)
            for(int r=0;r<h;r++) for(int c=0;c<w;c++){
                int dr=abs(i-r),dc=abs(j-c);
                if(dr<=2 && dc<=2) waterDmg[r][c]++;
            }
    for(int i=0;i<h;i++) for(int j=0;j<w;j++)
        if(waterDmg[i][j]>0){
            Unit* tu=field.getUnit(i,j);
            if(tu!=nullptr){ tu->setHp(waterDmg[i][j]); if(tu->getHp()<=0) field.deleteUnit(tu); }
        }
}

void playerturn(Field& field ,istream& is,ostream& os){
    bool key=field.renew();
    while(key){
        int mark=0;
        for(int i=0;i<field.getHeight()&&!mark;i++)
            for(int j=0;j<field.getWidth()&&!mark;j++){
                Unit* it=field.getUnit(i,j);
                if(it!=nullptr && it->getSide() && it->getUsable()) mark=1;
            }
        if(!mark){ os<<"No more actable units."<<endl; break; }
        performUse(os,is,field);
        os<<"End this turn (y,n)?"<<endl;
        char item; is>>item;
        if(!is) return;
        if(item=='y') break;
        else if(item=='n'){
            int urow,ucol;
            while(true){
                os<<"Please select a unit:"<<endl;
                is>>urow>>ucol; if(!is) return;
                if(field.getUnit(urow,ucol)==nullptr){ os<<"No unit at ("<<urow<<", "<<ucol<<")!"<<endl; continue; }
                if(!field.getUnit(urow,ucol)->getSide()){ os<<"Unit at ("<<urow<<", "<<ucol<<") is an enemy!"<<endl; continue; }
                if(!field.getUnit(urow,ucol)->getUsable()){ os<<"Unit at ("<<urow<<", "<<ucol<<") is not actable!"<<endl; continue; }
                break;
            }
            int op=1,op_1=0,op_2=0;
            Unit* u=field.getUnit(urow,ucol);
            if(u->getMable()){ op_1=op++; os<<op_1<<".Move"<<" "; }
            if(u->getAable()){ op_2=op++; os<<op_2<<".Attack"<<" "; }
            os<<op<<".Skip "<<endl;
            int choice;
            while(true){
                os<<"Select your action:"<<endl;
                is>>choice; if(!is) return;
                if((choice!=op_1&&choice!=op_2&&choice!=op)||choice==0){ os<<"Invalid action!"<<endl; continue; }
                if(choice==op_1){
                    u->setMable(); int row,col; performAction(field,is,os,u,MOVE);
                    while(true){
                        os<<"Please enter your destination:"<<endl;
                        is>>row>>col; if(!is) return;
                        Grid<bool> grd=searchReachable(getFieldCosts(field,u),u->getRow(),u->getCol(),u->getMovPoints());
                        if(row>=8||col>=8||row<0||col<0||!grd[row][col]){ os<<"Not a valid destination"<<endl; continue; }
                        moveUnit(field,u,row,col); break;
                    }
                    break;
                }else if(choice==op_2){
                    u->setAable(); int row,col; performAction(field,is,os,u,ATTACK);
                    while(true){
                        os<<"Please enter your target:"<<endl;
                        is>>row>>col; if(!is) return;
                        Grid<bool> grd=searchAttackable(field,u);
                        if(row>=8||col>=8||row<0||col<0||!grd[row][col]){ os<<"Not a valid target"<<endl; continue; }
                        if(field.getUnit(row,col)!=nullptr) attackUnit(field,u,field.getUnit(row,col));
                        else attackTerrain(field,u,row,col);
                        break;
                    }
                    break;
                }else if(choice==op) break;
            }
        }
    }
}

void displayField(ostream& os, const Field& field, const Grid<bool>& grd, dp_mode dp)
{
    int h=field.getHeight(),w=field.getWidth(); string ds=getDpSymbol(dp);
    os<<endl<<"  ";
    for(int i=0;i<w;i++) os<<setw(3)<<i<<" ";
    os<<endl; printHLine(os,w);
    for(int i=0;i<h;i++){ os<<setw(2)<<i;
        for(int j=0;j<w;j++){ os<<'|'; const Unit* u=field.getUnit(i,j); Terrain t=field.getTerrain(i,j);
            string sym; int wd=3;
            if(grd.inBounds(i,j)&&grd[i][j]){ os<<setw(1)<<ds; wd--; }
            if(u!=nullptr){ sym+=u->getSymbol(); sym+=to_string(u->getHp()); }
            else sym+=t.getSymbol();
            os<<setw(wd)<<sym;
        }
        os<<'|'<<endl; printHLine(os,w);
    }
    os<<endl;
}

void printHLine(ostream& os,int n){ os<<"  "; for(int i=0;i<n;i++) os<<"+---"; os<<"+"<<endl; }
string getDpSymbol(dp_mode dp){ switch(dp){ case DP_USE: return "+"; case DP_MOVE: return "."; case DP_ATTACK: return "*"; default: return " "; } }

bool performAction(Field& field,istream& is,ostream& os,Unit* u,Action act){
    switch(act){ case MOVE: return performMove(os,is,field,u); case ATTACK: return performAttack(os,is,field,u); case SKIP: return true; default: return false; }
}
bool performUse(ostream& os,istream& is,Field& field){ displayField(os,field,searchUse(field),DP_USE); return true; }
bool performMove(ostream& os,istream& is,Field& field,Unit* u){ displayField(os,field,searchReachable(getFieldCosts(field,u),u->getRow(),u->getCol(),u->getMovPoints()),DP_MOVE); return true; }
bool performAttack(ostream& os,istream& is,Field& field,Unit* u){ displayField(os,field,searchAttackable(field,u),DP_ATTACK); return true; }

Grid<int> getFieldCosts(const Field& field, Unit* u){
    int h=field.getHeight(),w=field.getWidth(); Grid<int> costs(h,w);
    for(int i=0;i<h;i++) for(int j=0;j<w;j++){
        if(i==u->getRow()&&j==u->getCol()) costs[i][j]=0;
        else if(field.getUnit(i,j)!=nullptr) costs[i][j]=100;
        else if(u->getSymbol()=="S"||u->getSymbol()=="T"||u->getSymbol()=="h")
            switch(field.getTerrain(i,j).getTtype()){
                case PLAIN: costs[i][j]=1; break;
                case MOUNTAIN: case OCEAN: costs[i][j]=100; break;
                case WATER: costs[i][j]=1; break;
                default: break;
            }
        else if(u->getSymbol()=="b"||u->getSymbol()=="F")
            switch(field.getTerrain(i,j).getTtype()){
                case PLAIN: case OCEAN: costs[i][j]=1; break;
                case MOUNTAIN: costs[i][j]=100; break;
                case WATER: costs[i][j]=100; break;
                default: break;
            }
    }
    return costs;
}

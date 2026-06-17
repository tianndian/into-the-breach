#include "algorithms.h"
#include <vector>
#include "Grid.h"
#include <cassert>

using namespace std;

// Data structure for storing squares during path finding
struct SearchSquare {
    SearchSquare(int r, int c, int p)
        : row(r), col(c), pts(p)
    {}

    int row;
    int col;
    int pts;

    //friend std::ostream& operator<< (std::ostream& out, const SearchSquare& sqr);
};

/*
ostream& operator<<(ostream& os, const SearchSquare& sqr)
{
    os << "[row = " << sqr.row << ", col = " << sqr.col << ", mvpt = " << sqr.pts << "]";
    return os;
}
*/

// Find the square at (row, col)
SearchSquare* findSquare(vector<SearchSquare>& squares, int row, int col)
{
    for (size_t i = 0; i < squares.size(); i++) {
        SearchSquare& sqr = squares[i];
        if (sqr.row == row && sqr.col == col)
            return &sqr;
    }
    return nullptr;
}

// Find the square with the maximal movement points
int findMaxSquare(const vector<SearchSquare>& squares)
{
    assert (squares.size() > 0);

    int maxIndex = 0;
    for (size_t i = 1; i < squares.size(); i++) {
        if (squares[i].pts > squares[maxIndex].pts)
            maxIndex = i;
    }
    return maxIndex;
}

// Update a reachable square if possible
void updateSquare(Grid<bool>& reachable, const Grid<int>& costs,
                  int row, int col, int mvPts,
                  vector<SearchSquare>& unvisited)
{
    // No need to check a unattainable position
    // or a square already reachable
    if (!costs.inBounds(row, col)
        || reachable[row][col])
        return;

    // Adjust movement points
    int cost = costs[row][col];
    mvPts -= cost;

    // Update the movement point of unvisited squares
    if (mvPts >= 0) {
        SearchSquare* sqr = findSquare(unvisited, row, col);
        // Update the movement points for unvisited squares
        if (sqr == nullptr)
            unvisited.push_back(SearchSquare(row, col, mvPts));
        else if (mvPts > sqr->pts)
            sqr->pts = mvPts;
    }
}

// 检查玩家（未改动）
Grid<bool> searchReachable(const Grid<int>& costs, int row, int col, int mvPts)
{
    assert(costs.inBounds(row,col));

    Grid<bool> reachable(costs.numRows(), costs.numCols());

    vector<SearchSquare> unvisited;
    if (mvPts >= 0)
        unvisited.push_back(SearchSquare(row, col, mvPts));

    while (!unvisited.empty()) {
        int maxIndex = findMaxSquare(unvisited);
        SearchSquare pt = unvisited[maxIndex];
        unvisited.erase(unvisited.begin() + maxIndex);
        // unvisited.remove(maxIndex);


        int rMvPts = pt.pts;
        int curRow = pt.row;
        int curCol = pt.col;
        reachable[curRow][curCol] = true;

        // Search four directions
        updateSquare(reachable, costs, curRow-1, curCol, rMvPts, unvisited); // North
        updateSquare(reachable, costs, curRow+1, curCol, rMvPts, unvisited); // South
        updateSquare(reachable, costs, curRow, curCol+1, rMvPts, unvisited); // East
        updateSquare(reachable, costs, curRow, curCol-1, rMvPts, unvisited); // West
    }

    return reachable;
}
Grid<bool> searchAttackable(const Field& field,Unit* u){
    int h = field.getHeight();
    int w = field.getWidth();
    Grid<bool> grd(h, w);
    int row=u->getRow(),col=u->getCol();
    string syp=u->getSymbol();
    if(syp=="S" || syp=="b" || syp=="h"){
        vector<int> r={0,0,1,-1};
        vector<int> c={1,-1,0,0};
        for(int i=0;i<4;i++){
            int x=row+r[i],y=col+c[i];
            if(x>=0&&x<8&&y>=0&&y<8){
                grd[x][y]=true;
            }
        }
    }
    else if(syp=="T"){
        for(int i=row+1;i<h;i++){
            Terrain t=field.getTerrain(i,col);
            grd[i][col]=true;
            if(t.getSymbol()!="  " || field.getUnit(i,col)!=nullptr){break;}
            
        }
        for(int i=row-1;i>=0;i--){
            Terrain t=field.getTerrain(i,col);
            grd[i][col]=true;
            if(t.getSymbol()!="  " || field.getUnit(i,col)!=nullptr){break;}
            
        }
        for(int j=col+1;j<w;j++){
            Terrain t=field.getTerrain(row,j);
            grd[row][j]=true;
            if(t.getSymbol()!="  " || field.getUnit(row,j)!=nullptr){break;}
            
        }
        for(int j=col-1;j>=0;j--){
            Terrain t=field.getTerrain(row,j);
            grd[row][j]=true;
            if(t.getSymbol()!="  " || field.getUnit(row,j)!=nullptr){break;}
            
        }
    }else if(syp=="F"){
        vector<int> r={0,0,2,-2};
        vector<int> c={2,-2,0,0};
        for(int i=0;i<4;i++){
            int x=row+r[i],y=col+c[i];
            if(x>=0&&x<8&&y>=0&&y<8){
                grd[x][y]=true;
            }
        }
    }
    return grd;
}

//检查玩家方
Grid<bool> searchUse(const Field& field){
    int h = field.getHeight();
    int w = field.getWidth();
    Grid<bool> grd(h, w);
    //特殊情况：空指针（无单位）,side;
    //true->可用的->检查field.units[i][j]的usable 属性
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            Unit* it=field.getUnit(i,j);
            if(it!=nullptr && it->getSide()){
                if(it->getUsable()){
                    grd[i][j]=true;
                }
            }
        }
    }
    return grd;
}
#include "generator.h"
#include <thread>
#include <random>
#include <utility>
#define NULL_INDEX {-1,-1}
bool isNullIndex(std::pair<int,int> pair){
    return pair.first == -1 || pair.second == -1;
}
bool isNeighborAvailible(const Matrix &matrix,std::pair<int,int> pair) {
    if (isNullIndex(pair)) {
        //printf("Null index is never availible\n");
        return false;
    }
    if (pair.first<0||pair.first>=matrix.rows) {
        printf("Found invalid row index %d\n",pair.first);
        return false;
    }
    if (pair.second<0||pair.second>=matrix.cols) {
        printf("Found invalid column index %d\n",pair.second);
        return false;
    }
    //printf("Verificam pozitia valida matrix[%d][%d]\nApelam at din isNeighborAvailible",pair.first,pair.second);
    bool free = matrix.at(pair.first,pair.second) == 0;
    //if (free)printf("Matrix[%d][%d] is free\n",pair.first,pair.second);
    //else printf("Matrix[%d][%d] = %d\n",pair.first,pair.second,matrix.at(pair.first,pair.second));
    return free;
}
std::vector<std::pair<int,int>> getAllNeighbors(const Matrix& matrix,const std::pair<int,int>& pos) {
    if (isNullIndex(pos)) {
        printf("Null index cannot be checked");
        return {};
    }
    const int x = pos.first;
    const int y = pos.second;
    std::pair<int,int> north=NULL_INDEX,south=NULL_INDEX,west=NULL_INDEX,east=NULL_INDEX;
    if(x==0)north=NULL_INDEX;
    else {
        if (matrix.at(x-1,y)==0)north = {x-1,y};
        else north = NULL_INDEX;
    }
    if (y==matrix.cols-1)east=NULL_INDEX;
    else {
        if (matrix.at(x,y+1)==0)east ={x,y+1};
        else east = NULL_INDEX;
    }
    if (y==0)west = NULL_INDEX;
    else {
        if (matrix.at(x,y-1)==0)west= {x,y-1};
        else east = NULL_INDEX;
    }
    if (x==matrix.rows-1)south = NULL_INDEX;
    else {
        if (matrix.at(x+1,y)==0)south = {x+1,y};
        else south = NULL_INDEX;
    }
    return {north,east,west,south};
}
bool isPositionSurrounded(const Matrix& matrix,const std::pair<int,int>& pos) {
    std::pair<int,int> north=NULL_INDEX,south=NULL_INDEX,west=NULL_INDEX,east=NULL_INDEX;
    auto neighbors = getAllNeighbors(matrix,pos);
    if (neighbors.empty())return true;
    north = neighbors[0];east = neighbors[1];west = neighbors[2];south = neighbors[3];
    return !(isNeighborAvailible(matrix,north) ||
             isNeighborAvailible(matrix,east) ||
             isNeighborAvailible(matrix,west) ||
             isNeighborAvailible(matrix,south));
}
std::pair<int,int> firstFreeIndex(const Matrix &matrix){
    for(int i=0;i<matrix.rows;i++)
        for(int j=0;j<matrix.cols;j++) {
            bool availible = isNeighborAvailible(matrix,{i,j});
            bool notSurrounded = !isPositionSurrounded(matrix,{i,j});
            if(availible && notSurrounded)
                return {i,j};
        }
    return NULL_INDEX;
}
void sequential(Matrix &matrix){
    int x=-1,y=-1;
    std::random_device random_device;
    std::mt19937 engine{random_device()};
    std::uniform_int_distribution<int> distX(0, matrix.rows-1);
    std::uniform_int_distribution<int> distY(0,matrix.cols-1);
    int filled = 0;
    std::pair<int,int> north=NULL_INDEX,south=NULL_INDEX,west=NULL_INDEX,east=NULL_INDEX;
    x = distX(engine);
    y = distY(engine);
    bool next = matrix.at(x,y)==0 && !isPositionSurrounded(matrix,{x,y});
    while(filled<matrix.rows*matrix.cols){
     while (!next){
         while (x==-1 || y==-1) {
             auto free = firstFreeIndex(matrix);
             x=free.first;
             y=free.second;
             printf("Am generat x=%d si y=%d\n",x,y);
         }
         next = matrix.at(x,y)==0 && !isPositionSurrounded(matrix,{x,y});
     }
         printf("Found next index pos[%d][%d]\n",x,y);
         matrix.set(x,y,1);
         printf("filled matrix[%d][%d] = %d after %d fills\n",x,y,matrix.at(x,y),filled++);
         int last=0;
         auto neighbors = getAllNeighbors(matrix,{x,y});
         if (neighbors.empty())continue;
         north = neighbors[0];east = neighbors[1];west = neighbors[2];south = neighbors[3];
         if(isNeighborAvailible(matrix,north))neighbors[last++]=north;
         if(isNeighborAvailible(matrix,east))neighbors[last++]=east;
         if(isNeighborAvailible(matrix,west))neighbors[last++]=west;
         if(isNeighborAvailible(matrix,south))neighbors[last++]=south;
         if (last==0)continue;
         std::random_device neighbor_random_device;
         std::mt19937 neighbor_engine{neighbor_random_device()};
         std::uniform_int_distribution<int> dist(0, last-1);
         auto next = neighbors[dist(neighbor_engine)];
         x = next.first;
         y = next.second;// marcam ca vizitat
     }
    printf("Maze fully generated\n");
}
void generateThreads(Matrix &matrix) {
    sequential(matrix);
}
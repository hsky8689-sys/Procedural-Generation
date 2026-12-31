#include "generator.h"
#include "config.h"
#include <cstdio>
#include <thread>
#include <random>
#include <utility>
#define NULL_INDEX {-1,-1}
bool isNullIndex(std::pair<int,int> pair){
    return pair.first == -1 || pair.second == -1;
}
bool isNeighborAvailable(const Matrix &matrix,std::pair<int,int> pair) {
    if (isNullIndex(pair)) {
        if (verbose) printf("Null index is never available\n");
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
    return matrix.at(pair.first,pair.second) == 0;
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
    return !(isNeighborAvailable(matrix,north) ||
             isNeighborAvailable(matrix,east) ||
             isNeighborAvailable(matrix,west) ||
             isNeighborAvailable(matrix,south));
}
std::pair<int,int> firstFreeIndex(const Matrix &matrix){
    for(int i=0;i<matrix.rows;i++)
        for(int j=0;j<matrix.cols;j++)
            if(isNeighborAvailable(matrix,{i,j}))
                return {i,j};
    return NULL_INDEX;
}
void sequential(Matrix &matrix){
    int x=-1,y=-1;
    int component = 1;
    std::random_device random_device;
    std::mt19937 engine{random_device()};
    std::uniform_int_distribution<int> distX(0, matrix.rows-1);
    std::uniform_int_distribution<int> distY(0,matrix.cols-1);
    int filled = 0;
    int inCurrentComponent = maxCellsPerComponent;
    std::pair<int,int> north=NULL_INDEX,south=NULL_INDEX,west=NULL_INDEX,east=NULL_INDEX;
    x = distX(engine);
    y = distY(engine);
    while(filled<matrix.rows*matrix.cols) {
        bool next = matrix.at(x, y) == 0 && !isPositionSurrounded(matrix, {x, y});
        if (!next) {
            auto nextRandom = firstFreeIndex(matrix);
            x = nextRandom.first;
            y = nextRandom.second;
        }
        if (verbose) printf("Found next index pos[%d][%d]\n",x,y);
        matrix.set(x,y,component);
        if (verbose) printf("filled matrix[%d][%d] = %d after %d fills\n",x,y,matrix.at(x,y),filled);
        filled++;
        inCurrentComponent--;
        if (inCurrentComponent==0) {
            component++;
            inCurrentComponent=maxCellsPerComponent;
            if (verbose) printf("Maximum component length reached for position %d %d\n",x,y);
            auto nextRandom = firstFreeIndex(matrix);
            x = nextRandom.first;
            y = nextRandom.second;
        }
        else{
            int last=0;
            auto neighbors = getAllNeighbors(matrix,{x,y});
            if (neighbors.empty()) {
                if (verbose) printf("No neighbors found for position %d %d\n",x,y);
                auto nextRandom = firstFreeIndex(matrix);
                x = nextRandom.first;
                y = nextRandom.second;
            }else {
                north = neighbors[0];east = neighbors[1];west = neighbors[2];south = neighbors[3];
                if(isNeighborAvailable(matrix,north))neighbors[last++]=north;
                if(isNeighborAvailable(matrix,east))neighbors[last++]=east;
                if(isNeighborAvailable(matrix,west))neighbors[last++]=west;
                if(isNeighborAvailable(matrix,south))neighbors[last++]=south;
                if (last>0) {
                    std::random_device neighbor_random_device;
                    std::mt19937 neighbor_engine{neighbor_random_device()};
                    std::uniform_int_distribution<int> dist(0, last-1);
                    auto nextRandom = neighbors[dist(neighbor_engine)];
                    x = nextRandom.first;
                    y = nextRandom.second;
                }else {
                    component++;
                    if (verbose) printf("No available neighbors found for position %d %d\n",x,y);
                    auto nextRandom = firstFreeIndex(matrix);
                    x = nextRandom.first;
                    y = nextRandom.second;
                }
            }
        }
    }
    if (verbose) printf("Maze fully generated\n");
}
void generateThreads(Matrix &matrix) {
    sequential(matrix);
}
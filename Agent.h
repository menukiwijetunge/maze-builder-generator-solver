#ifndef ASSIGN3_AGENT_H
#define ASSIGN3_AGENT_H

#include <iostream>
#include <mcpp/mcpp.h>
#include "Maze.h"
#include <random>
#include <thread>
#include <queue>
#include <map>
//#include <set>

#define MOVE_XPLUS mcpp::Coordinate(1,0,0)
#define MOVE_XMINUS mcpp::Coordinate(-1,0,0)
#define MOVE_ZPLUS mcpp::Coordinate(0,0,1)
#define MOVE_ZMINUS mcpp::Coordinate(0,0,-1)

struct CoordinateComparator {
    bool operator()(const mcpp::Coordinate& a, const mcpp::Coordinate& b) const {
        return (a.x < b.x) || (a.x == b.x && a.y < b.y) || (a.x == b.x && a.y == b.y && a.z < b.z);
    }
};

enum AgentOrientation{
    X_PLUS,
    Z_PLUS,
    X_MINUS,
    Z_MINUS
};

class Agent
{

public:
    Agent(mcpp::Coordinate startLoc);
    ~Agent();
    void solveManually(mcpp::MinecraftConnection &mc, Maze &mazeObj, bool mode);
    void rightHandFollow(mcpp::MinecraftConnection &mc, Maze &mazeObj, bool mode);
    int normaliseOrientation(int orientation);
    int findLowestY(mcpp::MinecraftConnection &mc, mcpp::Coordinate exitCoordinate);
    void breadthFirstSearch(mcpp::MinecraftConnection &mc, Maze &mazeObj, mcpp::Coordinate startPos);
    bool agentInMaze(mcpp::MinecraftConnection &mc, Maze &mazeObj, mcpp::Coordinate currPlayerPos);
    std::vector<mcpp::Coordinate> getLowestYPathCoordinatesVector(Maze &mazeObj, std::vector<mcpp::Coordinate> pathCoordinateCopy);

private:
    Maze mazeObj;
    mcpp::Coordinate startPlayerPos;
    std::vector<mcpp::Coordinate> pathCoordinatesCopy;
    std::vector<mcpp::Coordinate> finalPathCoordinatesCopy;
    mcpp::Coordinate exitCoordinate;
};



#endif //ASSIGN3_AGENT_H
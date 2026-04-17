//////////////////////---- Disha Dogra - start ----//////////////////////
#include "Agent.h"

Agent::Agent(mcpp::Coordinate startLoc) {
    this->startPlayerPos = startLoc;
}

void Agent::solveManually(mcpp::MinecraftConnection &mc, Maze &mazeObj, bool mode) {
    //only air blocks
    this->pathCoordinatesCopy = mazeObj.getPathCoordinatesVector();
    this->finalPathCoordinatesCopy = getLowestYPathCoordinatesVector(mazeObj, this->pathCoordinatesCopy);
    if (mode == 1) {
        //test mode
        mcpp::Coordinate farthestCoordinate = pathCoordinatesCopy.at(0);
        //find furthest coordinate
        for (unsigned int i = 0; i < finalPathCoordinatesCopy.size(); i++) {
            if (finalPathCoordinatesCopy.at(i).z > farthestCoordinate.z) {
                farthestCoordinate.z = finalPathCoordinatesCopy.at(i).z;
            }
            if (finalPathCoordinatesCopy.at(i).x > farthestCoordinate.x) {
                farthestCoordinate.x = finalPathCoordinatesCopy.at(i).x;
            }
        }
        //set player position to the farthest coordinate
        mc.setPlayerPosition(farthestCoordinate);
    }
    else {
        //normal mode
        //random seed generator in combination with Mersenne Twister random number engine
        std::random_device randDev;
        std::mt19937 engine(randDev());
        //uniform_int_distribution
        std::uniform_int_distribution<int> vectorIndicesDistrubution(0, finalPathCoordinatesCopy.size() - 1);
        int randomIndex = vectorIndicesDistrubution(engine);
        mc.setPlayerPosition(finalPathCoordinatesCopy.at(randomIndex));
    }
}

void Agent::rightHandFollow(mcpp::MinecraftConnection &mc, Maze &mazeObj, bool mode) {
    this->startPlayerPos = mc.getPlayerPosition();
    this->finalPathCoordinatesCopy = getLowestYPathCoordinatesVector(mazeObj, mazeObj.getPathCoordinatesVector());
    this->startPlayerPos.y = this->finalPathCoordinatesCopy[0].y;

    mcpp::Coordinate currPlayerPos = this->startPlayerPos;
    //block around player in each direction
    auto northBlock = mc.getBlock(currPlayerPos + MOVE_ZMINUS);
    auto eastBlock = mc.getBlock(currPlayerPos +  MOVE_XPLUS);
    auto westBlock = mc.getBlock(currPlayerPos + MOVE_XMINUS);
    auto southBlock = mc.getBlock(currPlayerPos + MOVE_ZPLUS);
    int playerOrientation;
    if (mode == true) {
        //right hand facing X_PLUS (east), player is facing north
        playerOrientation = 180;
        if (eastBlock == mcpp::Blocks::ACACIA_WOOD_PLANK) {
            playerOrientation = 180; 
        }
        else if (southBlock == mcpp::Blocks::ACACIA_WOOD_PLANK) {
            playerOrientation = 90;
        }
        else if (westBlock == mcpp::Blocks::ACACIA_WOOD_PLANK) {
            playerOrientation = 0;
        }
        else if (northBlock == mcpp::Blocks::ACACIA_WOOD_PLANK) {
            playerOrientation = -90;
        }
    }
    else {
        //right hand facing X_MINUS (west), player facing south
        playerOrientation = 0;
        if (westBlock == mcpp::Blocks::ACACIA_WOOD_PLANK) {
            playerOrientation = 0; 
        }
        else if (northBlock == mcpp::Blocks::ACACIA_WOOD_PLANK) {
            playerOrientation = -90;
        }
        else if (eastBlock == mcpp::Blocks::ACACIA_WOOD_PLANK) {
            playerOrientation = 180;
        }
        else if (southBlock == mcpp::Blocks::ACACIA_WOOD_PLANK) {
            playerOrientation = 90;
        }
        //decide which block to move to in each iteration
        int count = 1;
        this->exitCoordinate = mazeObj.getExitCoordinate();
        bool exitCoordinateReached = false;
        bool turnedLeft = false;
        while (exitCoordinateReached == false) {
            mcpp::Coordinate moveForward, moveRight;
            if (playerOrientation == 180) {
                moveForward = MOVE_ZMINUS;
                moveRight = MOVE_XPLUS;
            }
            else if (playerOrientation == 90) {
                moveForward = MOVE_XPLUS;
                moveRight = MOVE_ZPLUS;
            }
            else if (playerOrientation == 0) {
                moveForward = MOVE_ZPLUS;
                moveRight = MOVE_XMINUS;
            }
            else if (playerOrientation == -90) {
                moveForward = MOVE_XMINUS;
                moveRight = MOVE_ZMINUS;
            }
            //set block to lime carpet only when player moves
            if (turnedLeft == false) {
                mc.setBlock(currPlayerPos, mcpp::Blocks::LIME_CARPET);
                std::cout << "Step[" << count << "]: " << currPlayerPos << std::endl;
            }
            //turn previous block to air block
            mcpp::Coordinate prevPlayerPos = currPlayerPos;

            //front and right coordinates & block types
            mcpp::Coordinate rightPos = currPlayerPos + moveRight;
            mcpp::Coordinate frontPos = currPlayerPos + moveForward;
            auto rightBlock = mc.getBlock(rightPos);
            auto frontBlock = mc.getBlock(frontPos);
            
            //exit coordinate terminating conditions
            if (currPlayerPos == exitCoordinate) {
                if (frontBlock != mcpp::Blocks::AIR &&  frontBlock != mcpp::Blocks::ACACIA_WOOD_PLANK) {
                    frontPos.y = findLowestY(mc, frontPos);
                    exitCoordinateReached = true;
                    exitCoordinate = frontPos;
                }
                else {
                    exitCoordinateReached = true;
                    exitCoordinate = frontPos;
                }
            }

            turnedLeft = false;
            if (rightBlock == mcpp::Blocks::AIR) {
                //right step and turn
                currPlayerPos = rightPos;
                playerOrientation = (playerOrientation - 90) % 360;
            }
            else if ((frontBlock == mcpp::Blocks::AIR) && (rightBlock == mcpp::Blocks::ACACIA_WOOD_PLANK)) {
                //move forward
                currPlayerPos = frontPos;
            }
            else {
                if (exitCoordinateReached == true) {
                    //exit coodinate block type is not air or wall
                    turnedLeft = false;
                }
                else {
                    //left turn
                    playerOrientation = (playerOrientation + 90) % 360;
                    turnedLeft = true;
                }
            }
            playerOrientation = normaliseOrientation(playerOrientation);
            if (turnedLeft == false) {
                std::this_thread::sleep_for(std::chrono::milliseconds(500)); 
                mc.setBlock(prevPlayerPos, mcpp::Blocks::AIR);
                std::this_thread::sleep_for(std::chrono::milliseconds(500)); 
                count += 1;
            }
            if (exitCoordinateReached == true) {
                mc.setBlock(frontPos, mcpp::Blocks::LIME_CARPET);

            } 
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1000)); 
        mc.setBlock(this->exitCoordinate, mcpp::Blocks::AIR);
    }
}

int Agent::normaliseOrientation(int orientation) {
    //Ensure orientation is within the range of [-180, 180]
    int normalisedOrientation = orientation;
    if (orientation == 360 || orientation == -360) {
        normalisedOrientation = 0;
    }
    else if (orientation == -180) {
        normalisedOrientation = 180;
    }
    else if (orientation > 180) {
        normalisedOrientation = orientation - 360;
    }
    else if (orientation < -180) {
        normalisedOrientation = orientation + 360;
    }
    return normalisedOrientation;
}

int Agent::findLowestY(mcpp::MinecraftConnection &mc, mcpp::Coordinate exitCoordinate) {
    auto exitBlockType = mc.getBlock(exitCoordinate);
    while (exitBlockType != mcpp::Blocks::AIR) {
        exitCoordinate.y = exitCoordinate.y + 1;
        exitBlockType = mc.getBlock(exitCoordinate);
    }
    return exitCoordinate.y;
}

void Agent::breadthFirstSearch(mcpp::MinecraftConnection &mc, Maze &mazeObj, mcpp::Coordinate startPos) {
    std::vector<mcpp::Coordinate> directions = {MOVE_ZPLUS, MOVE_XMINUS, MOVE_ZMINUS, MOVE_XPLUS};
    std::queue<mcpp::Coordinate> queue;
    queue.push(startPos);
    std::map<mcpp::Coordinate, mcpp::Coordinate, CoordinateComparator> map;
    map[startPos] = startPos;
    
    bool pathFound = false;
    //keep traversing levels
    while (queue.empty() == false && pathFound == false) {
        mcpp::Coordinate curr = queue.front();
        queue.pop();

        if (curr == mazeObj.getExitCoordinate()) {
            pathFound = true;
        }

        for (auto &dir : directions) {
            mcpp::Coordinate next = curr + dir;
            auto blockType = mc.getBlock(next);
            if (agentInMaze(mc, mazeObj, next) == true && blockType == mcpp::Blocks::AIR) {
                if (map.find(next) == map.end()) {
                    map[next] = curr;
                    queue.push(next);
                }
            }
        } 
    }
    if (pathFound) {
        //reverse and output queue
        std::vector<mcpp::Coordinate> path;
        for (mcpp::Coordinate step = queue.back(); step != startPos; step = map[step]) {
            path.push_back(step); 
        }
        path.push_back(startPos);
        std::vector<mcpp::Coordinate> reversedPath;
        for (unsigned int i = path.size() - 1; i > 0; i--) {
            reversedPath.push_back(path.at(i));
        }
        reversedPath.push_back(path.at(0));
        int count = 1;
        for(auto &coord : reversedPath) {
            mc.setBlock(coord, mcpp::Blocks::LIME_CARPET);
            mcpp::Coordinate prevCoord = coord;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            std::cout << "Step[" << count << "]: " << coord << std::endl;
            mc.setBlock(prevCoord, mcpp::Blocks::AIR);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            count++;
        }
    }
    
}

bool Agent::agentInMaze(mcpp::MinecraftConnection &mc, Maze &mazeObj, mcpp::Coordinate currPlayerPos) {
    bool agentInMaze = false;
    std::vector<mcpp::Coordinate> pathCoordinates = mazeObj.getPathCoordinatesVector();
    for (unsigned int i = 0; i < pathCoordinates.size(); i++) {
        if (currPlayerPos == pathCoordinates.at(i)) {
            agentInMaze = true;
        }
    }
    return agentInMaze;
}

std::vector<mcpp::Coordinate> Agent::getLowestYPathCoordinatesVector(Maze &maze, std::vector<mcpp::Coordinate> pathCoordinatesCopy) {
    std::vector<mcpp::Coordinate> lowestYPathCoordinatesVector;
    int lowestY = pathCoordinatesCopy.at(0).y;
    for (unsigned int i = 0; i < pathCoordinatesCopy.size(); i++) {
        if (pathCoordinatesCopy.at(i).y < lowestY) {
            lowestY = pathCoordinatesCopy.at(i).y;
        }
    }
    for (unsigned int i = 0; i < pathCoordinatesCopy.size();  i++) {
        if (pathCoordinatesCopy.at(i).y == lowestY) {
            lowestYPathCoordinatesVector.push_back(pathCoordinatesCopy.at(i));
        }
    }
    return lowestYPathCoordinatesVector;
}

Agent::~Agent()
{
    pathCoordinatesCopy.clear();
    finalPathCoordinatesCopy.clear();
}

//////////////////////---- Disha Dogra - end ----//////////////////////
//////////////////////---- Menuki Wijetunge - start ----//////////////////////
#ifndef MAKEMAZE_H
#define MAKEMAZE_H
//-----------------------------------------------------------------------------
#include <limits>
#include <mcpp/mcpp.h>
#include <iostream>
#include "Maze.h"
#include <algorithm>
#include <random>
#include <queue>
//-----------------------------------------------------------------------------
//////////////////////---- Menuki Wijetunge - start ----//////////////////////
void readMazeSize(unsigned int& mLength, unsigned int& mWidth, bool& finish);

void readMazeStructure(Maze& mazeObj, bool& finish);

void enhancement3(Maze& mazeObj);

bool promptInputGeneral(std::string checkString, std::string prompt,
                        bool& finish, bool loopTillObtained);


void printMazeStructure(Maze& mazeObj);

Maze readFromTerminal(mcpp::MinecraftConnection& mc, bool mode, bool& finish);


Maze generateRandomMaze(mcpp::MinecraftConnection& mc, bool mode, bool& finish,
                        bool applyExtension);


void recursiveMazeFormation(char** mazeStructure, int z, int x, int width, 
                             int length, 
                          std::vector<int>& zMovements,
                          std::vector<int>& xMovements, 
                          std::mt19937& engine, bool mode);
//////////////////////---- Menuki Wijetunge - end ----////////////////////////

///////////////////////Keerthi Kudipudi -start////////////////////////////////
void randomMazeExtension(mcpp::MinecraftConnection& mc, const mcpp::Coordinate& 
                         startCoord, Maze& myMaze);
///////////////////////Keerthi Kudipudi -end////////////////////////////////

#endif 

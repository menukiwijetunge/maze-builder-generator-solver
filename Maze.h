//////////////////////////////////////////////---- Menuki Wijetunge - start ----///////////////////////////////////////

// #ifndef ASSIGN_MAZE_H
// #define ASSIGN_MAZE_H

// #include <vector>
// #include <mcpp/mcpp.h>
#include <mcpp/util.h> 

#ifndef MAZE_H
#define MAZE_H

#include <vector>
#include <mcpp/mcpp.h>
// Define the BlockChange struct
struct BlockChange {
    mcpp::Coordinate coord;    
    // The original block at that coordinate
    mcpp::BlockType originalBlock; 
   // Pointer to the next change in the linked list
    BlockChange* next;        

    // Constructor
    BlockChange(mcpp::Coordinate c, mcpp::BlockType b) 
        : coord(c), originalBlock(b), next(nullptr) {}
};
class Maze
{

public:
  
   ///////////////////////---- Menuki Wijetunge- start ----/////////////////////
   Maze();
   Maze(unsigned int length, unsigned int width);
   Maze(mcpp::Coordinate basePoint, unsigned int length, 
        unsigned int width, bool mode);
   Maze& operator=(const Maze& other);
   ~Maze();
   //methods
   unsigned int getLength() const;
   unsigned int getWidth()const ;
   void setEnvElement(unsigned int, unsigned int, char) const;
   char getEnvElement(unsigned int, unsigned int) const;
   char ** getMazeStruct() const;
   mcpp::Coordinate getStartPoint() const;



  ////////////////////////---- Menuki Wijetunge- end ----///////////////////////
  
  ////////////////////////---- Keerthi - start ----/////////////////////////////

   int findLowestNonAirBlock(mcpp::MinecraftConnection &mc);
   void fillBeneathPattern(mcpp::MinecraftConnection &mc, const Maze &myMaze);
   void buildStructure(mcpp::MinecraftConnection &mc, const Maze &myMaze);

   void logBlockChange(mcpp::MinecraftConnection& mc, mcpp::Coordinate coord, 
   mcpp::BlockType newBlock);
   void revertChanges(mcpp::MinecraftConnection& mc);
   void setEnhancementMode(bool mode);
   void buildStructureExtension(mcpp::MinecraftConnection &mc, const Maze &myMaze);
////////////////////////////////////---- Keerthi - end ----///////////////////
   ////////////////////////---- Disha - start ----///////////////////////
   std::vector<mcpp::Coordinate> getPathCoordinatesVector() const;
   mcpp::Coordinate getExitCoordinate() const;
   ////////////////////////---- Disha - end  ----///////////////////////


private:
   ///////////////////////---- Menuki Wijetunge- start ----////////////////////
   //Fields
   unsigned int length;
   unsigned int width;
   char **mazeStructure;
   mcpp::Coordinate startPoint;
   bool mode;
   ////////////////////////---- Menuki Wijetunge- end ----//////////////////////
   //////////////////////////////////////////////---- Keerthi - start ----//////
   bool enhancementMode;
    // Capacity of changeLog
   unsigned int changeCapacity;  
   // Current number of changes  
   unsigned int changeCount;      
   BlockChange* head;
  ////////////////////////////---- Keerthi - end ----/////////
   std::vector<mcpp::Coordinate> pathCoordinates;
   mcpp::Coordinate exitCoordinate;
};

//////////////////////////////////////////////---- Menuki Wijetunge - end ----//

#endif 
#include "Maze.h"
#include <random>
#include <thread>
#include <mcpp/util.h> 



////////////////////////---- Menuki Wijetunge - start ----//////////////////////


Maze::Maze(){
   this->length = 0;
   this->width = 0;
////////////////////////---- Keerthi  Kudipudi - start ----/////////////////////

   this->changeCapacity = 10; 
   this->changeCount = 0; 
   this->head = nullptr; 

   // Set some initial capacity
   this->changeCapacity = 10; 
   this->changeCount = 0;
   // Initialize head of the linked list to null 
   this->head = nullptr; 
//////////////////////////////---- Keerthi  Kudipudi - end ----/////////////////
   mazeStructure = new char*[width];
   for(unsigned int i =0; i < width; i++){
      mazeStructure[i] = new char[length];
   }

}

Maze::Maze(unsigned int length, unsigned int width) {
   this->length = length;
   this->width = width;

////////////////////////---- Keerthi  Kudipudi - start ----/////////////////////

   this->changeCapacity = 10; 
   this->changeCount = 0; 
   this->head = nullptr; 
   // Set some initial capacity
   this->changeCapacity = 10; 
   this->changeCount = 0; 
   // Initialize head of the linked list to null
   this->head = nullptr;
//////////////////////////////---- Keerthi  Kudipudi - end ----///////////////// 
   mazeStructure = new char*[width];
   for(unsigned int i =0; i < width; ++i){
      mazeStructure[i] = new char[length];
   }
}


Maze::Maze(mcpp::Coordinate basePoint, unsigned int length, 
                                         unsigned int width,
                                         bool mode){
   this->length = length;
   this->width = width;
   this->startPoint = basePoint;
   ////////////////////---- Keerthi  Kudipudi - start ----/////////////////////

   this->mode = mode;
   head = nullptr; 
   // Initialize the head of the linked list
   head = nullptr; 
   // Initialize the change count
   changeCount = 0; 
//////////////////////////////---- Keerthi  Kudipudi - end ----/////////////////
   mazeStructure = new char*[width];
   for(unsigned int i =0; i < width; ++i){
      mazeStructure[i] = new char[length];
   }
   
}

//Assignment operator
Maze& Maze::operator=(const Maze& other) {
   //Checks if trying to assign to self
    if (this != &other) { 
      for (unsigned int i = 0; i < width; ++i) {
         delete[] mazeStructure[i];
        }
        delete[] mazeStructure;

        length = other.length;
        width = other.width;
        startPoint = other.startPoint;
        mode = other.mode;

        //Deep copy
        mazeStructure = new char*[width];
        for (unsigned int i = 0; i < width; ++i) {
            mazeStructure[i] = new char[length];
            std::copy(other.mazeStructure[i], other.mazeStructure[i] + length,
                      mazeStructure[i]);
        }

    }
    return *this;
}

Maze::~Maze(){
   for(unsigned int i=0; i < this->width; i++){
      delete[] this->mazeStructure[i];
   }
   delete[] this->mazeStructure;
   ////////////////////////---- Keerthi  Kudipudi - start ----///////////////
   // Free linked list of block changes memory managment 

   while (head != nullptr) {
        BlockChange* temp = head;
        head = head->next;
        delete temp;
   }
 //////////////////////---- Keerthi  Kudipudi - end ----/////////////////       
}


char ** Maze::getMazeStruct() const {
   return mazeStructure;
}

unsigned int Maze::getLength() const{
   return this->length;
}

unsigned int Maze::getWidth() const{
   return this->width;
}

void Maze::setEnvElement(unsigned int row, unsigned int col, char c) const{
   this->mazeStructure[row][col] = c;
}

mcpp::Coordinate Maze::getExitCoordinate() const {
    return this->exitCoordinate;
}

char Maze::getEnvElement(unsigned int row, unsigned int col) const{
   return this->mazeStructure[row][col];
}
mcpp::Coordinate Maze::getStartPoint() const{
   return this->startPoint;
}

////////////////////////---- Menuki Wijetunge - end ----////////////////////////
//--------------Disha -- start-----------------//
std::vector<mcpp::Coordinate> Maze::getPathCoordinatesVector() const {
    return this->pathCoordinates;
}
//--------------Disha -- end-----------------//



////////////////////////---- Keerthi  Kudipudi - start ----/////////////////////


int Maze::findLowestNonAirBlock(mcpp::MinecraftConnection &mc) {
   int pointY = startPoint.y;  // Start with the starting height
   bool foundNonAirBlock = false;  // Flag to track if a non-air block is found

   for (int y = startPoint.y; y >= 0; --y) {
      mcpp::Coordinate coord(startPoint.x, y, startPoint.z); 
      auto block = mc.getBlock(coord);

      if (block != mcpp::Blocks::AIR) {
         pointY = std::min(pointY, y);
         foundNonAirBlock = true;  // Mark that a non-air block was found
      }
   }

   // If no non-air block was found, set pointY to 0
   if (!foundNonAirBlock) {
      pointY = 0;
   }

   return pointY;
}


void Maze::fillBeneathPattern(mcpp::MinecraftConnection &mc, const Maze &myMaze) 
{
   // Get the maze structure from the Maze object
   int width = myMaze.getWidth();
   int length = myMaze.getLength();
   // Use startPoint coordinates
   int base_x = startPoint.x;
   int base_y = startPoint.y;
   int base_z = startPoint.z;

   // Iterate over the maze structure
   for (int row = 0; row < width; ++row) {
      for (int col = 0; col < length; ++col) {
         int x = base_x + col;
         int z = base_z + row;
         // Start from build_y and search downward for the highest non-air block
         int highest_non_air_y = -1; 
         bool foundNonAirBlock = false;
         for (int y = base_y - 1; y >= 0 && !foundNonAirBlock; --y) {
            mcpp::Coordinate coord(x, y, z);
            auto block = mc.getBlock(coord);
            // If a non-air block is found, stop the search
            if (block != mcpp::Blocks::AIR) {
               highest_non_air_y = y;
               foundNonAirBlock = true;
            }
         }
         // If no non-air block is found, assume the ground level is at y = 0
         if (highest_non_air_y == -1) {
            highest_non_air_y = 0;
         }

   // Now fill air blocks from the highest non-air block up to the player level
         for (int y = highest_non_air_y + 1; y < base_y; ++y) {
            mcpp::Coordinate coord(x, y, z);
            auto block = mc.getBlock(coord);
            if (block == mcpp::Blocks::AIR) {
               logBlockChange(mc, coord, mcpp::Blocks::COBBLESTONE);
               mc.setBlock(coord, mcpp::Blocks::COBBLESTONE);
               std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
         }
      }
   }
}

void Maze::buildStructure(mcpp::MinecraftConnection &mc, const Maze &myMaze) {

    // Get the dimensions of the maze
    int width = myMaze.getWidth();
    int length = myMaze.getLength();  
    int base_x = startPoint.x;
    int base_y = startPoint.y;
    int base_z = startPoint.z;

   fillBeneathPattern(mc, myMaze);
   std::cout << "Building structure at base coordinates: (" 
             << base_x << ", " << base_y << ", " << base_z << ")" 
             << std::endl;

   // Now build the structure on top of the filled area
   for (int row = 0; row < width; ++row) {
      
      for (int col = 0; col < length; ++col) {
            
         for (int h = 0; h < 3; ++h) {
            mcpp::Coordinate coord(base_x + col,
            base_y + h, base_z + row);

            // Get the environment element for this position
            char envElement = myMaze.getEnvElement(row, col);

            // Place the appropriate block based on the maze element
            if (envElement == 'x') {
               logBlockChange(mc, coord,
               mcpp::BlockType(mcpp::Blocks::ACACIA_WOOD_PLANK));
               mc.setBlock(coord, mcpp::Blocks::ACACIA_WOOD_PLANK);
               

            } 
            else if (envElement == '.') {
               logBlockChange(mc, coord, 
               mcpp::BlockType(mcpp::Blocks::AIR));                 
               logBlockChange(mc, coord, mcpp::Blocks::AIR);
               //--------------Disha -- start-----------------//
               this->pathCoordinates.push_back(mcpp::Coordinate(base_x + col, base_y + h, base_z + row));
               if (row == 0 || row == static_cast<int>(this->width - 1) || col == 0 || col == static_cast<int>(this->length - 1)) {
                this->exitCoordinate.x = base_x + col;
                this->exitCoordinate.y = base_y;
                this->exitCoordinate.z = base_z + row;
                mc.setBlock(coord, mcpp::Blocks::AIR);
               }
               //--------------Disha -- end-------------------//
               mc.setBlock(coord, mcpp::Blocks::AIR);
            }

                // Delay for visual effect
               std::this_thread::sleep_for(std::chrono::milliseconds(50)); 
         }
      }
   }
}
// Entention 1 build structure 
void Maze::buildStructureExtension(mcpp::MinecraftConnection &mc, 
                                                         const Maze &myMaze) {
                           
// Enhanced build mode: treat taller 
//obstacles as walls, avoid removing any blocks
   int width = myMaze.getWidth();
   int length = myMaze.getLength();
   int base_x = startPoint.x;
   int base_y = startPoint.y;
   int base_z = startPoint.z;


   std::cout << "Building structure with enhanced mode at base coordinates: (" 
             << base_x << ", " << base_y << ", " << base_z << ")" << std::endl;

   for (int row = 0; row < width; ++row) {
      for (int col = 0; col < length; ++col) {
         char envElement = myMaze.getEnvElement(row, col);

         if (envElement == 'x') {
// Start from the base level and go up to 3 blocks high for each column
            for (int h = 0; h < 3; ++h) {
               mcpp::Coordinate coord(base_x + col, base_y + h, base_z + row);

            // Only place blocks if the current position is air
               if (mc.getBlock(coord) == mcpp::Blocks::AIR) {
                  logBlockChange(mc, coord, mcpp::Blocks::ACACIA_WOOD_PLANK);
                  mc.setBlock(coord, mcpp::Blocks::ACACIA_WOOD_PLANK);
                     
               }
               std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }


                // Fill any air blocks beneath the 'x' until reaching 
                //a non-air block
            int yPos = base_y - 1; 
            mcpp::Coordinate beneathCoord(base_x + col, yPos, base_z + row);

            // Loop until we reach a non-air block or ground level
            while (yPos >= 0 && mc.getBlock(beneathCoord) == mcpp::Blocks::AIR)
            {
               logBlockChange(mc, beneathCoord, 
               mcpp::Blocks::ACACIA_WOOD_PLANK);
               mc.setBlock(beneathCoord, mcpp::Blocks::ACACIA_WOOD_PLANK);
               yPos--;  
               beneathCoord.y = yPos; 
               std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
         }
            else if (envElement == '.') {
                for (int h = 0; h < 3; ++h) { 
                    this->pathCoordinates.push_back(mcpp::Coordinate(base_x + 
                    col, base_y + h, base_z + row));
                    if (row == 0 || row == static_cast<int>(this->width - 1) ||
                     col == 0 || col == static_cast<int>(this->length - 1)) {
                    this->exitCoordinate.x = base_x + col;
                    this->exitCoordinate.y = base_y;
                    this->exitCoordinate.z = base_z + row;
                    }
                }
            }
      }
   }
}


void Maze::logBlockChange(mcpp::MinecraftConnection &mc, 
                         mcpp::Coordinate coord, mcpp::BlockType newBlock) {
   auto currentBlock = mc.getBlock(coord);
   if (currentBlock != newBlock) {
      // Create a new BlockChange node
      BlockChange* newChange = new BlockChange(coord, currentBlock);
      // Insert it at the head of the linked list
      newChange->next = head;
      head = newChange;
      changeCount++;
   }
}

void Maze::revertChanges(mcpp::MinecraftConnection &mc) {
   BlockChange* current = head;
    
   while (current != nullptr) {
      auto currentBlock = mc.getBlock(current->coord);
      // Revert to air only if the current block is not a air block and 
      //original was air
      if (current->originalBlock == mcpp::Blocks::AIR &&
         currentBlock == mcpp::Blocks::COBBLESTONE) {
         mc.setBlock(current->coord, mcpp::Blocks::AIR);
      } 
      // Otherwise, revert to the original block if it's different 
      //from the current one
      else if (currentBlock != current->originalBlock) {
         mc.setBlock(current->coord, current->originalBlock);
      }

      std::this_thread::sleep_for(std::chrono::milliseconds(50));
      current = current->next; 
   }
   changeCount = 0;  
}

//////////////////////////////---- Keerthi  Kudipudi - end ----/////////////////
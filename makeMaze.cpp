#include <random>
#include <thread>
#include <mcpp/util.h> 
#include <iostream> 

//////////////////////---- Menuki Wijetunge - start ----//////////////////////
#include "makeMaze.h"
Maze readFromTerminal(mcpp::MinecraftConnection& mc, bool mode, bool& finish){
    //Clear input buffer
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    //Creating Basepoint
    mcpp::Coordinate startCoord;
    Maze mazeObj;
                 
    //Testmode
    if (mode == 1){
      std::cout << "(TESTMODE) You will be teleported to location 4848,"
                << " 71, 4369." << std::endl;
      mcpp::Coordinate testLoc(4848, 71, 4369);
      mc.setPlayerPosition(testLoc);
      startCoord = testLoc;
    }
    //Normal mode
    else {
      //startPoint(startCoord, finish);
      promptInputGeneral("done", "In Minecraft, navigate to where you need the "
                         "maze to be "
                         "built in Minecraft and type - done:", finish, true);
      //Get x, y, z    (y coordinate is getHeight(X, Z) + 1)
      if (!finish){
        startCoord = mc.getPlayerPosition();
        startCoord.y = mc.getHeight(startCoord.x, startCoord.z) + 1;
      }
    }    
    if (!finish){
       //Getting length and width
       unsigned int length = 0;
       unsigned int width = 0;
       readMazeSize(length, width, finish);

       if (!finish){          
          //Creating maze
          Maze mazeObj2(startCoord, length, width, mode);
          mazeObj = mazeObj2;
           
          //Getting maze structure from user
          readMazeStructure(mazeObj, finish);
    
          //Displaying maze structure
          if (!finish){
             std::cout << "Maze read successfully" << std::endl;
             printMazeStructure(mazeObj);
          }
       }
    }
    
    return mazeObj;
}

//-----------------------------------------------------------------------------
//Getting maze length and width from user

void readMazeSize(unsigned int& mLength, unsigned int& mWidth, bool& finish) {
   std::cout << "Enter the length and width of maze: " << std::endl;

   bool validInput = false;
   std::string lineInput1 = "";
   std::string lineInput2 = "";
   unsigned int tempNum1 = 0;
   unsigned int tempNum2 = 0;
   std::string extra = "";
   
   //Until valid input is obtained
   while (!validInput && !finish) {
      try {
         std::getline(std::cin, lineInput1); 

         if (std::cin.eof() || std::cin.bad()) {
            std::cerr << "\nERROR: Input error. Terminating procedure." 
                      << std::endl;
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            finish = true;
         }

         if (!finish){
            std::istringstream stream(lineInput1);

            // Check length
            std::string numInput1;
            if (!(stream >> numInput1)) {
               throw std::invalid_argument("ERROR: No input was received. "
                                           "Please enter a valid length. "
                                           "Please re-enter.");
            }
            for (char charac : numInput1) {
               if (!std::isdigit(charac)) {
                  throw std::invalid_argument("INVALID ENTRY: The length is not"
                                              " a valid positive whole number. "
                                              "Please re-enter.");
               }
            }
            tempNum1 = std::stoi(numInput1);
            if (tempNum1 < 3){
               throw std::invalid_argument("INVALID ENTRY: Please enter a"
                                           " length of at least 3. "
                                           "Please re-enter.");
            }
            if (tempNum1 % 2 == 0) {
               throw std::invalid_argument("INVALID ENTRY: Please make sure"
                                           " the length is"
                                           " an odd whole number. "
                                           "Please re-enter.");
            }

            // Check width
            std::string numInput2;
            if (stream >> numInput2) { 
               // If width is on the same line as length
               for (char charac : numInput2) {
                  if (!std::isdigit(charac)) {
                     throw std::invalid_argument("INVALID ENTRY: The width is"
                                                 " not a valid positive whole "
                                                 "number. "
                                                 "Please re-enter (length and "
                                                 "width).");
                  }
               }
               tempNum2 = std::stoi(numInput2);
               if (tempNum2 < 3){
                  throw std::invalid_argument("INVALID ENTRY: Please enter a "
                                              "width of at least 3. "
                                              "Please re-enter (length and "
                                              "width).");
               }
               if (tempNum2 % 2 == 0) {
                  throw std::invalid_argument("INVALID ENTRY: Please make sure "
                                              "the width is"
                                              " an odd whole number. "
                                              "Please re-enter (length and "
                                              "width).");
               }
            } 
            else { 
               // Ask for width again if it was not given in the same line 
               std::cout << "Enter the width: " << std::endl;
               bool validWidth = false;
               while (!validWidth && !finish) {
                  try {
                     std::getline(std::cin, lineInput2); 

                     if (std::cin.eof() || std::cin.bad()) {
                        std::cerr << "\n\nERROR: Input error. "
                                  << "Terminating procedure." 
                                  << std::endl;
                        std::cin.clear(); 
                        std::cin.ignore(
                           std::numeric_limits<std::streamsize>::max(),
                           '\n'); 
                        finish = true;
                     }             
                     if (!finish){
                        std::istringstream stream(lineInput2);

                        // Check width
                        std::string numInput2;
                        if (!(stream >> numInput2)) {
                          throw std::invalid_argument("ERROR: No input was"
                                                      " received. "
                                                      "Please enter a valid "
                                                      "width. Please "
                                                      "re-enter.");
                        }
                        for (char charac : numInput2) {
                           if (!std::isdigit(charac)) {
                              throw std::invalid_argument("INVALID ENTRY: The "
                                                          "width "
                                                          "is not a valid "
                                                          "positive "
                                                          "whole number. "
                                                          "Please re-enter.");
                           }
                        }
                        tempNum2 = std::stoi(numInput2);
                        if (tempNum2 < 3){
                            throw std::invalid_argument("INVALID ENTRY: Please "
                                              "enter a width of at least 3. "
                                              "Please re-enter (length and "
                                              "width).");
                        }
                        if (tempNum2 % 2 == 0) {
                           throw std::invalid_argument("INVALID ENTRY: Please "
                                                       "make "
                                                       "sure the width is"
                                                       " an odd whole number. "
                                                       "Please re-enter.");
                        }

                        if (stream >> extra) {
                           throw std::invalid_argument("INVALID ENTRY: "
                                                       "Additional input"
                                                       " was found. "
                                                       "Please enter only one "
                                                       "number. "
                                                       "Please re-enter.");
                        }
                        validWidth = true; 
                     }
                  } 
                  catch (const std::invalid_argument& invalidArg) {
                     std::cout << invalidArg.what() << std::endl;
                  }
                  catch (const std::out_of_range& rangeIssue) {
                     std::cout << "INVALID ENTRY: Input is out of range. "
                               << "Please re-enter." << std::endl;
                  }
               }
            }

            if (!finish){
               // Check for any additional input
               if (stream >> extra) {
                  throw std::invalid_argument("INVALID ENTRY: Additional input"
                                              " was found. "
                                              "Please enter only two numbers. "
                                              "Please re-enter.");
              }

               // Found valid length and width
               mLength = tempNum1;
               mWidth = tempNum2;
               validInput = true;
            }
         }

      } 
      catch (const std::invalid_argument& e) {
         std::cout << e.what() << std::endl;
      } 
      catch (const std::out_of_range& e) {
         std::cout << "INVALID ENTRY: Input number is out of range. "
                   << "Please re-enter." << std::endl;
      }
   }
}


//-----------------------------------------------------------------------------
void printMazeStructure(Maze& mazeObj){
   char** mStruct = mazeObj.getMazeStruct();
   unsigned int mLength = mazeObj.getLength();
   unsigned int mWidth = mazeObj.getWidth();
   mcpp::Coordinate start = mazeObj.getStartPoint();

   //Printing basic details and the structure
   std::cout<< "**Printing Maze**" << std::endl;
   std::cout<< "BasePoint: (" << start.x << ", " << start.y << ", " 
            << start.z << ")" << std::endl;
   std::cout<< "Structure:" << std::endl;
   
   for (unsigned int row = 0; row < mWidth; row++) {
      for (unsigned int col = 0; col < mLength; col++) {
         std::cout << mStruct[row][col];
         
      }
      std::cout << std::endl;
   }
   std::cout << "**End Printing Maze**";
}
//-----------------------------------------------------------------------------

//=============================================================================
//=============================================================================

void recursiveMazeFormation(char** mazeStructure, int z, int x, int width,
                             int length, 
                             std::vector<int>& zMovements, 
                             std::vector<int>& xMovements, 
                             std::mt19937& engine, bool mode) {
    
    //Will be used for directions to access movements and act as indices
    std::vector<int> directions = {0, 1, 2, 3};
    
    /*
     *Shuffle if in normal mode for randomness
     *Testing mode will maintain UP, RIGHT, DOWN, LEFT
    */
    if (!mode) {
        std::shuffle(directions.begin(), directions.end(), engine);
    } 
    
    // Try moving in all 4 directions
    for (int i = 0; i < 4; ++i) {
        int dirVal = directions[i];
        int nextZ = z + zMovements[dirVal];
        int nextX = x + xMovements[dirVal];

        //Check if next cell is within the valid bounds and not visited
        if (nextZ > 0 && nextX > 0 && nextZ < width && nextX < length && 
            mazeStructure[nextZ][nextX] == ' ') {
            int wallZ = z + zMovements[dirVal] / 2;
            int wallX = x + xMovements[dirVal] / 2;

            //Carving wall and the cell
            mazeStructure[wallZ][wallX] = '.';
            mazeStructure[nextZ][nextX] = '.';

            // Recursion
            recursiveMazeFormation(mazeStructure, nextZ, nextX, width, length, 
                                 zMovements, xMovements, engine, mode);
        }
    }
}

Maze generateRandomMaze(mcpp::MinecraftConnection& mc, bool mode, 
                        bool& finish, bool applyExtension) {
    //Clearing buffer
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    //Getting basepoint coordinate of player
    mcpp::Coordinate startCoord;
    Maze mazeObj;
    promptInputGeneral("done", "In Minecraft, navigate to where you "
                       "need the maze to be "
                       "built in Minecraft and type - done:", finish, true);
    if (!finish){
       startCoord = mc.getPlayerPosition();
       //startCoord.y = mc.getHeight(startCoord.x, startCoord.z) + 1;
    
       // Getting maze length and width from the user
       unsigned int length = 0;
       unsigned int width = 0;
    
       readMazeSize(length, width, finish);
       if (!finish){
          Maze mazeObj2(startCoord, length, width, mode);
          mazeObj = mazeObj2;
          char** mazeStructure = mazeObj.getMazeStruct();

          /*
           * Step 1: Create starter maze with outer walls and gaps 
           * in odd numbered-cells
          */
          for (unsigned int i = 0; i < width; ++i) {
            std::fill(mazeStructure[i], mazeStructure[i] + length, 'x');
         }
          for (unsigned int i = 1; i < width; i += 2) {
             for (unsigned int j = 1; j < length; j += 2) {
                mazeStructure[i][j] = ' ';
             }
          }
          
          // Step 2: Setting the maze creation starting point
          unsigned int startX = 0;
          unsigned int startZ = 0;
          std::random_device randDev;
          std::mt19937 engine(randDev());
   
          // Testmode
          if (mode) { 
            // Start at (1,1)
             startX = 1;
             startZ = 1;
             // Gate (1,0)
             mazeStructure[1][0] = '.'; 
          } 
          else {
             /*
              * Normal mode
              * Randomly select a starting position
             */
             do {
                startX = 1 + 2 * (engine() % ((length - 1) / 2));
                startZ = 1 + 2 * (engine() % ((width - 1) / 2));
             } while ((startX != 1 && startX != length - 2) && 
                      (startZ != 1 && startZ != width - 2));

             // Create gate 
             if (startZ == 1) {
               mazeStructure[0][startX] = '.';
             } 
             else if (startZ == width - 2) {
               mazeStructure[width - 1][startX] = '.';
             }
             else if (startX == 1) {
               mazeStructure[startZ][0] = '.';
             } 
             else if (startX == length - 2) {
               mazeStructure[startZ][length - 1] = '.';
             }
          }

          // Mark the starting point with '.'
          mazeStructure[startZ][startX] = '.';

          // Step 3: (Recursive carving) UP, RIGHT, DOWN, LEFT
          std::vector<int> zMovements = {-2, 0, 2, 0}; 
          std::vector<int> xMovements = {0, 2, 0, -2}; 
          recursiveMazeFormation(mazeStructure, startZ, startX, width, length, 
                               zMovements, xMovements, engine, mode);

          ///////////////////////Keerthi Kudipudi////////////////////////////
          if (applyExtension) {
              randomMazeExtension(mc, startCoord, mazeObj);
              
          }
         //////////////////////Keerthi Kudipudi /////////////////////////////

         // Print the randomly generated maze structure
         printMazeStructure(mazeObj);
         }
       }
    return mazeObj;
}

///////////////////////////////////////////////////////////////////////////////

  void readMazeStructure(Maze& mazeObj, bool& finish) {
    // Access maze structure, length, and width through the mazeObj
    char** mStruct = mazeObj.getMazeStruct();
    unsigned int mLength = mazeObj.getLength();
    unsigned int mWidth = mazeObj.getWidth();
  
    std::cout << "Enter the maze structure (as a grid): " << std::endl;
    std::string rowInput = "";
    bool validStructure = false;
    int exitCount = 0;
   

    // Clearing array before commencing
    for (unsigned int i = 0; i < mWidth; ++i) { 
        for (unsigned int j = 0; j < mLength; ++j) {
            mStruct[i][j] = '\0';
        }
    }
    
    // Until a valid structure is entered
    while (!finish && !validStructure) {
        validStructure = true;
        exitCount = 0;
        //Resetting input
        bool retry = false;  

        // Read each row separately
        unsigned int row = 0;
        while (!finish && row < mWidth && validStructure && !retry) {
            std::getline(std::cin, rowInput);

            // Check and handle input stream issues
            if (std::cin.eof() || std::cin.bad()) {
                std::cerr << "\nERROR: Input error. Terminating procedure." 
                          << std::endl;
                //Clear input buffer
                std::cin.clear();  
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                                '\n');
                validStructure = false;
                retry = true;
                finish = true; 
            }
            if (!finish){

               //Get input again if errors were encountered earlier
               if (retry) {
                   validStructure = false;
                   //Exit loop
                   row = mWidth;  
               } 
               else {
                   /*
                    *Ensuring the row length and characters entered for the row
                    *match (input should be in grid format) 
                   */
                   if (rowInput.length() != mLength) {
                       std::cerr << "INVALID ENTRY: Every row must have "
                                 << "exactly " 
                                 << mLength << " characters." << std::endl;
                       validStructure = false;
                       retry = true;
                       //Exit loop
                       row = mWidth;  
                   } 
                   else {
                       // Checking the characters in the row.
                       unsigned int col = 0;
                       while (col < mLength && validStructure && !retry) {
                           char readChar = std::tolower(rowInput[col]);

                           // Check if either 'x' or '.'
                           if (readChar != 'x' && readChar != '.') {
                               std::cerr << "INVALID ENTRY: Please enter "
                                         << "'x' or '.' only." << std::endl
                                         << "First Error encountered at row " 
                                         << row + 1 
                                         << ", column " 
                                         << col + 1 << "."
                                         << std::endl;
                               validStructure = false;
                               retry = true;
                               //Exit Loop
                               row = mWidth;  
                           }

                           // Checking if maze has only one exit in the border
                           bool isBorder = (row == 0 || row == mWidth - 1 || 
                                           col == 0 || col == mLength - 1);
                           if (isBorder && readChar == '.') {
                               exitCount++;
                           }

                           // If the character is valid, store it
                           if (validStructure && !retry) {
                               mStruct[row][col] = readChar;
                          }

                           col++;  
                       }
                   }
               }

               if (!retry) {
                  //If no need to restart entry, increment column
                   row++; 
               }
            }
           }

        if (!finish) {

           // Check if there is exactly one exit in the border
           if (validStructure && !retry) {
               if (exitCount != 1) {
                   std::cerr << "INVALID ENTRY: Maze must have exactly one "
                             << "exit (one '.' in the border). Found " 
                            << exitCount << "." << std::endl;
                   validStructure = false;
                   retry = true;
               }
           }

           // Check if passage width is of one block
           if (validStructure && !retry) {
               bool invalidPassage = false;

               for (unsigned int row = 1; row < mWidth - 1 && 
                  validStructure; ++row) {
                  for (unsigned int col = 1; col < mLength - 1 && 
                     validStructure; ++col) {
                     if (mStruct[row][col] == '.') {
                        int passageWidthCheck = 0;

                        //Checking characters on the top, top right and right
                        if (mStruct[row - 1][col] == '.'){
                           passageWidthCheck++;
                        }   
                        if (mStruct[row - 1][col + 1] == '.'){
                           passageWidthCheck++; 
                        } 
                        if (mStruct[row][col + 1] == '.'){
                           passageWidthCheck++;
                        }   

                        /* Having the following is invalid
                         * ..
                         * ..
                        */

                        if (passageWidthCheck > 2) {
                            std::cerr << "INVALID ENTRY: Maze passages must "
                                      << "only be one block wide. First "
                                      << "Error encountered at row " 
                                      << row + 1 << ", column " << col + 1  
                                      << "." << std::endl;
                            invalidPassage = true;
                            validStructure = false;
                        }
                     }
                  }
               }
               // Checking for invalid passages
               if (invalidPassage) {
                  std::cerr << "Please re-enter" << std::endl;
                  validStructure = false;
                  retry = true;
               } 
            }

            if (!validStructure || retry) {
               std::cerr << "Note: The maze should have " << mWidth 
                         << " rows and " 
                         << mLength << " columns. It must be entered in grid "
                         << "format." << std::endl;
           }
        }
      }


    if (!finish){
      bool temp = promptInputGeneral("yes", "Would you like to check for any"
                                     " loops or isolations and have them "
                                    "Auto-Fixed? Enter 'yes' or any other "
                                    "to ignore.", finish, false);
      if (!finish && temp){
         enhancement3(mazeObj);
      }
    }

}



bool promptInputGeneral(std::string checkString, std::string prompt, 
                        bool& finish, bool loopTillObtained) {

   std::cout << prompt << std::endl;
   bool gotInput = false;
   bool mulLoop = true;
   //Checking user's input;
   while (!gotInput && !finish && mulLoop) {
      mulLoop = loopTillObtained;
      try {
         std::string proceed;
         std::getline(std::cin, proceed);

         if (std::cin.bad() || std::cin.eof()) {
            std::cerr << "\nERROR: Input error. Terminating procedure." 
                      << std::endl;
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            finish = true;
            
        }

        if (!finish){
           //If nothing was entered
           if (proceed.empty() && mulLoop) {
              std::cout << "ERROR: No input received. Please re-enter."
                        << std::endl;
           } 
           else {
              /*
               *Getting ready to ignore any leading/trailing whitespace 
               *in user input
              */
              size_t starting = proceed.find_first_not_of(' ');
              size_t ending = proceed.find_last_not_of(' ');
            
              if (starting != std::string::npos && ending != std::string::npos){
                 proceed = proceed.substr(starting, ending - starting + 1);
              }
         

              for (char& letter : proceed) {
                 letter = std::tolower(static_cast<unsigned char>(letter));
              }

              if (proceed == checkString) {
                 gotInput = true;  
               
              } 
              else {
                 if (mulLoop){
                    throw std::invalid_argument("INVALID INPUT. "
                                                "Please re-enter.");
                 }
              }
           }
        }
      }
      catch (const std::invalid_argument& invalidArgIssue) {
         std::cout << invalidArgIssue.what() << std::endl;
      }
   }
   return gotInput;
}


void enhancement3(Maze& mazeObj){
   char** mStruct = mazeObj.getMazeStruct();
   unsigned int mLength = mazeObj.getLength();
   unsigned int mWidth = mazeObj.getWidth();
   std::cout << "---CHECKING ISOLATION AND LOOPS---" << std::endl;
   // ***** New Validation Part *******

   // Creating a copy version of the original maze
   char** mazeCopy = new char*[mWidth];
   for (unsigned int i = 0; i < mWidth; ++i) {
       mazeCopy[i] = new char[mLength];
       std::copy(mStruct[i], mStruct[i] + mLength, mazeCopy[i]);
   }

   // Creatint an array to track visited cells during flood-fill
   bool** visited = new bool*[mWidth];
   for (unsigned int i = 0; i < mWidth; ++i) {
      visited[i] = new bool[mLength]();
   }

   //Storing coordinates of maze exit. Initial value is invalid.
   unsigned int exitZ = mWidth;  
   unsigned int exitY = mLength;


   //Flood-fill for passages (Helper function)
   auto floodFillPassage = [&](unsigned int startZ, unsigned int startX) {
      std::queue<std::pair<unsigned int, unsigned int>> queue;
      queue.push({startZ, startX});
      //Marking visited points
      visited[startZ][startX] = true;

      int zDirections[4] = {0, 1, 0, -1};
      int xDirections[4] = {1, 0, -1, 0};

      //Until all cells are processed
      while (!queue.empty()) {
         auto [currentZ, currentX] = queue.front();
         queue.pop();
         //Checking other possible places to visit
         for (int dir = 0; dir < 4; ++dir) {
            unsigned int newZ = currentZ + zDirections[dir];
            unsigned int newX = currentX + xDirections[dir];

            if (newZ < mWidth && newX < mLength && !visited[newZ][newX] && 
               mazeCopy[newZ][newX] == '.') {
               visited[newZ][newX] = true;
               queue.push({newZ, newX});
            }
         }  
      }
   };

   //Flood-fill for walls (Helper function)
   auto floodFillWall = [&](unsigned int startZ, unsigned int startX) {
      std::queue<std::pair<unsigned int, unsigned int>> queue;
      queue.push({startZ, startX});
      visited[startZ][startX] = true;

      int zDirections[4] = {0, 1, 0, -1};
      int xDirections[4] = {1, 0, -1, 0};
    
      //Until all cells are processed
      while (!queue.empty()) {
         auto [currentZ, currentX] = queue.front();
         queue.pop();
         //Checking other possible places to visit
         for (int dir = 0; dir < 4; ++dir) {
            unsigned int newZ = currentZ + zDirections[dir];
            unsigned int newX = currentX + xDirections[dir];

            if (newZ < mWidth && newX < mLength && !visited[newZ][newX] && 
               mazeCopy[newZ][newX] == 'x') {
               visited[newZ][newX] = true;
               queue.push({newZ, newX});
            }
         }
      }
   };

   //////////Isolation check helper function//////////////
   auto fixIsolation = [&](std::vector<std::pair<unsigned int,
                           unsigned int>>& cells) {
      bool hasIsolation = true;
   
      // Fixing isolation
      while (hasIsolation) {
         hasIsolation = false;

         for (const auto& [i, j] : cells) {
            if (mazeCopy[i][j] == '.' && !visited[i][j] && !hasIsolation) {
               hasIsolation = true;
               std::cerr << "Fixing Isolation at (" << i + 1 << ", " << j + 1 
                         << ")." << std::endl;

               int zDirections[4] = {0, 1, 0, -1};
               int xDirections[4] = {1, 0, -1, 0};
               bool foundConnection = false;

               // Breadth-First Search to go outwards in layers form isolation
               std::queue<std::pair<unsigned int, unsigned int>> queue;
               std::vector<std::vector<bool>> checked(mWidth, 
                                                     std::vector<bool>(mLength,
                                                     false));
               queue.push({i, j});
               checked[i][j] = true;

               // Layer-by-layer search for a passage to connect to
               while (!queue.empty() && !foundConnection) {
                  auto [currentZ, currentX] = queue.front();
                  queue.pop();

                  // Check up, down, left and right
                  for (int dir = 0; dir < 4 && !foundConnection; ++dir) {
                     unsigned int newZ = currentZ + zDirections[dir];
                     unsigned int newX = currentX + xDirections[dir];

                     if (newZ < mWidth && newX < mLength && 
                        !checked[newZ][newX]) {
                        checked[newZ][newX] = true;

                        // Check if there are passages adjacent to walls
                        if (mazeCopy[newZ][newX] == 'x') {
                           bool border = (newZ == 0 || 
                                                newZ == mWidth - 1 || 
                                                newX == 0 || 
                                                newX == mLength - 1);
                           if (!border || (newZ == exitZ && 
                               newX == exitY)) {
                              // Check for adjacent passages
                              for (int adjDir = 0; adjDir < 4 && 
                                   !foundConnection; ++adjDir) {
                                 unsigned int adjZ = newZ + zDirections[adjDir];
                                 unsigned int adjX = newX + xDirections[adjDir];

                                 // Connect to passage if found
                                 if (adjZ < mWidth && adjX < mLength && 
                                    mazeCopy[adjZ][adjX] == '.' && 
                                    visited[adjZ][adjX]) {
                                    foundConnection = true;
                                    mazeCopy[newZ][newX] = '.';
                                    std::cerr << "Connecting passage at (" 
                                              << newZ + 1 
                                              << ", " 
                                              << newX + 1 
                                              << ")." << std::endl;
                                    floodFillPassage(i, j);  
                                  }
                              }
                            }
                        }

                        // If a direct passage is found, connect to it
                        if (!foundConnection && mazeCopy[newZ][newX] == '.' && 
                            visited[newZ][newX]) {
                           foundConnection = true;
                           std::cerr << "Connecting passage at (" 
                                     << newZ + 1 
                                     << ", " << newX + 1 
                                     << ")." << std::endl;
                           floodFillPassage(i, j);  
                        }

                        // Continue expanding if still not connected
                        if (!foundConnection) {
                           queue.push({newZ, newX});
                        }
                     }
                  }
               }
            }
          }

         //Reset visited array inorder to check connectivity again
         for (unsigned int i = 0; i < mWidth; ++i) {
            std::fill(visited[i], visited[i] + mLength, false);
         }
         //Starting floodfill again from entrance/exit
         floodFillPassage(exitZ, exitY);
      }
   };
   
   
   /////Loop Check helper function//////
   auto fixLoops = [&](std::vector<std::pair<unsigned int,
                        unsigned int>>& cells) {
      // Flood-fill walls along outer boundaries
      for (unsigned int i = 0; i < mWidth; ++i) {
         if (mazeCopy[i][0] == 'x' && !visited[i][0]) {
            floodFillWall(i, 0);
         }
         if (mazeCopy[i][mLength - 1] == 'x' && !visited[i][mLength - 1]) {
            floodFillWall(i, mLength - 1);
         }
      }
      for (unsigned int j = 0; j < mLength; ++j) {
         if (mazeCopy[0][j] == 'x' && !visited[0][j]) {
            floodFillWall(0, j);
         }
         if (mazeCopy[mWidth - 1][j] == 'x' && !visited[mWidth - 1][j]) {
            floodFillWall(mWidth - 1, j);
         }
      }

      // Check for unvisited walls indicating loops
      for (const auto& [i, j] : cells) {
         if (mazeCopy[i][j] == 'x' && !visited[i][j]) {
            std::cerr << "Fixing Loop at (" << i + 1 << ", " 
                      << j + 1 << ")." << std::endl;

            int zDirections[4] = {0, 1, 0, -1};
            int xDirections[4] = {1, 0, -1, 0};
            bool connected = false;

            for (int dir = 0; dir < 4 && !connected; ++dir) {
               unsigned int newZ = i + zDirections[dir];
               unsigned int newX = j + xDirections[dir];

               if (newZ < mWidth && newX < mLength && 
                   mazeCopy[newZ][newX] == '.') {
                  for (int dir2 = 0; dir2 < 4 && !connected; ++dir2) {
                     unsigned int adjacentZ = newZ + zDirections[dir2];
                     unsigned int adjacentX = newX + xDirections[dir2];

                     if (adjacentZ < mWidth && adjacentX < mLength &&
                        mazeCopy[adjacentZ][adjacentX] == 'x' && 
                        visited[adjacentZ][adjacentX]) {
                        mazeCopy[newZ][newX] = 'x';
                        std::cerr << "Added wall at (" << newZ + 1 
                                  << ", " << newX + 1 << ")." << std::endl;
                        floodFillWall(newZ, newX);
                        connected = true;
                     }
                  }
                }
             }
         }
      }
   };



   // Identifying the exit that is in the border
   // exitZ == mWidth ensures finding of exactly one exit/entrance
   for (unsigned int i = 0; i < mWidth; ++i) {
      if (mazeCopy[i][0] == '.' && exitZ == mWidth) {
         exitZ = i;
         exitY = 0;
      }
      if (mazeCopy[i][mLength - 1] == '.' && exitZ == mWidth) {
         exitZ = i;
         exitY = mLength - 1;
      }
   }
   for (unsigned int j = 0; j < mLength; ++j) {
      if (mazeCopy[0][j] == '.' && exitZ == mWidth) {
         exitZ = 0;
         exitY = j;
      }
      if (mazeCopy[mWidth - 1][j] == '.' && exitZ == mWidth) {
         exitZ = mWidth - 1;
         exitY = j;
      }
   }

   // Start floodfill from entrance/exit
   floodFillPassage(exitZ, exitY);


   std::vector<std::pair<unsigned int, unsigned int>> cells;
   for (unsigned int i = 0; i < mWidth; ++i) {
      for (unsigned int j = 0; j < mLength; ++j) {
         //Adding pair to the end of the vector
         cells.emplace_back(i, j);
      }
   }
   //Shuffling elements
   std::shuffle(cells.begin(), cells.end(), 
   std::default_random_engine(std::random_device{}()));

   //Finding & Fixing isolation
   fixIsolation(cells);


   // Resetting visisted array
   for (unsigned int i = 0; i < mWidth; ++i) {
      std::fill(visited[i], visited[i] + mLength, false);
   }

   // Finding and fixing loops
   fixLoops(cells);


   //Ensuring passages are one block wide

   for (unsigned int row = 1; row < mWidth - 1; ++row) {
      for (unsigned int col = 1; col < mLength - 1; ++col) {
         //Checking top, top-right and right
         if (mazeCopy[row][col] == '.' &&
            mazeCopy[row - 1][col] == '.' &&
            mazeCopy[row - 1][col + 1] == '.' &&
            mazeCopy[row][col + 1] == '.') {

            bool wallAdded = false;

           
            if (row - 1 < mWidth && col + 1 < mLength &&
               mazeCopy[row - 1][col + 1] == '.' &&
               !(row - 1 == exitZ && col + 1 == exitY)) {
               mazeCopy[row - 1][col + 1] = 'x';
               wallAdded = true;
            }

            if (!wallAdded) {
               if (row - 1 < mWidth && mazeCopy[row - 1][col] == '.' && 
                  !(row - 1 == exitZ && col == exitY)) {
                  mazeCopy[row - 1][col] = 'x';
                  wallAdded = true;
                } 
                else if (col + 1 < mLength && mazeCopy[row][col + 1] == '.' && 
                        !(row == exitZ && col + 1 == exitY)) {
                   mazeCopy[row][col + 1] = 'x';
                   wallAdded = true;
                }
            }
            //Resetting visited array and doing floodfill and checking isolation
            for (unsigned int i = 0; i < mWidth; ++i) {
                std::fill(visited[i], visited[i] + mLength, false);
            }
            floodFillPassage(exitZ, exitY);
         }
      }
   }


   //Check isolation again after checking passages  
   fixIsolation(cells);


   // Cleanup the visited array
   for (unsigned int i = 0; i < mWidth; ++i) {
      delete[] visited[i];
   }
   delete[] visited;

   // Copy the fixed maze back to the original structure 
   for (unsigned int i = 0; i < mWidth; ++i) {
      std::copy(mazeCopy[i], mazeCopy[i] + mLength, mStruct[i]);
      delete[] mazeCopy[i];
   }
   delete[] mazeCopy;

   std::cerr << "\nMaze validation complete.\n" << std::endl;


}

// ////////////////////Keerthi Kudipudi start ////////////////////////////////


void randomMazeExtension(mcpp::MinecraftConnection& mc, 
                         const mcpp::Coordinate& startCoord, 
                         Maze& myMaze) {
    char** mazeStructure = myMaze.getMazeStruct();
    unsigned int length = myMaze.getLength();
    unsigned int width = myMaze.getWidth();

    // Check for obstacles and mark walls in the maze structure
    bool obstaclesDetected = false;
    for (unsigned int z = 0; z < width; ++z) {
        for (unsigned int x = 0; x < length; ++x) {
            mcpp::Coordinate blockCoord(startCoord.x + x, 
            startCoord.y, startCoord.z + z);
            mcpp::Coordinate checkCoord(blockCoord.x, 
            startCoord.y + 1, blockCoord.z);
            mcpp::BlockType blockType = mc.getBlock(checkCoord);

            // If there's any non-air block at base height + 1, it's a wall
            if (blockType != mcpp::BlockType(mcpp::Blocks::AIR)) {
                mazeStructure[z][x] = ' '; 
                obstaclesDetected = true;
            }
        }
    }

    if (!obstaclesDetected) {
        std::cout << "No walls detected. Maze structure preserved.\n";
    } else {
        std::cout << "Walls detected and marked in maze structure.\n";

        // After detecting obstacles, check for existing exits
        bool exitExists = false;
        for (unsigned int z = 0; z < width && !exitExists; ++z) {
            for (unsigned int x = 0; x < length; ++x) {
                if (mazeStructure[z][x] == '.') {
                    exitExists = true;
                }
            }
        }

        // Create an exit if none exists
        if (!exitExists) {
            std::cout << "No exit found. Attempting to create one...\n";

            bool exitCreated = false;
            mcpp::Coordinate exitCoord;
            exitCoord.y = startCoord.y + 1;

            // Define corner positions
            struct ExitPosition {
                unsigned int x, z;
            };
            ExitPosition corners[] = {
                {length - 1, width - 1}, 
                {0, 0},                  
                {length - 1, 0},         
                {0, width - 1}           
            };

            // Check each corner for a valid exit position
            for (const auto& corner : corners) {
                if (!exitCreated) {
                    exitCoord.x = startCoord.x + corner.x;
                    exitCoord.z = startCoord.z + corner.z;
                    mcpp::BlockType blockType = mc.getBlock(exitCoord);

                    if (blockType == mcpp::BlockType(mcpp::Blocks::AIR)) {
                        mazeStructure[corner.z][corner.x] = '.';
                        exitCreated = true;
                    }
                }
            }

            if (!exitCreated) {
                std::cout << "All corner exits are blocked. No exit created.\n";
            }
        } 
            else {
            std::cout << "Exit already exists. No changes made.\n";
        }
    }
}

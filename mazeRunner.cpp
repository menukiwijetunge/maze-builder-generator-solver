#include <iostream>
#include <mcpp/mcpp.h>
#include "menuUtils.h"
#include "Maze.h"
#include "Agent.h"

////////////////////---- Menuki Wijetunge - start ----////////////////////////
#include "makeMaze.h"
////////////////////---- Menuki Wijetunge - end ----/////////////////////////
#define NORMAL_MODE 0
#define TESTING_MODE 1

enum States{
    ST_Main,
    ST_GetMaze,
    ST_BuildMaze,
    ST_RandomMaze,
    ST_SolveMaze,
    ST_EscapeRoute,
    ST_Creators,
    ST_Exit
};

////////////////////---- Menuki Wijetunge - start ----////////////////////////
int main(int numArg, char* args[]){
    bool mode = NORMAL_MODE; 
                  // false;  
    bool terminateProgram = false;

    
    for(int i = 1; i < numArg; i++) {
       std::string checkArg = args[i];
       if(checkArg == "-testmode") {
          mode = TESTING_MODE;  
       }
    }
    if(mode) {
       std::cout << "TESTING MODE.\n";
        
    } 
    else {
       std::cout << "NORMAL MODE.\n";
    }

////////////////////---- Menuki Wijetunge - end ----/////////////////////////
 ////---- Keerthi Kudipudi  - writing the basic menue to the terminal  ----/////               

    printStartText();

    mcpp::MinecraftConnection mc; 
    mc.doCommand("time set day"); 
    mcpp::Coordinate startCoord;
    States curState = ST_Main;
                     Maze maze;
    Maze myMaze; 
    bool mazeGenerated = false;
    bool mazeBuilt = false;
    // Add a variable to track if enhancement mode is enabled
    bool enhancementMode = false;
    // State machine for menu        
    while (curState != ST_Exit) {
        if (curState == ST_Main) {
            // Display the main menu and get user input
            printMainMenu();
            int choice = 0;
            std::cin >> choice;
        
        // Handle end-of-input (Ctrl+D)
        if (std::cin.eof() || std::cin.bad()) {
            //Clear input buffer
            std::cin.clear();  
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
            std::cerr <<"EOF error Terminating the program." 
            << std::endl;
            curState = ST_Exit;
        } 
            // Check if input is invalid (not an integer)
        else if (std::cin.fail()) {
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>
            ::max(), '\n'); 
            std::cout << "Input Error: Enter a number between 1 and 5." 
            << std::endl;
            curState = ST_Main; 
        }

        else if (std::cin.peek() != '\n') {
            std::cin.ignore(std::numeric_limits<std::streamsize>
            ::max(), '\n'); 
            curState = ST_Main; 
        }
        else if (choice < 1 || choice > 5) {
            std::cout << "Input Error: Enter a number between 1 and 5." 
            << std::endl;
            curState = ST_Main; 
        }
            // Change state based on user input
        if (choice == 1) {
                curState = ST_GetMaze;
        } 
        else if (choice == 2) {
            // checks weather the maze has be generated or not 
            if (!mazeGenerated) {
                std::cout << "Input Error: Please generate a maze "
                <<"before building it in Minecraft." << std::endl;   
            } 
            else{ 
                curState = ST_BuildMaze;
            } 
        } 
        else if (choice == 3) { 
                ////////////////////////---- Disha - start ----///////////////////////
                //validation
                if (mazeGenerated) {
                    if (mazeBuilt) {
                        curState = ST_SolveMaze;
                    }
                    else {
                        std::cout << "Error: Please build a maze in Minecraft before solving it." << std::endl;
                    }
                }
                else {
                    std::cout << "Error: Please generate and build a maze in Minecraft before solving it." << std::endl;
                }
                ////////////////////////---- Disha - end ----///////////////////////
            } else if (choice == 4) {
                curState = ST_Creators;
            } else if (choice == 5) {
               myMaze.revertChanges(mc); 
                curState = ST_Exit;
                
            } 
            choice = 0;
        } 
        else if (curState == ST_GetMaze) {
            // Display the maze generation menu
            printGenerateMazeMenu();
            int mazeChoice = 0;
            std::cin >> mazeChoice;
            if (std::cin.eof() || std::cin.bad()) {
               //Clear input buffer
               std::cin.clear();  
               std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                               '\n');
               std::cerr << "\nERROR: Input error. Terminating procedure." 
                         << std::endl;
               curState = ST_Exit;
            } 
            // Check if input is invalid (not an integer)
            else if (std::cin.fail()) {
               std::cin.clear(); 
               std::cin.ignore(std::numeric_limits<std::streamsize>
               ::max(), '\n');
               std::cout << "Input Error: Enter a valid number between 1 "
                         <<  "and 3." << std::endl;
               curState = ST_GetMaze; 
            }

            // Handle the maze generation options
            else if (mazeChoice == 1) {
                ///////////////---- Menuki Wijetunge - start ----//////////////
                std::cout << std::endl;                
                myMaze = readFromTerminal(mc, mode, terminateProgram);
                std::cout << std::endl;
                if (!terminateProgram){
                    curState = ST_Main;
                    mazeGenerated = true;
                }
                else {
                    curState = ST_Exit;
                    
                }            
                ///////////////---- Menuki Wijetunge - end ----///////////////
                
            } 
            else if (mazeChoice == 2) {
                 curState = ST_RandomMaze;
                
            } 
            else if (mazeChoice == 3){
                curState = ST_Main;  
            }
            else if ((mazeChoice < 1) || (mazeChoice > 3)){
                std::cout << "Input Error: Enter a valid number between 1 "
                         <<  "and 3." << std::endl;
                curState = ST_GetMaze; 
            }
        }
        
        // Inside the ST_RandomMaze state
        else if (curState == ST_RandomMaze) {
           generateRandomMazeMenu();
           int randomChoice = 0;
           std::cin >> randomChoice;

           if (std::cin.eof() || std::cin.bad()) {
              //Clear input buffer
              std::cin.clear();  
              std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                              '\n');
              std::cerr << "\nERROR: Input error. Terminating procedure." 
                        << std::endl;
              curState = ST_Exit;
           } 
           // Check if input is invalid (not an integer)
           else if (std::cin.fail()) {
              std::cin.clear(); 
              std::cin.ignore(std::numeric_limits<std::streamsize>
              ::max(), '\n');
              std::cout << "Input Error: Enter a valid number between 1 "
                        <<  "and 3." << std::endl;
              curState = ST_RandomMaze; 
           }
           else if ((randomChoice < 1) || (randomChoice > 3)){
              std::cout << "Input Error: Enter a valid number between 1 "
                        <<  "and 3." << std::endl;
              curState = ST_RandomMaze; 
           }

           // Process the valid randomChoice input
           else if (randomChoice == 1) {
              myMaze = generateRandomMaze(mc, mode, terminateProgram, false);
              enhancementMode = false;
              mazeGenerated = true; 
              curState = ST_Main;
 

           } 
           else if (randomChoice == 2) {
              myMaze = generateRandomMaze(mc, mode, terminateProgram, true);
              enhancementMode = true; 
              mazeGenerated = true;
              curState = ST_Main;
  
           } 
           else if (randomChoice == 3) {
              curState = ST_Main;
           }

           // Check if the program should terminate
           if (terminateProgram) {
             curState = ST_Exit;      
           }            
        }
        // Modify the ST_BuildMaze state to build the maze
        else if (curState == ST_BuildMaze) {
            if (mazeGenerated) {  
                if (enhancementMode) {
                    std::cout << "Building Maze in Minecraft..." << std::endl;

            myMaze.buildStructureExtension(mc, myMaze);
                } else {
                    std::cout << "Building Maze in Minecraft..." << std::endl;

            myMaze.buildStructure(mc, myMaze);
                }
                mazeBuilt = true;
            } else {
                std::cout << "Input Error: Please generate a" 
                << "maze before building it in Minecraft." << std::endl;
            }
            curState = ST_Main;  
        }

        else if (curState == ST_SolveMaze) {
            ////////////////////////---- Disha - start ----///////////////////////
            // Display the maze solving options
            printSolveMazeMenu();
            int solveChoice;
            std::cin >> solveChoice;
            Agent agent(mc.getPlayerPosition());
            if (std::cin.eof() || std::cin.bad()) {
               //Error Handling: Clear input buffer upon serious errors
               std::cin.clear();  
               std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                               '\n');
               std::cerr << "\nERROR: Input error. Terminating procedure." 
                         << std::endl;
               curState = ST_Exit;
            } 
            //Validation: integer check
            else if (std::cin.fail()) {
               std::cin.clear(); 
               std::cin.ignore(std::numeric_limits<std::streamsize>
               ::max(), '\n');
               std::cout << "Input Error: Enter a valid number between 1 "
                         <<  "and 3." << std::endl;
               curState = ST_SolveMaze; 
            }
            else if (solveChoice == 1) {
                std::cout << "Solving manually..." << std::endl;
                agent.solveManually(mc, myMaze, false);
            } 
            else if (solveChoice == 2) {
                bool agentInMaze = agent.agentInMaze(mc, myMaze, mc.getPlayerPosition());
                if (agentInMaze) {
                    curState = ST_EscapeRoute;
                }
                else {
                    std::cout << "Input Error: You must be in the maze to see an escape route."
                    << " Try solving manually first." << std::endl;
                    curState = ST_SolveMaze;
                }
            }
            else if (solveChoice == 3) {
                curState = ST_Main;
            }
            else if ((solveChoice < 1) || (solveChoice > 3)){
                std::cout << "Input Error: Enter a valid number between 1 "
                          <<  "and 3." << std::endl;
                curState = ST_SolveMaze; 
            }
        }
        else if (curState == ST_EscapeRoute) {
            printEscapeRouteMenu();
            Agent agent(mc.getPlayerPosition());
            int escapeChoice = 0;
            std::cin >> escapeChoice;
            if (std::cin.eof() || std::cin.bad()) {
                //Error Handling: Clear input buffer upon serious errors
                std::cin.clear();  
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                                '\n');
                std::cerr << "\nERROR: Input error. Terminating procedure." 
                            << std::endl;
                curState = ST_Exit;
            } 
            //Validation: integer check
            else if (std::cin.fail()) {
                std::cin.clear(); 
                std::cin.ignore(std::numeric_limits<std::streamsize>
                ::max(), '\n');
                std::cout << "Input Error: Enter a valid number between 1 "
                            <<  "and 3." << std::endl;
                curState = ST_SolveMaze; 
            }
            else if (escapeChoice == 1) {
                bool agentInMaze = agent.agentInMaze(mc, myMaze, mc.getPlayerPosition());
                if (agentInMaze) {
                    std::cout << "Showing Escape Route..." << std::endl;
                    agent.rightHandFollow(mc, myMaze, false);
                    curState = ST_EscapeRoute;
                }
                else {
                    std::cout << "Input Error: You must be in the maze to see an escape route."
                    << " Try solving manually first." << std::endl;
                    curState = ST_SolveMaze;
                }
            }
            else if (escapeChoice == 2) {
                bool agentInMaze = agent.agentInMaze(mc, myMaze, mc.getPlayerPosition());
                if (agentInMaze) {
                    std::cout << "Showing Escape Route..." << std::endl;
                    agent.breadthFirstSearch(mc, myMaze, mc.getPlayerPosition());
                    //agent.rightHandFollow(mc, myMaze, false);
                    curState = ST_EscapeRoute;
                }
                else {
                    std::cout << "Input Error: You must be in the maze to see an escape route."
                    << " Try solving manually first." << std::endl;
                    curState = ST_SolveMaze;
                }
            }
            else if (escapeChoice == 3) {
                curState = ST_SolveMaze;
            }
            else if ((escapeChoice < 1) || (escapeChoice > 3)) {
                std::cout << "Input Error: Enter a valid number between 1 "
                            <<  "and 3." << std::endl;
                curState = ST_SolveMaze; 
            }
            else {
                curState = ST_Exit;
            }
            ////////////////////////---- Disha - end ----///////////////////////
        } 
        else if (curState == ST_Creators) {
            // Display team information
            printTeamInfo();
            curState = ST_Main;  
        }
    }
    printExitMassage();
    return EXIT_SUCCESS;
}
     ///////////////---- Keerthi Kudipudi  -ending ----//////////////                


[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Jwdk2u8p)
# cosc2804-assignment3-template

## CHECKPOINTS:
Checkpoint 1- Spoken to Justin
Checkpoint 2- Spoken to Yediya
Checkpoint 3- Spoken to Yediya
Checkpoint 4- Spoken to Justin


## TASK ALLOCATION:
The task allocation as per page 20, 5.1 of the specification. 
The member numbers below are given to each person below, based on the task 
allocation table given in the specification in 5.1.

**Member 1: Menuki Vinhara Wijetunge (S4062268)**
- Testing: Test to cover Member 1's & Member 2's work
- Base Program: Maze Generation, Generating Random Maze
- Enhancement: E3
- Group Work sections: Read Maze From Terminal, General testing, Main menu,
                       Read Maze From Terminal Testing, Solving Testing,
                       Getting test mode/normal mode arguments.

**Member 2: Disha Dogra**
- Testing: Test to cover Member 2's & Member 3's work
- Solving the maze manually
- Right Hand Follow
- Enhancement: E2
- Group work sections: Main Menu work and validations, Solving Testing, General 
testing

**Member 3: Keerthi Kudipudi** 
- Testing: Test to cover Member 1's & Member 3's work and for Read From Terminal
- Building the Maze
- Cleaning the world 
- Enhancement: E1
- Group Work sections: Read Maze From Terminal, General testing, Main menu,
                       Read Maze From Terminal Testing, Solving Testing,
                       Getting test mode/normal mode arguments.


Vedio 
https://youtu.be/vLYEci2jsok
the vedio was edited and uploded by Keerthi
------------------------------------------------------------------------------
------------------------------------------------------------------------------
## NOTES and/or ASSUMPTIONS

**Member 1: MENUKI WIJETUNGE Notes/Assumptions:**

General Code:
1. startCoord refers to where the maze will start building. (I was told that  
   this is not an issue.)
2. Based on instructions given in class and the Specification, it is assumed 
   that the user must be teleported to a fixed location in test mode for Read 
   from terminal but is not similarly teleported in test mode for generate 
   Random maze.
3. Based on instructions given in class and the Specification, it is assumed  
   that the location for 
   the Base Point of the maze must be the x and z location of the player and 
   the y-coordinate entered must be one unit above the ground,
   getHeight(X, Z) + 1. However, for Generate Random Maze, the Base Point is the
   player's exact location.
4. There are no memory leaks in Member 1: Menuki Vinhara Wijetunge's (S4062268) 
   tasks (Refer to task allocation) above.
5. I have altered the menuUtils that was given in the starter code by 
   moving the definitions that were in the .h file to a .cpp file. This follows
   good design and style.
6. makeMaze.cpp and makeMaze.h is was entirely created by me and 
   dedicated for maze generation 
   and includes Keerthi's enhancement, as it is related, and such sections have 
   been indicated with her name and labels indicating the start and end of her 
   sections. This file seperation is a form of encapsulation, modularisation and
   abstraction, which is discussed futrther in the video.
7. My sections all strictly follow the rules of the c++ style guide.
8. The specification is vague for this particular point, thus an assumption was
   made. In page 5 of the speciofication, it says the length is for the x 
   coordinate (horizontal) and the width is for the z coordinate (vertical).
   However, in page 12, for things to be done under testing mode, in point 2
   it refers to the coordinates as (x,z) but it is supposed to be (z,x) and this
   was the assumption made and implemented. This is seen because in the same 
   page in point 1 of that section, (1,0) is referring to the left and that can 
   only be true if we follow (z,x). This was approved by tutors in class.
9. I implemented the code to get the argument to see if the user wishes to 
   run in test/normal mode.

Enhancement (E3):
1. Toggling of enhancement under read from terminal through the following 
   question:
   "Would you like to check for any loops or isolations and have them "
   Auto-Fixed? Enter 'yes' or any other to ignore."
   Type "yes" to continue with E3 and anything else if Enhancement must not
   be demonstrated.
2. My enhancement E3 uses the function void enhancement3(Maze& mazeObj)

Blackbox Testing:
1. Completed over 33 test cases for Read From terminal, Generate Random Maze
   and some for Solving (over 66 files in total). (Solving is meant to be done
   by Member 2, Disha, and some where done by myself.)
2. To check for eof() errors in blackbox testing, the command that feeds input 
   and gets output must be followed by 2>&1
   For example:
   ```./mazeRunner < inputFileName.input > testname1.out 2>&1```
   (This captures std::cout and std::cerr)
3. GRM is short for Generate Random Maze and RFT is short for Read From 
   Terminal.
4. In Blackbox testing (especially for Generate Random Maze and Read From 
   Terminal), all tests are for edge cases unless specifically indicated as 
   valid. Same applies to member 2's work (Maze Solving tests) that I completed.
5. Did not do blackbox testing for Enhancement as instructed in sepcification 
   and as told not to do so.
6. Valid Cases have not been repeated in seperate files as they are already 
   demonstrated under edge cases of other aspects, 
   so repitition is avoided but every possibility is covered.
7. Covered testing for Normal mode and Test mode as instructed, however, when 
   running, there may be issues caused by randomness in Normal mode, with the 
   random Maze and also the user location must be exactly as in output file.
   (User location issue applies even in test mode in Random Maze Generation).
   As instructed, a random sample/possibility was included in the .expout files 
   for the random elements and it was told that encountering issues such
   as the above should not be a problem.
8. As instructed during class, the files created as a result of running blackbox
   tests, meaning the output files obtained after feeding the input, were 
   deleted.

Video:
1. The video only covers significant ADTs and Design choices (including 
   abstraction, encapsulation, modularisation and more) due to time
   restrictions.
2. In class, it was told that the three minutes per person is a rough value and 
   that there is no limit to the video length, with even 15 to 20 minutes being 
   possible.
3. The code and comments in the video (as seen in VS code) may not be the final 
   version available in the repository. The content that was shown was for 
   illustration purposes. The overall functionality remains the same.

------------------------------------------------------------------------------
------------------------------------------------------------------------------

**Member 2: DISHA DOGRA Notes/Assumptions:**
General code:
1. The validation checking and menu logic for maze solving was covered by me.
2. Agent.h and Agent.cpp were entirely covered by me.
3. Menu.utils printEscapeRouteMenu was also written by me.
4. In the testing mode for the solveManually(), it is to be noted that the base point
   for this implementation is the player's starting position when they generate the
   maze.
5. The specification did not clearly state whether the agent can see the escape
   route only strictly after first doing "Solve Manually", so for this implementation,
   it was assumed that if the player is in the maze, for example if they choose to
   fly or walk into the maze, regardless of whether they have first chosen 
   "Solve Manually", they can see the escape route upon choosing "Show Escape Route".

Right-hand follow:
1. The testing mode instructed the agent's right hand to be oriented such that
   it faces the x-plus direction in Minecraft, which is East, thus the agent
   itself to be oriented facing North. This particular orientation initialisation
   instruction was not made clear in the specification for the normal mode,
   therefore a different method of orientation initialisation was chosen for the
   purposes of demonstrating understanding of the orientation challenge, in which
   the player's right hand faces the x-minus direction in Minecraft, which
   is West, thus the agent itself faced North. Both versions then use a clockwise
   rule to feel whether there is a wall block on their right-hand side.
2. Right step and turn and step takes precedence over moving forward and left-turn,
   which is the devised method for the algorithm, and demonstrated in the order of
   the conditional statements.
3. The lime blocks were placed for half a second, following then a delay of half
   a second as stated in the specification. The specification did not clearly 
   outline the duration for which the lime block was supposed to be placed for, 
   therefore, an assumption of half a second is used.
4. If it happens that a block that is not an air block or an acacia wood plank (wall)
   is in front of the maze exit, then the final lime block that takes the agent 
   successfully out of the maze is placed on top of that/those blocks, followed
   shortly by algorithm termination. It is also placed for a duration of 1 second
   to visibly indicate the end of the escape route. This improvement was added to 
   ensure that the agent sees the lime block regardless of any obstacles blocking
   the exit.
5. While the exit coordinate is being used as a means to terminate the algorithm 
   once the agent has reached outside the maze, it is not in any means accessible 
   by the agent as a heuristic while solving the maze.
6. The algorithm is designed such that is able to work with other team member's
   enhancements as well, as long as the agent is in the maze (any of the three
   vertical air blocks for the y-coordinate).

Enhancement (E2):
1. Enhancement accessed through choosing the numerical indicative options
   of "Solve Maze" followed by "Show Escape Route" followed by "Enhancement".
2. The enhancment function in Agent.cpp and Agent.h is called "Breadth First
   Search"
3. When defining the std::map, I encountered problems trying to define a map
   variable with mcpp::Coordinate. A conclusion that I deduced was that it was
   perhaps unable to compare the two coordinates by it's default comparative
   operator. Thus, I created a struct "CompareCoordinates" in Maze.h, which
   contains this overloaded operator() such that I can determine if a is smaller
   than the second coordinate b. I created a struct because the syntax was more
   convenient compared to if a similar function was to be included in class
   Agent. That was a design choice to improve readability.

Blackbox Testing:
1. Did not do blackbox testing for Enhancement as instructed in sepcification 
   and as told not to do so.
------------------------------------------------------------------------------
------------------------------------------------------------------------------
**Member 3: KEERTHI KUDIPUDI Notes/Assumptions:**
General Code:
1. I made the base menu in MazeRunner, Random maze menu and the Build menu
Improvements:
2. while building it may take same time to build as the building needs to be
   delayed by 50 ms as specified by the spec. However, to speed up the process, 
   I have optimized it by ensuring that existing air blocks are not replaced by 
   air blocks if they are already air. the same applies for Exit aswell. 
3. There are no memory leaks in Member 3: Keerthi Kudipudi (s4090873) 
   tasks (Refer to task allocation) above.
------------------------------------------------------------------------------

Enhancement (E1):
1. To access Enhancement 1, click on the enhancement option in the Random
   Maze menu. Fill in the necessary details, and during the building process, 
   the enhancement will be automatically applied based on your selection in 
   the Random Maze menu. If no enhancement is chosen, the maze will build 
   without it.
2. height of the maze is always levelled out no matter the slope for example 
   if there is a slope of one then the highest length of the wood blocks will be

Improvements 
3. Originally, I created separate menus for random maze generation and building 
   the maze, requiring the user to select whether they wanted enhancements 
   twice. However, after consulting with the tutors, I decided to simplify 
   the interface by removing the build maze menu. Now, the maze building process
   depends on the random maze generation choice: if the user selects no 
   enhancement during maze generation and then pressing 2 to build the maze in 
   Minecraft will build it without enhancements, and vice versa. This change 
   prevents the need for redundant selections and makes the user experience more
    intuitive. An alternative option presented by the turor was to keep the 
   build maze menu and simply warn users that their choice would affect the 
   enhancements, but I felt it was more user-friendly to streamline the 
   selection process.  
4. blocks to account for the slope and the and the lowest length of the wood 
   blocks will be 3 blocks heigh so the top of the structure will be levelled 
   out and look even.
------------------------------------------------------------------------------

Blackbox Testing:
1. Blackbox testing for Read From terminal, build maze and main menue. completed  
   over 36 test cases
2. To check for eof() errors in blackbox testing, the command that feeds input 
   and gets out put must be followed by 2>&1
3. Some of the black box test outputs exceed 80 characters, but we assumed 
   this would not be an issue since it pertains to the user's 
   received output rather than the code itself.
4. all tests are for edge cases unless specifically indicated as 
   valid.
5. Did not do blackbox testing for Enhancement as isntructed in sepcification 
   and as told not to do so.
6. Valid Cases have not been repeated in seperate files as they are already 
   under edge cases of other aspects, so repition is avoided but every 
   possibility is covered.
7. Covered testing for Normal mode and Test mode as instructed.
8. for the main menu's the program will take the first number that is inputted 
   for example if 1.2 is the input in the main menu then the program will 
   only consider the 1 and not the .2.
------------------------------------------------------------------------------

Video:
1. The video only covers significant ADTs, Encapsulation, Abstraction, 
   Modularization and Design choices due to time constraints.
3. The code and comments in the video (as seen in VS code) may not be the final 
   version available in the repository. The content that was shown was for 
   illustration purposes. The overall functionality remains the same.
------------------------------------------------------------------------------

1. Abstract Data Types (ADTs)
    Custom ADTs Used:
    Maze Class: Represents the maze, encapsulating dimensions, environment 
    elements, and operations.
    i have also created a BlockChange Linked List: A custom data structure 
    designed to store and manage block changes efficiently.
Purpose and Benefits:
    Maze Class: Simplifies complexity by abstracting maze details, 
    handling all maze-related data and operations.
    BlockChange Linked List: Logs, tracks, and restores block changes, 
    crucial for undoing modifications when exiting the maze-building mode.
 
2. Encapsulation
Encapsulation in BlockChange Linked List:
    Only specific methods, such as logBlockChange(), interact with this 
    structure, encapsulating details on how changes are recorded.
Safety and Control:
    Controlled Access: Methods like logBlockChange() and revertChanges() manage 
    block interactions in a controlled, safe manner.
    Error Prevention: Encapsulation prevents accidental corruption or misuse by
    limiting direct access to the linked list.
 
3. Abstraction
    Simplifying Complex Systems:
    Abstraction is used to expose only essential features while hiding 
    implementation details.
    Examples:
    logBlockChange(): Simplifies the process of recording changes without 
    exposing internal workings.
    findLowestNonAirBlock(), fillBeneathPattern(), buildStructure(): Abstract 
    the complex tasks of maze construction and block placement.
 
4. Modularization
Separation into Manageable Modules:
    I have Dividing code into distinct, independent modules enhances 
    readability, debugging, and allowes for  extensibility.
Key Modules and Methods:
    fillBeneathPattern(), buildStructure(), buildStructureExtension(): 
    Each method addresses a specific task.
    Maze Class as a Module: Centralizes maze-related operations, allowing 
    modifications without affecting other program parts.
Design Choices for BlockChange:
    Linked List Structure: Selected for its dynamic memory allocation, 
    suited for scenarios where the number of changes varies.
Node Structure:
    Each BlockChange node stores:
    Coordinates (x, y, z)
    Original Block Type
    New Block Type
    Next Pointer
    this Simplifies reversal of changes by enabling easy iteration of nodes.
 
Advantages of BlockChange Linked List
Efficiency:
    Allows rapid reversal of changes, especially when exiting 
    maze-building mode.
Scalability and Flexibility:
    Handles a large number of changes without performance issues, 
    adapting dynamically.
 
Dynamic Memory Management Allocation:
    The linked list structure enables handling arbitrary numbers of block 
    changes without memory waste.
Memory Management and Cleanup:
    Implemented a destructor for BlockChange, ensuring all nodes are deleted 
    upon program exit, preventing memory leaks.

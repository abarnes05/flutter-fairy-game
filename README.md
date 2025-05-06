# Final-Project-abarne10
## Alexia Barnes

## Project Summary
My program is a flappy bird type game. Every object in the game has pixel art textures made by me except for the buttons, the user input box, and the leaderboard. They aren't totally cohesive because I was rushing, so I will be changing the coloring and design in the future.
The player is displayed on the screen as a fairy sprite and the user must press space or click the mouse to start the game.
Once this happens the user enters the play screen where obstacles move onto the screen and the user will have to continue pressing space or clicking the mouse in order to "flutter" and avoid them.
After the user successfully passes an obstacle the score will increment.
If the user collides with one of the obstacles, the fairy will fall to the grass and the game will end. If the fairy hits one of the bottom obstacles, she'll bounce off of it before falling to the grass. 
Once the fairy has hit the grass, the end screen will then display a score box which has the user's score from the previous run and their best score. Below the score box is an "ADD TO LEADERBOARD" button and a "RESTART" button.
Clicking the "ADD TO LEADERBOARD" button will prompt a user input box popup to open, which lets the user enter their name (only 3 characters allowed) and have their score added to the leaderboard. A table within a MySQL database running on a remote server will receive the data when submit is pressed. 
The popup will then close and a window with a leaderboard table will show up, displaying the new entry, if it's within the top 10 highest scores held in the database, and any other entries. This window has a back button which takes you to the end screen. The user can now hit the restart button to play again and the player and obstacle positions will reset as well as the score count.
I made it so the user can't submit a score of 0 or the same score twice in a row. Your score must be higher than your previous submitted score, which, if it's your first time playing since running the program, will be 0. 

My game is made up of GameObjects (except for the Rect object buttons which I didn't have time to make textures for). I started organizing variables that are in Engine into my new classes and creating new functions to reduce repetitive code in Engine, but this is still a work in progress. 
* GameObject (only holds data and logic related to the game and it's components)
* Player is a GameObject
* Obstacle is a GameObject

* GUIManager (has the code for creating the ImGui popup and table as well as HTTP request functions)

* ResourceManager (has the code for getting and loading shaders and textures)
* SpriteRender (initializes one VAO, VBO, EBO that is shared between all GameObjects just with different textures bound to them)

## Added Installations
All added installations and libraries are included in my CMakeLists.txt file. They include:
* GLFW
* GLM
* GLAD
* Freetype
* CPR
* nlohmann JSON
* stb_image

## Citations
I used LearnOpenGL as a reference when implementing texture compatibility into my code. I got some of my code directly from their github repo where all the code from their tutorials can be found. 
I copied their Texture2D class directly and changed my ShaderManager class to ResourceManager, adding the functions for getting and loading textures from LearnOpenGL's tutorial code. Lastly, I based my SpriteRenderer class off of their code, but I added some aspects from my Shape class and had to adapt the code to work with my sprite shader which is a little different.

## Points I Think I Deserve
While I didn't get to do some of the things that were on my original proposal, I found that the things I did complete took much longer than I expected and should give more points.
I think I deserve 200 points because I worked on this project almost every day for a little over 2 weeks and I accomplished my two main goals: implementing a leaderboard and changing everything (except the buttons) to pixel art.
I adjusted the amount of points given for the things I did based on how much time or how hard doing them was in comparison to each other. Since I completely finished the leaderboard how I wanted and it was the most complex thing I'm giving it a lot more points than I was before. I'm giving myself less points than I originally was for the organization of code into classes + functions and the pixel art.
* Originally, I was going to give myself 45 points for the leaderboard, but, due to the complexity, time it took, and troubleshooting process, I want to change that to 145 points.
  * Before I started anything, but also throughout the process, I did a lot of research regarding navigating a database, creating a table, what an API is and how it works, what HTTP requests and responses are, how to test that my API works before changing my C++ program to work with it, how to get my program to be able to send and receive information to and from a database using an API, etc.
  * First, my friend let me use their remote server to create and run a MySQL database on. I set up the database and created the Leaderboard table which holds submitted player names and their score.
  * Then, I wrote my API (an app.py to use with Flask) which has a GET method, POST method, and DELETE method. This allows me to get 10 entries from the leaderboard with the highest scores, add new leaderboard entries with player name and score data collected from my game, and delete all the entries from the leaderboard while testing.
  * I downloaded and learned how to use Postman to test my API.
  * I then added an "ADD TO LEADERBOARD" button, which, when clicked, would let the user enter their name and send their score to the leaderboard table.
  * This was where things got difficult. I did research and came to the conclusion I would need some additional GUI library if I want to have a user input box and not have to format and draw a leaderboard table display all myself. I installed the Dear ImGui library and which took a while to get working with my CMakeLists.txt and I figured out how to create a user input box and format it the way I wanted.
  * Then I installed CPR, so I could add the HTTP post and get requests into my C++ program. I got the post request working, so when you hit the submit button it would send the name you entered along with the score you got to the leaderboard table in the database. I temporarily made pressing the cancel button send a get request that would print the data from the leaderboard table to the console to make sure that it was working.
  * Next I created the leaderboard display window/table using Dear ImGui and made it so it would pop up after clicking the submit button on the user input box.
  * Then I made it so the user can't enter nothing, spaces, or more than 3 characters. I also made it so if the user submits a score and then restarts the game, they can't submit a score lower than the previous submitted one. This also makes the user unable to submit a score of 0.
  * In any of those cases, clicking the submit button won't bring up the leaderboard window, but will activate a small popup by the button that tells the user why they can't submit.
* I changed organizing my code into classes and functions 20 points instead of the original 30 points.
  * I created new classes using the code from Shape and Rect, but changed a lot of things and added texture compatibility to them.
  * I rewrote the code for generating the obstacles to work better with textures. So instead of randomly generating the heights of the obstacles and positioning them at the edge of the screen, I made them all the same size and randomly generate their y position within a certain range.
  * It took me a while to do because at first I wasn't sure how to go about it, but once I started working on it I understood what to do better.
  * However, I didn't get to finish organizing the code as well as I wanted to and I want to do more work on it. I only created one function in Player called reactToCollision() to reduce the clutter of the code in Engine, but I didn't get the chance to test it out. 
  * Overall, though my final product for this assignment has new classes that work correctly.
* I changed overlaying everything with pixel art from 65 points to 35 points.
  * I spent a lot of time researching what a lot of the code was doing to try and write my own SpriteRenderer class, but in the end I used parts or all of the LearnOpenGL code for my SpriteRenderer, Texture2D, and ResourceManager class. There may be different ways of organizing it, but in the end you need the same code to render the textures.
  * My sprite shader was a bit different, so I did have to know what the code meant and change what was needed.
  * I created a fairy, grass, obstacle, and background texture. I want to redo most of them in the future though because I didn't have enough time to focus too much on the design or cohesiveness of the whole thing.
* Overall I'm happy with what I accomplished, but there's still a lot of things I want to change and add to it in the future.
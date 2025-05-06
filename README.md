# Final-Project-abarne10
## Alexia Barnes

## Project Summary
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
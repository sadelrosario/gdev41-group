To run the game, put the following commands in the console

g++ Main.cpp BaseClasses/Bumper/* BaseClasses/Scene/* -o main -I Header/ -I raylib/ -L raylib/ -lraylib -lopengl32 -lgdi32 -lwinmm

ABOUT THE GAME
This is a game inspired by World Flipper, an RPG where a party of heroes
defeat different enemies in a pinball style gameplay. Enemies are like bumpers
who can be defeated after multiple collisions with any of the party members.
Each hero has a skill that can be activated after reaching a certain amount of 
hits on the enemy. Heroes are propelled by flippers and take damage if they 
fall beyong the flippers and also if they don't hit the bumpers from the bottom.

The story of the game is inspired by The Prisoner's Dilemma where Alice and Bob
have to choose if they should betray each other to serve less time in jail or to 
serve equal time together. In Jailbreak, Alice and Bob unite to break out of jail 
together, carrying their chains together and defeating the police that comes in their way.
As criminal gamblers, Alice and Bob's strategy is remniscent of their gambling days
on the pinball machine.

Alice: ATK = 4  | HP = 80
Bob:   ATK = 7  | HP = 70
Chain: ATK = 10 | HP = 120

CONTROLS
A or LEFT_ARROW : left flipper
D or RIGHT_ARROW : right flipper
1 : Pinball's Skill (Invincibility)
2 : Bob's Skill (Blast Damage)
3 : Alice's Skill (Heal)
LEFT_MOUSE_CLICK : button LEFT_MOUSE_CLICK
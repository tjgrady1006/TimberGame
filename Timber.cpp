// Include important libraries here
#include <sstream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

// Make code easier to type with "using namespace"
using namespace sf;

// Function Declaration
void updateBranches(int seed);

const int NUM_BRANCHES = 6;
Sprite branches[NUM_BRANCHES];

// Where is the player/branch? 
// Left or Right
enum class side {LEFT, RIGHT, NONE};
side branchPositions[NUM_BRANCHES];

// This is where my game starts from
int main()
{
	// Create a video mode object
	VideoMode vm(1920, 1080);

	// create and open a window for the game
	RenderWindow window(vm, "Timber !!!", Style::Fullscreen);

	// Create a texture to hold a graphic on the GPU
	Texture textureBackground;

	// Load a graphic into the texture
	textureBackground.loadFromFile("graphics/background.png");

	// Create a sprite
	Sprite spriteBackground;

	// Attach the texture to the sprite
	spriteBackground.setTexture(textureBackground);

	// Set the spriteBackground to cover the screen
	spriteBackground.setPosition(0, 0);

	// Make background trees
	Texture textureBackgroundTree1;
	Texture textureBackgroundTree2;
	textureBackgroundTree1.loadFromFile("graphics/tree.png");
	textureBackgroundTree2.loadFromFile("graphics/tree.png");
	Sprite spriteBackgroundTree1;
	Sprite spriteBackgroundTree2;
	spriteBackgroundTree1.setTexture(textureBackgroundTree1);
	spriteBackgroundTree2.setTexture(textureBackgroundTree2);
	spriteBackgroundTree1.setPosition(1600, -120);
	spriteBackgroundTree2.setPosition(50, -50);

	// Make the tree sprite
	Texture textureTree;
	textureTree.loadFromFile("graphics/tree.png");
	Sprite spriteTree;
	spriteTree.setTexture(textureTree);
	spriteTree.setPosition(810, 0);


	// Prepare the bee
	Texture textureBee;
	textureBee.loadFromFile("graphics/bee.png");
	Sprite spriteBee;
	spriteBee.setTexture(textureBee);
	spriteBee.setPosition(0, 800);

	// is the bee currently moving
	bool beeActive = false;

	// How fast can the bee fly
	float beeSpeed = 0.0f;

	// Make 3 cloud sprites from 1 texture
	Texture textureCloud;

	// Load the cloud texture
	textureCloud.loadFromFile("graphics/cloud.png");

	// Create 3 cloud instances
	Sprite spriteCloud1;
	Sprite spriteCloud2;
	Sprite spriteCloud3;

	// Apply Textures to the clouds
	spriteCloud1.setTexture(textureCloud);
	spriteCloud2.setTexture(textureCloud);
	spriteCloud3.setTexture(textureCloud);

	// Set the clouds positions
	spriteCloud1.setPosition(0, 0);
	spriteCloud2.setPosition(0, 250);
	spriteCloud3.setPosition(0, 500);

	// Are the clouds currently on the screen
	bool cloud1Active = false;
	bool cloud2Active = false;
	bool cloud3Active = false;

	// How fast is each cloud moving
	float cloud1Speed = 0.0f;
	float cloud2Speed = 0.0f;
	float cloud3Speed = 0.0f;

	// Variable to control time itself
	Clock clock;

	//************************************		 Time Bar		***************
	RectangleShape timeBar;
	float timeBarStartWidth = 400;
	float timeBarHeight = 80;
	timeBar.setSize(Vector2f(timeBarStartWidth, timeBarHeight));
	timeBar.setFillColor(Color::Red);
	timeBar.setPosition((1920 / 2) - timeBarStartWidth / 2, 980);

	Time gameTimeTotal;
	float timeRemaining = 6.0f;
	float timeBarWidthPerSecond = timeBarStartWidth / timeRemaining;


	// Track whether the game is running or not
	bool paused = true;

	// Draw some text
	int score = 0;

	Text messageText;
	Text scoreText;

	// We need to choose the font
	Font font;
	font.loadFromFile("fonts/KOMIKAP_.ttf");

	// Set the font to the messages
	messageText.setFont(font);
	scoreText.setFont(font);

	// Assign the actual message
	messageText.setString("Press Enter to Start !");
	scoreText.setString("Score = 0");

	// Increase font size
	messageText.setCharacterSize(125);
	scoreText.setCharacterSize(80);

	// Font colour
	messageText.setFillColor(Color::White);
	scoreText.setFillColor(Color::Blue);

	// Position the Text
	FloatRect textRect = messageText.getLocalBounds();

	messageText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);

	messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);

	scoreText.setPosition(20, 20);

	// Prepare the 6 branches
	Texture textureBranch;
	textureBranch.loadFromFile("graphics/branch.png");

	// Set the texture for each branch sprite
	for (int i = 0; i < NUM_BRANCHES; i++) 
	{
		branches[i].setTexture(textureBranch);
		branches[i].setPosition(-2000, -2000);

		// Set the sprites origin to dead centre
		// It can then be spun round without changing its position
		branches[i].setOrigin(200, 20);
	}

	// Prepare the player
	Texture texturePlayer;
	texturePlayer.loadFromFile("graphics/player.png");
	Sprite spritePlayer;
	spritePlayer.setTexture(texturePlayer);
	spritePlayer.setPosition(580, 720);

	// The player starts on the left
	side playerSide = side::LEFT;

	// Prepare the gravestone
	Texture textureRIP;
	textureRIP.loadFromFile("graphics/rip.png");
	Sprite spriteRIP;
	spriteRIP.setTexture(textureRIP);
	spriteRIP.setPosition(600, 860);

	// Prepare the Axe
	Texture textureAxe;
	textureAxe.loadFromFile("graphics/axe.png");
	Sprite spriteAxe;
	spriteAxe.setTexture(textureAxe);
	spriteAxe.setPosition(700, 830);

	// Line the axe up with the tree
	const float AXE_POSITION_LEFT = 700;
	const float AXE_POSITION_RIGHT = 1075;

	// Prepare the flying log
	Texture textureLog;
	textureLog.loadFromFile("graphics/log.png");
	Sprite spriteLog;
	spriteLog.setTexture(textureLog);
	spriteLog.setPosition(810, 720);

	// Other Log Variables
	bool logActive = false;
	float logSpeedX = 1000;
	float logSpeedY = -1500;

	// Accept player input
	bool acceptInput = false;

	// *********************    Prepare the sounds    **************************
	// Player chopping sound
	SoundBuffer chopBuffer;
	chopBuffer.loadFromFile("sound/chop.wav");
	Sound chop;
	chop.setBuffer(chopBuffer);

	// Death Sound
	SoundBuffer deathBuffer;
	deathBuffer.loadFromFile("sound/death.wav");
	Sound death;
	death.setBuffer(deathBuffer);

	// Out of time 
	SoundBuffer ootBuffer; // oot = out of time
	ootBuffer.loadFromFile("sound/out_of_time.wav");
	Sound outOfTime;
	outOfTime.setBuffer(ootBuffer);


	// ***********************      GAME LOOP      ****************************
	while (window.isOpen()) 
	{

		/*
				****************		handle the players input		*********************
		*/

		Event event;
		while (window.pollEvent(event)) 
		{

			if (event.type == Event::KeyReleased && !paused) 
			{
				// Listen for a key pressed again
				acceptInput = true;

				//hide the axe
				spriteAxe.setPosition(2000, spriteAxe.getPosition().y);
			}
		}

		if (Keyboard::isKeyPressed(Keyboard::Escape)) 
		{
			window.close();
		}

		//********************************			 Start the Game			******************************
		if (Keyboard::isKeyPressed(Keyboard::Return)) 
		{
			paused = false;

			// Reset the time and the score
			score = 0;
			timeRemaining = 6;

			// Make all branches disappear
			// Starting in the second position
			for (int i = 1; i < NUM_BRANCHES; i++) 
			{
				branchPositions[i] = side::NONE;
			}

			// Make sure the gravestone is hidden
			spriteRIP.setPosition(675, 2000);

			//move the player into position
			spritePlayer.setPosition(580, 720);

			acceptInput = true;
		}

		// Wrap the player controls to
		// make sure we are accepting input
		if (acceptInput) 
		{

			// First handle pressing the right cursor key

			if (Keyboard::isKeyPressed(Keyboard::Right)) 
			{
				// Make sure the player is on the right side
				playerSide = side::RIGHT;
				score++;
				// Add to the amount of time remaining
				timeRemaining += (2 / score) + 0.10;

				spriteAxe.setPosition(AXE_POSITION_RIGHT, spriteAxe.getPosition().y);

				spritePlayer.setPosition(1200, 720);

				// Update the branches
				updateBranches(score);

				// Set the log flying to the left
				spriteLog.setPosition(810, 720);
				logSpeedX = -5000;
				logActive = true;

				acceptInput = false;

				// play a chop sound
				chop.play();
			}

			// Left Cursor 
			if (Keyboard::isKeyPressed(Keyboard::Left)) 
			{
				// Make sure the player is on the right side
				playerSide = side::LEFT;
				score++;
				// Add to the amount of time remaining
				timeRemaining += (2 / score) + 0.10;

				spriteAxe.setPosition(AXE_POSITION_LEFT, spriteAxe.getPosition().y);

				spritePlayer.setPosition(580, 720);

				// Update the branches
				updateBranches(score);

				// Set the log flying to the left
				spriteLog.setPosition(810, 720);
				logSpeedX = 5000;
				logActive = true;

				acceptInput = false;

				// play a chop sound
				chop.play();
			}
		}

			if (!paused) 
			{

				/*
					Update the scene
				*/

				// Measure the time
				Time dt = clock.restart();

				// Subtract from the amount of time remaining 
				timeRemaining -= dt.asSeconds();
				// Size up the time bar
				timeBar.setSize(Vector2f(timeBarWidthPerSecond * timeRemaining, timeBarHeight));

				if (timeRemaining <= 0.0f) 
				{
					// Pause the game
					paused = true;

					// Change the message shown
					messageText.setString("Out of time!!");

					// Reposition the text based on its new size
					FloatRect textRect = messageText.getLocalBounds();
					messageText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);

					messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);

					// Play the Out of time sound
					outOfTime.play();
				}

				// ****************************************    BEE MOVEMENT  ********************
				// set up the bee
				if (!beeActive) 
				{
					// How fast is the bee
					srand((int)time(0));
					beeSpeed = (rand() % 200) + 200;

					// how high is the bee
					srand((int)time(0) * 10);
					float height = (rand() % 500) + 500;
					spriteBee.setPosition(2000, height);
					beeActive = true;
				}
				else 
				{
					// Move the bee
					spriteBee.setPosition(spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()), spriteBee.getPosition().y);

					// Has the bee reached the left edge of the screen?
					if (spriteBee.getPosition().x < -100) 
					{
						// set it up ready to be a whole new bee next frame
						beeActive = false;
					}
				}

				// *************************************************** Cloud Movement **********************
				// Cloud 1
				if (!cloud1Active) 
				{
					// how fast is the cloud
					srand((int)time(0) * 10);
					cloud1Speed = (rand() % 200);

					// how high is the cloud
					srand((int)time(0) * 10);
					float height = (rand() % 150);
					spriteCloud1.setPosition(-250, height);
					cloud1Active = true;
				}
				else 
				{
					spriteCloud1.setPosition(spriteCloud1.getPosition().x + (cloud1Speed * dt.asSeconds()), spriteCloud1.getPosition().y);

					// Has the cloud reached the right hand side of the screen ?
					if (spriteCloud1.getPosition().x > 1950) 
					{
						// Create a new cloud
						cloud1Active = false;
					}
				}

				// Cloud 2  *** This cloud is moving right -> left. (Change set position, - to a +, and the <-500 value)
				if (!cloud2Active) 
				{
					// how fast is the cloud
					srand((int)time(0) * 20);
					cloud2Speed = (rand() % 200);

					// how high is the cloud
					srand((int)time(0) * 20);
					float height = (rand() % 300);
					spriteCloud2.setPosition(1950, height);
					cloud2Active = true;
				}
				else 
				{
					spriteCloud2.setPosition(spriteCloud2.getPosition().x - (cloud2Speed * dt.asSeconds()), spriteCloud2.getPosition().y);

					// Has the cloud reached the right hand side of the screen ?
					if (spriteCloud2.getPosition().x < -500) 
					{
						// Create a new cloud
						cloud2Active = false;
					}
				}

				// Cloud 3
				if (!cloud3Active) 
				{
					// how fast is the cloud
					srand((int)time(0) * 30);
					cloud3Speed = (rand() % 200);

					// how high is the cloud
					srand((int)time(0) * 30);
					float height = (rand() % 450) - 150;
					spriteCloud3.setPosition(-250, height);
					cloud3Active = true;
				}
				else 
				{
					spriteCloud3.setPosition(spriteCloud3.getPosition().x + (cloud3Speed * dt.asSeconds()), spriteCloud3.getPosition().y);

					// Has the cloud reached the right hand side of the screen ?
					if (spriteCloud3.getPosition().x > 1950) 
					{
						// Create a new cloud
						cloud3Active = false;
					}
				}

				// update the score text
				std::stringstream ss;
				ss << "Score = " << score;
				scoreText.setString(ss.str());

				// Update the branch sprites
				for (int i = 0; i < NUM_BRANCHES; i++) 
				{

					float height = i * 150;

					if (branchPositions[i] == side::LEFT) 
					{
						// Move the sprite to the left side 
						branches[i].setPosition(610, height);
						// Flip the sprite round 
						branches[i].setRotation(180);
					}
					else if (branchPositions[i] == side::RIGHT) 
					{
						// Move the sprite to the right side
						branches[i].setPosition(1330, height);
						// Set the sprite rotation to normal
						branches[i].setRotation(0);
					}
					else 
					{
						// Hide the branches
						branches[i].setPosition(3000, height);
					}
				}

				// Handle a flying log
				if (logActive) 
				{

					spriteLog.setPosition(spriteLog.getPosition().x + (logSpeedX * dt.asSeconds()),
						spriteLog.getPosition().y + (logSpeedY * dt.asSeconds()));

					// Has the log reached the right edge of the screen
					if (spriteLog.getPosition().x < -100 || spriteLog.getPosition().x > 2000) 
					{
						// Set it up ready to be a whole new log next frame
						logActive = false;
						spriteLog.setPosition(810, 720);
					}
				}

				// Has the player been squished by a branch
				if (branchPositions[5] == playerSide) 
				{
					// Death
					paused = true;
					acceptInput = false;

					// Draw gravestone
					spriteRIP.setPosition(525, 760);

					// Hide the player
					spritePlayer.setPosition(2000, 660);

					// Change the text of the message
					messageText.setString("SQUISHED ! ! !");

					// Center it on the screen
					FloatRect textRect = messageText.getLocalBounds();

					messageText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);

					messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);

					// Play the death sound
					death.play();
				}

			}//End of the if(!paused)

			/*
				Draw the scene
			*/

			// Clear Everything From The Last Frame
			window.clear();

			// Draw the game scene here
			window.draw(spriteBackground);

			// Draw the clouds
			window.draw(spriteCloud1);
			window.draw(spriteCloud2);
			window.draw(spriteCloud3);

			// Draw the branches
			for (int i = 0; i < NUM_BRANCHES; i++) 
			{
				window.draw(branches[i]);
			}

			// Draw the trees 
			window.draw(spriteBackgroundTree1);
			window.draw(spriteBackgroundTree2);

			window.draw(spriteTree);		

			// Draw the Player
			window.draw(spritePlayer);

			// Draw the Axe
			window.draw(spriteAxe);

			// Draw the flying log
			window.draw(spriteLog);

			// Draw the gravestone
			window.draw(spriteRIP);

			// Draw the bee
			window.draw(spriteBee);

			// Draw the Score
			window.draw(scoreText);

			// Draw the Timebar
			window.draw(timeBar);

			if (paused) 
			{
				// Draw the message
				window.draw(messageText);
			}

			// Show everything we just drew
			window.display();

		}

		return 0;
	}

// Function Definition 
void updateBranches(int seed)
{
	// Move all the branches down one place
	for (int j = NUM_BRANCHES - 1; j > 0; j--)
	{
		branchPositions[j] = branchPositions[j - 1];
	}

	// Spawn a new branch at position 0
	// LEFT, RIGHT, NONE
	srand((int)time(0) + seed);
	int r = (rand() % 5);

	switch (r) 
	{
	case 0:
		branchPositions[0] = side::LEFT;
		break;
	case 1:
		branchPositions[0] = side::RIGHT;
		break;
	default:
		branchPositions[0] = side::NONE;
		break;
	}
}
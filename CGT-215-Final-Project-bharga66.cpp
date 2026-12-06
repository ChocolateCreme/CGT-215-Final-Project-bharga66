#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFPhysics.h>
#include <iostream>

using namespace sf;
using namespace std;
using namespace sfp;

int main()
{
    // Create the window
    RenderWindow window(VideoMode(965, 620), "Angry Birds");

    // Create the physics world
    World world(Vector2f(0, 0.5));
	int birdCount = 5;
    int pigsRemaining = 5;

    // Load background image
    Texture backgroundTexture;

    if (!backgroundTexture.loadFromFile("AngryBirds.png"))
    {
        cout << "Failed to load background image!" << endl;
        return -1;
    }

    Sprite backgroundSprite(backgroundTexture);

    //Load the background music
    Music angrybirdsmusic;
    if (!angrybirdsmusic.openFromFile("AngryBirds.ogg")) {
        cout << "Failed to load background music! ";
        exit(6);
    }
    angrybirdsmusic.play();

    // Create ceiling
    PhysicsRectangle ceiling;
    ceiling.setSize(Vector2f(965, 10));
    ceiling.setCenter(Vector2f(482.5, 0));
    ceiling.setStatic(true);
    world.AddPhysicsBody(ceiling);

    // Create floor
    PhysicsRectangle floor;
    floor.setSize(Vector2f(965, 10));
    floor.setCenter(Vector2f(482.5, 615));
    floor.setStatic(true);
    world.AddPhysicsBody(floor);

    // Make the cannon
    Texture cannonTexture;

    if (!cannonTexture.loadFromFile("Cannon.png"))
    {
        cout << "Failed to load cannon image!" << endl;
        return -1;
    }


    PhysicsSprite cannon;
    cannon.setTexture(cannonTexture);
    cannon.setCenter(Vector2f(60, 275));
    world.AddPhysicsBody(cannon);
    cannon.setStatic(true);

    //Make the bird
    Texture birdTexture;

    if (!birdTexture.loadFromFile("Red.png"))
    {
        cout << "Failed to load bird image!" << endl;
        return -1;
    }

    // Create 5 birds
    vector<PhysicsSprite> birds(5);
    int currentBird = 0;
    bool birdLaunched = false;

    // Load pig texture
    Texture pigTexture;

    if (!pigTexture.loadFromFile("Pig.png"))
    {
        cout << "Failed to load pig image!" << endl;
        return -1;
    }


    // Create pigs
    PhysicsSprite pig1;
    pig1.setTexture(pigTexture);
    pig1.setCenter(Vector2f(900, 20));
    world.AddPhysicsBody(pig1);

    PhysicsSprite pig2;
    pig2.setTexture(pigTexture);
    pig2.setCenter(Vector2f(825, 30));
    world.AddPhysicsBody(pig2);

    PhysicsSprite pig3;
    pig3.setTexture(pigTexture);
    pig3.setCenter(Vector2f(750, 40));
    world.AddPhysicsBody(pig3);

    PhysicsSprite pig4;
    pig4.setTexture(pigTexture);
    pig4.setCenter(Vector2f(675, 50));
    world.AddPhysicsBody(pig4);

    PhysicsSprite pig5;
    pig5.setTexture(pigTexture);
    pig5.setCenter(Vector2f(600, 60));
    world.AddPhysicsBody(pig5);

    bool pig1Counted = false;
    bool pig2Counted = false;
    bool pig3Counted = false;
    bool pig4Counted = false;
    bool pig5Counted = false;

    // Create a font
    Font arialfont;
    if (!arialfont.loadFromFile("arial.ttf")) {
        cout << "Could not load font." << endl;
        exit(3);
    }

    // Game loop
    Clock clock;
    Time lastTime(clock.getElapsedTime());

    while (window.isOpen())
    {
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }
        }

        // Update the physics world
        Time currentTime(clock.getElapsedTime());
        Time deltaTime(currentTime - lastTime);
        int deltaTimeMS(deltaTime.asMilliseconds());
        if (deltaTimeMS > 0) {
            world.UpdatePhysics(deltaTimeMS);
            lastTime = currentTime;
        }

        if (Keyboard::isKeyPressed(Keyboard::Up)) {
            Vector2f newPos(cannon.getCenter().x, cannon.getCenter().y - 0.25);
            cannon.setCenter(newPos);
        }

        if (Keyboard::isKeyPressed(Keyboard::Down)) {
            Vector2f newPos(cannon.getCenter().x, cannon.getCenter().y + 0.25);
            cannon.setCenter(newPos);
        }

        if (Keyboard::isKeyPressed(Keyboard::Space)) {

            if (!birdLaunched && currentBird < 5) {

                birds[currentBird].setTexture(birdTexture);
                birds[currentBird].setCenter(cannon.getCenter());
                birds[currentBird].setVelocity(Vector2f(0.5, 0));

                world.AddPhysicsBody(birds[currentBird]);

                currentBird++;
				birdCount = 5 - currentBird;
            }

            birdLaunched = true;
        }
        else {
            birdLaunched = false;
        }

        if (!pig1Counted &&
            (pig1.getCenter().x > 965 || pig1.getCenter().x < 0 ||
                pig1.getCenter().y > 620 || pig1.getCenter().y < 0)) {
            pigsRemaining--;
            pig1Counted = true;
        }

        if (!pig2Counted &&
            (pig2.getCenter().x > 965 || pig2.getCenter().x < 0 ||
                pig2.getCenter().y > 620 || pig2.getCenter().y < 0)) {
            pigsRemaining--;
            pig2Counted = true;
        }

        if (!pig3Counted &&
            (pig3.getCenter().x > 965 || pig3.getCenter().x < 0 ||
                pig3.getCenter().y > 620 || pig3.getCenter().y < 0)) {
            pigsRemaining--;
            pig3Counted = true;
        }

        if (!pig4Counted &&
            (pig4.getCenter().x > 965 || pig4.getCenter().x < 0 ||
                pig4.getCenter().y > 620 || pig4.getCenter().y < 0)) {
            pigsRemaining--;
            pig4Counted = true;
        }

        if (!pig5Counted &&
            (pig5.getCenter().x > 965 || pig5.getCenter().x < 0 ||
                pig5.getCenter().y > 620 || pig5.getCenter().y < 0)) {
            pigsRemaining--;
            pig5Counted = true;
        }

        // Draw everything
        window.clear();

        window.draw(backgroundSprite);
        window.draw(floor);
        window.draw(ceiling);

        window.draw(pig1);
        window.draw(pig2);
        window.draw(pig3);
        window.draw(pig4);
        window.draw(pig5);
        window.draw(cannon);
        for (int i = 0; i < 5; i++) {
            window.draw(birds[i]);
        }

        Text InfoText;
        InfoText.setString("Push all the pigs using the birds off the screen to win!");
        InfoText.setFont(arialfont);
        InfoText.setPosition(175, 480);
        InfoText.setFillColor(Color::White);
		InfoText.setCharacterSize(25);
        window.draw(InfoText);

        Text ArrowText;
        ArrowText.setString("Use the up & down arrow keys to move the cannon up or down.");
        ArrowText.setFont(arialfont);
        ArrowText.setPosition(120, 520);
        ArrowText.setFillColor(Color::White);
        ArrowText.setCharacterSize(25);
        window.draw(ArrowText);

        Text SpaceText;
        SpaceText.setString("Press SPACE to launch a bird.");
        SpaceText.setFont(arialfont);
        SpaceText.setPosition(300, 560);
        SpaceText.setFillColor(Color::White);
        SpaceText.setCharacterSize(25);
        window.draw(SpaceText);

        Text birdCountText1;
        birdCountText1.setString("Birds Left: ");
        birdCountText1.setFont(arialfont);
        birdCountText1.setPosition(20, 20);
        birdCountText1.setFillColor(Color::Black);
        window.draw(birdCountText1);

        Text birdCountText2;
        birdCountText2.setString(to_string(birdCount));
        birdCountText2.setFont(arialfont);
		birdCountText2.setPosition(20, 60);
		birdCountText2.setFillColor(Color::Black);
        window.draw(birdCountText2);

        Text pigCountText1;
        pigCountText1.setFont(arialfont);
        pigCountText1.setString("Pigs Remaining: ");
        pigCountText1.setPosition(700, 20);
        pigCountText1.setFillColor(Color::Black);

        Text pigCountText2;
        pigCountText2.setFont(arialfont);
        pigCountText2.setString(to_string(pigsRemaining));
        pigCountText2.setPosition(700, 60);
        pigCountText2.setFillColor(Color::Black);

        window.draw(pigCountText1);
        window.draw(pigCountText2);

		if (birdCount == 0 && currentBird == 5) {
			Text gameOverText;
			gameOverText.setFont(arialfont);
			gameOverText.setString("GAME OVER!");
			gameOverText.setPosition(400, 300);
			gameOverText.setFillColor(Color::Red);
			window.draw(gameOverText);
			angrybirdsmusic.stop();
		}

        if (pigsRemaining == 0) {
            Text winText;
            winText.setFont(arialfont);
            winText.setString("YOU WIN!");
            winText.setPosition(400, 300);
            winText.setFillColor(Color::Green);
            window.draw(winText);
			angrybirdsmusic.stop();
		}

        window.display();
    }

    return 0;
}
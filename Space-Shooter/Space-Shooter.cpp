#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>

using namespace std;
using namespace sf;

bool showcontrols = true;
bool showcontrolss = false;
float Sspeed = 500.0f;
const float Bspeed = 500.0f;
const int maxB = 10; 
const int maxE = 10; 
bool levelupshow = false;
const int levelupT = 2;






struct Ship
{
    RectangleShape shape;
    float speed;
};

struct Bullet
{
    CircleShape shape; 
    float speed;
    bool active; 
};

struct Enemy
{
    RectangleShape shape;
    char color;
    int health;
    int points;
    float speed;
    bool active;
};

RenderWindow window(VideoMode(1280, 720), "Sasty Space Shooter ");
Ship ship;

Bullet bullets[maxB];
Enemy enemies[maxE];

Clock Gclock;
Clock Eclock;
Clock Sclock;
Clock Lclock;

const float shootT = 0.15f;

int Tscore = 0;
int Levelscore = 0;
int lives = 3;
int level = 1;

float Espeed = 100.0f;
float enemyRT = 2;


void initGame() 
{
    ship.shape.setSize(Vector2f(10, 30));
    ship.shape.setFillColor(Color::Green);
    ship.shape.setPosition(1280 / 2.0f - 25, 720 - 50);
    ship.speed = Sspeed;
    
    // bullets inactive
    for (int i = 0; i < maxB; i++) 
    {
        bullets[i].active = false;
    }

    // enemy inactive
    for (int i = 0; i < maxE; i++)
    {
        enemies[i].active = false;
    }

    srand(time(0));
}




void Input(float deltaTime)
{ 
    if (Keyboard::isKeyPressed(Keyboard::A) && ship.shape.getPosition().x > 50 + 5)
    {
        ship.shape.move(-ship.speed * deltaTime, 0);
    }
    if (Keyboard::isKeyPressed(Keyboard::D) && ship.shape.getPosition().x + ship.shape.getSize().x < 900 - 5)
    {
        ship.shape.move(ship.speed * deltaTime, 0);
    }

    if (Keyboard::isKeyPressed(Keyboard::Space)) 
    {
        if (Sclock.getElapsedTime().asSeconds() > shootT) 
        {
            for (int i = 0; i < maxB; i++) 
            {
                if (!bullets[i].active) 
                {
                    bullets[i].shape.setRadius(5.0f);  
                    bullets[i].shape.setFillColor(Color::White);
                    bullets[i].shape.setPosition(ship.shape.getPosition().x + ship.shape.getSize().x / 2 - 2.5f,
                        ship.shape.getPosition().y);
                    bullets[i].speed = Bspeed;
                    bullets[i].active = true;
                    Sclock.restart();
                    break;
                }
            }
        }
    }
}

void spawnEnemy()
{
    
    for (int i = 0; i < maxE; i++) 
    {
        if (!enemies[i].active) 
        {
            int enemytype = rand() % 3;

            switch (enemytype)
            {
            case 0:
                enemies[i].shape.setSize(Vector2f(30, 30));
                enemies[i].shape.setFillColor(Color::Yellow);
                enemies[i].health = 1;
                enemies[i].points = 1;
                enemies[i].speed = Espeed;
                break;
            case 1:
                enemies[i].shape.setSize(Vector2f(40, 40));
                enemies[i].shape.setFillColor(Color::Magenta);
                enemies[i].health = 2;
                enemies[i].points = 2;
                enemies[i].speed = Espeed;
                break;
            case 2:
                enemies[i].shape.setSize(Vector2f(50, 50));
                enemies[i].shape.setFillColor(Color::Red);
                enemies[i].health = 3;
                enemies[i].points = 3;
                enemies[i].speed = Espeed;
                break;
            }

            if(enemies[i].health == 1)
            {
                enemies[i].shape.setPosition(50 + rand() % (900 - 50 - 30), -30);
            }
            else if (enemies[i].health == 2)
            {
                enemies[i].shape.setPosition(50 + rand() % (900 - 50 - 40), -40);
            }
            else if (enemies[i].health == 3)
            {
                enemies[i].shape.setPosition(50 + rand() % (900 - 50 - 50), -50);
            }

            
            enemies[i].active = true;
            break;
        }
    }
}

void resetGame()
{
    
    Levelscore = 0;
    lives = 3;
    level = 1;
    Espeed = 100.0f;
    enemyRT = 2;
    Tscore = 0;
    for (int i = 0; i < maxB; i++)
    {
        bullets[i].active = false;
    }
    for (int i = 0; i < maxE; i++)
    {
        enemies[i].active = false;
    }
    ship.shape.setPosition(970 / 2.0f - 25, 720 - 100);
}

void updateGame(float deltaTime) 
{
    if (showcontrols == true)
    {
        return;
    }
    
    // gooliyon bejhnay ka system
    for (int i = 0; i < maxB; i++)
    {
        if (bullets[i].active) 
        {
            bullets[i].shape.move(0, -bullets[i].speed * deltaTime);

            if (bullets[i].shape.getPosition().y < 0)
            {
                bullets[i].active = false;
            }
        }
    }



    // enemy time
    if (Eclock.getElapsedTime().asSeconds() > enemyRT)
    {
        spawnEnemy();
        Eclock.restart();
    }

    // enemy bejhna ka system
    for (int i = 0; i < maxE; i++)
    {
        if (enemies[i].active)
        {
            enemies[i].shape.move(0, Espeed * deltaTime);


            if(enemies[i].health == 1)
            {
                if (enemies[i].shape.getPosition().y > 585 - 30)
                {
                    enemies[i].active = false;
                    lives--;
                    if (lives == 0)
                    {
                        showcontrols = true;

                    }
                }
            }


            if (enemies[i].health == 2)
            {
                if (enemies[i].shape.getPosition().y > 585 - 40)
                {
                    enemies[i].active = false;
                    lives--;
                    if (lives == 0)
                    {
                        showcontrols = true;

                    }
                }
            }

            if (enemies[i].health == 3)
            {
                if (enemies[i].shape.getPosition().y > 585 - 50)
                {
                    enemies[i].active = false;
                    lives--;
                    if (lives == 0)
                    {
                        showcontrols = true;

                    }
                }
            }
        }
    }

    // gooli laggi ya nhai
    for (int i = 0; i < maxB; i++) 
    {
        if (bullets[i].active)
        {
            for (int j = 0; j < maxE; j++) 
            {
                if (enemies[j].active && bullets[i].shape.getGlobalBounds().intersects(enemies[j].shape.getGlobalBounds())) 
                {
                    bullets[i].active = false;
                    enemies[j].health--;



                    if (enemies[j].health <= 0) 
                    {
                        enemies[j].active = false; 
                        Levelscore += enemies[j].points; 
                        Tscore = Tscore + enemies[j].points;
                    }
                    
                    
                    
                    break;
                }
            }
        }
    }

    // Levels
    if (Levelscore >= level * 10 )
    {

        level++;
        Levelscore = 0;

        Eclock.restart();


        
    
        Sspeed += 30;
        Espeed += 30;
        enemyRT -= 0.2f;

        levelupshow = true;
        Lclock.restart();
        
    }
    if (levelupshow && Lclock.getElapsedTime().asSeconds() > 2.0f)
    {
        levelupshow = false;
    }
}




void ControlsDis()
{
    resetGame();
    window.clear(Color(0, 0, 40));
    Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        return;
    }

    Eclock.restart();


    Text l0("INSTRUCTIONS", font, 40);
    l0.setFillColor(Color(200,200,200));
    l0.setPosition(475, 20);
    window.draw(l0);



    Text all("\t\t\t\t\t\t\t\t\t    Press A to move left and press D to move right\n\n\t\\t\t\t\t\t\t\t\t\t\t\t\t\tPress Space to shot bullets\n\n\t\t\t\t\t\tDestroy all boxes before they crosses the dotted line or you lose!\n\n\t\t\t\t\t\t\t\t\t\t\t  Press Enter to start game from level 1\n\n\t\t\t\t\t\t\t\t\t\t\t\t   Press Backspace to exit game\n\n\t\t\t\t\t    Red boxs will need 3 bullets to destroy, magenta 2, and yellow 1 ", font, 30);
    all.setPosition(10, 150);
    all.setFillColor(Color(200,200,200));
    window.draw(all);

    if (Keyboard::isKeyPressed(Keyboard::Backspace))
    {
        window.close();
    }
}


void ControlsDisW()
{
    resetGame();
    window.clear(Color(0, 0, 40));
    Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        return;
    }

    Eclock.restart();

    Text l("CONGRATULATIONS YOU WON ", font, 40);
    l.setFillColor(Color(200, 200, 200));
    l.setPosition(350, 0);
    window.draw(l);

    Text ll("if you want to play again then ", font, 30);
    ll.setFillColor(Color(200, 200, 200));
    ll.setPosition(430, 55);
    window.draw(ll);

    Text l0("INSTRUCTIONS", font, 40);
    l0.setFillColor(Color(200, 200, 200));
    l0.setPosition(475, 95);
    window.draw(l0);



    Text all("\t\t\t\t\t\t\t\t\t    Press A to move left and press D to move right\n\n\t\\t\t\t\t\t\t\t\t\t\t\t\t\tPress Space to shot bullets\n\n\t\t\t\t\t\tDestroy all boxes before they crosses the dotted line or you lose!\n\n\t\t\t\t\t\t\t\t\t\t\t  Press Enter to start game from level 1\n\n\t\t\t\t\t\t\t\t\t\t\t\t   Press Backspace to exit game\n\n\t\t\t\t\t    Red boxs will need 3 bullets to destroy, magenta 2, and yellow 1 ", font, 30);
    all.setPosition(10, 150);
    all.setFillColor(Color(200, 200, 200));
    window.draw(all);

    if (Keyboard::isKeyPressed(Keyboard::Backspace))
    {
        window.close();
    }
}

void renderGame() 
{
    

    window.clear(Color(0,0,30));
    window.draw(ship.shape);

    // golliyan
    for (int i = 0; i < maxB; i++)
    {
        if (bullets[i].active) 
        {
            window.draw(bullets[i].shape);  
        }
    }

    // enemy
    for (int i = 0; i < maxE; i++) 
    {
        if (enemies[i].active)
        {
            window.draw(enemies[i].shape);
        }
    }

    // display score wagera system
    Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        return;
    }

    Text name("Sasty Space\n    Shooter", font, 40);
    name.setPosition(970, 70);
    window.draw(name);


    Text levelt("    Level: " + to_string(level), font, 30);
    levelt.setPosition(1005, 245);
    window.draw(levelt);

    Text Levelscoretext("Level Score: " + to_string(Levelscore), font, 30);
    Levelscoretext.setPosition(960, 360);
    window.draw(Levelscoretext);

    Text totalscore("Total Score: " + to_string(Tscore), font, 30);
    totalscore.setPosition(960, 440);
    window.draw(totalscore);

    Text livest("Lives: " + to_string(lives), font, 30);
    livest.setPosition(960, 520);
    window.draw(livest);


    Text l00("=============================================================================", font, 20);
    l00.setPosition(50, 580);
    window.draw(l00);

    RectangleShape top(Vector2f(1280, 50));
    top.setFillColor(Color(30,10,100));
    top.setPosition(0, 0);
    window.draw(top);


    RectangleShape bot(Vector2f(1280, 50));
    bot.setFillColor(Color(30, 10, 100));
    bot.setPosition(0, 670);
    window.draw(bot);


    RectangleShape v1(Vector2f(50, 720));
    v1.setFillColor(Color(30, 10, 100));
    v1.setPosition(0, 50);
    window.draw(v1);

    RectangleShape v2(Vector2f(50, 720));
    v2.setFillColor(Color(30, 10, 100));
    v2.setPosition(900, 0);
    window.draw(v2); 

    RectangleShape v3(Vector2f(50, 720));
    v3.setFillColor(Color(30, 10, 100));
    v3.setPosition(1230, 0);
    window.draw(v3);
    
    RectangleShape h1(Vector2f(350, 50));
    h1.setFillColor(Color(30,10,100));
    h1.setPosition(950,180);
    window.draw(h1);

    RectangleShape h2(Vector2f(350, 50));
    h2.setFillColor(Color(30, 10, 100));
    h2.setPosition(950, 300);
    window.draw(h2);





    if (levelupshow)
    {
        Text lu("LEVEL UP", font, 70);
        lu.setFillColor(Color(150,150,150,50));
        lu.setPosition(300, 250);
        window.draw(lu);

        if (Lclock.getElapsedTime().asSeconds() > 2.0f)
        {
            levelupshow = false; 
        }
    }
    
    window.display();
}

// files
void saveHighScore(int score) 
{
    ofstream file("highscore.txt");
    if (file.is_open())
    {
        file << score;
    }
    file.close();
}

int loadHighScore() 
{
    ifstream file("highscore.txt");
    int highScore = 0;
    if (file.is_open())
    {
        file >> highScore;
    }
    file.close();

    return highScore ;
}

int main()
{
    initGame();    
    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed || Keyboard::isKeyPressed(Keyboard::Backspace))
            {
                window.close();
            }
        }

        if (showcontrols)
        {
            window.clear();
            ControlsDis();
            window.display();

            if (Keyboard::isKeyPressed(Keyboard::Enter))
            {
                showcontrols = false; 
                resetGame(); 
            }
            continue; 
        }

        else if (showcontrolss)
        {
            window.clear();
            ControlsDisW();
            window.display();

            if (Keyboard::isKeyPressed(Keyboard::Enter))
            {
                showcontrolss = false;
                resetGame();
            }
            continue;
        }

        float deltaTime = Gclock.restart().asSeconds();

        Input(deltaTime);
        updateGame(deltaTime);
        renderGame();


        int finalscore;
        int highScore = loadHighScore();

        if(level == 1)
        {
            finalscore = Levelscore + 0;
        }
        if (level == 2)
        {
            finalscore = Levelscore + 10;
        }
        if (level == 3)
        {
            finalscore = Levelscore + 30;
        }
        if (level == 4)
        {
            finalscore = Levelscore + 60;
        }
        if (level == 5)
        {
            finalscore = Levelscore + 100;
        }
            


        // khatam?
        if (lives <= 0) 
        {
            Tscore = 0;
            if (finalscore > highScore)
            {
                saveHighScore(finalscore);
                cout << "Game Over! Final Score: " << finalscore << "\nHigh Score: " << finalscore << endl;
            }
            else 
            {
                cout << "Game Over! Final Score: " << finalscore << "\nHigh Score: " << highScore << endl;
            }
            showcontrols = true;
            
        }
        else if (level > 5) 
        {
            saveHighScore(finalscore);
            cout << "Congratulations! YOU WON " << endl;
            showcontrolss = true;
        }
    }
    return 0;
}

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "AssetLoader.h"
#include <vector>
#include <sstream>

void updateBranches(int seed);
constexpr int NUM_BRANCHES = 6;
std::vector<sf::Sprite> branches;

enum class SIDE { LEFT, RIGHT, NONE};
std::vector<SIDE> branchPositions;

int main()
{
    auto* assetLoader = new Timber::AssetLoader();
    sf::RenderWindow window(sf::VideoMode({1920, 1080}), "Game Window");
    //Loading textures
    std::vector<std::string> textureNames{
        "background.png",
        "tree.png",
        "bee.png",
        "cloud.png",
        "branch.png",
        "player.png",
        "rip.png",
        "axe.png",
        "log.png"
    };
    std::vector<std::string> soundNames{
        "chop.wav",
        "death.wav",
        "out_of_time.wav"
    };
    std::vector<std::string> fontNames {
        "KOMIKAP_.ttf"
    };
    assetLoader->loadTextures(textureNames);
    assetLoader->loadSounds(soundNames);
    assetLoader->loadFonts(fontNames);

    sf::Sprite backgroundSprite(*assetLoader->getTexture(textureNames.at(0)));
    backgroundSprite.setPosition({0,0});

    //Sound stuff chop, death, lose
    sf::Sound chop(*assetLoader->getSound(soundNames.at(0)));
    sf::Sound death(*assetLoader->getSound(soundNames.at(1)));
    sf::Sound oot(*assetLoader->getSound(soundNames.at(2)));

    //Make tree entity
    sf::Sprite treeSprite(*assetLoader->getTexture(textureNames.at(1)));
    treeSprite.setPosition({810,0});

    //Bee stuff
    bool isBeeMoving{false};
    int beeSpeed{0};
    sf::Sprite beeSprite(*assetLoader->getTexture(textureNames.at(2)));
    beeSprite.setPosition({0, 800});

    //Cloud Stuff
    std::vector<sf::Sprite> clouds;
    sf::Texture cloudTexture = *assetLoader->getTexture(textureNames.at(3));
    for (int i = 0; i < 3; i++) {
        sf::Sprite cloudSprite(cloudTexture);
        cloudSprite.setPosition({0, 250 * static_cast<float>(i)});
        clouds.push_back(cloudSprite);
    }
    bool cloudActive[3];
    float cloudSpeeds[3];
    for (int i = 0; i < 3; i++) {
        cloudActive[i] = false;
        cloudSpeeds[i] = 0.0f;
    }

    //branch stuff
    sf::Texture branchTexture = *assetLoader->getTexture(textureNames.at(4));
    for (int i = 0; i < NUM_BRANCHES; i++) {
        sf::Sprite branchSprite(branchTexture);
        branchSprite.setPosition({-2000, -2000});
        branchSprite.setOrigin({220,20});
        branches.push_back(branchSprite);
        branchPositions.push_back(SIDE::NONE);
    }

    //Player stuff
    sf::Sprite playerSprite(*assetLoader->getTexture(textureNames.at(5)));
    playerSprite.setPosition({580, 720});
    auto playerSide{SIDE::LEFT};

    //Gravestone stuff
    sf::Sprite ripSprite(*assetLoader->getTexture(textureNames.at(6)));
    ripSprite.setPosition({600, 2000});

    //Axe stuff
    sf::Sprite axeSprite(*assetLoader->getTexture(textureNames.at(7)));
    axeSprite.setPosition({700, 830});
    constexpr float AXE_POS_LEFT{700};
    constexpr float AXE_POS_RIGHT{1075};

    //Log stuff
    sf::Sprite logSprite(*assetLoader->getTexture(textureNames.at(8)));
    logSprite.setPosition({810,720});
    bool isLogActive{false};
    float logSpeedX{1000};
    float logSpeedY{-1500};

    sf::Clock clock;
    constexpr float TIME_BAR_DEFAULT_WIDTH{400};
    constexpr float TIME_BAR_DEFAULT_HEIGHT{80};

    sf::RectangleShape timeBar({TIME_BAR_DEFAULT_WIDTH, TIME_BAR_DEFAULT_HEIGHT});
    timeBar.setFillColor(sf::Color::Red);
    timeBar.setPosition({(1920/2)-TIME_BAR_DEFAULT_WIDTH / 2, 980});
    sf::Time gameTimeTotal;
    float timeRemaining = 6.0f;
    float timeBarWidthPS = TIME_BAR_DEFAULT_WIDTH / timeRemaining;

    bool isPaused{false};
    sf::Font font = *assetLoader->getFont(fontNames.at(0));
    sf::Text msgText{font, "Press Enter to Start!"};
    sf::Text scoreText{font, "Score: "};
    msgText.setCharacterSize(75);
    scoreText.setCharacterSize(100);
    msgText.setFillColor(sf::Color::White);
    scoreText.setFillColor(sf::Color::White);

    sf::FloatRect textRect{msgText.getLocalBounds()};
    msgText.setOrigin({textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f});
    msgText.setPosition({1920/2.0f, 1080/2.0f});
    scoreText.setPosition({20, 20});
    int score{0};
    bool isAcceptInput{false};

    window.setKeyRepeatEnabled(false); // might need to change this later due to holding down button not working (only registers at time of pressed once)
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* keyPressed = event ->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                    isPaused = !isPaused;
                    score = 0;
                    timeRemaining = 6.0f;
                    for (int i = 0; i < NUM_BRANCHES; i++) {
                        branchPositions.at(i) = SIDE::NONE;
                    }
                    ripSprite.setPosition({675, 2000});
                    playerSprite.setPosition({580, 720});
                    isAcceptInput = true;
                } else if ( !isPaused && isAcceptInput && keyPressed->scancode == sf::Keyboard::Scancode::Right) {
                    playerSide = SIDE::RIGHT;
                    score++;
                    timeRemaining += ( 2/score) + .15;
                    axeSprite.setPosition({AXE_POS_RIGHT, axeSprite.getPosition().y});
                    playerSprite.setPosition({1200, 720});
                    updateBranches(score);
                    logSprite.setPosition({810, 720});
                    logSpeedX = -5000;
                    isLogActive = true;
                    isAcceptInput = false;
                    chop.play();
                } else if (!isPaused && isAcceptInput && keyPressed->scancode == sf::Keyboard::Scancode::Left) {
                    playerSide = SIDE::LEFT;
                    score++;
                    timeRemaining += ( 2/score) + .15;
                    axeSprite.setPosition({AXE_POS_LEFT, axeSprite.getPosition().y});
                    playerSprite.setPosition({580, 720});
                    updateBranches(score);
                    logSprite.setPosition({810, 720});
                    logSpeedX = 5000;
                    isLogActive = true;
                    isAcceptInput = false;
                    chop.play();
                }
            } else if (const auto* keyPressed = event ->getIf<sf::Event::KeyReleased>()) {
                if (!isPaused && keyPressed->scancode == sf::Keyboard::Scancode::Left || keyPressed->scancode == sf::Keyboard::Scancode::Right) {
                    isAcceptInput = true;
                    axeSprite.setPosition({2000, axeSprite.getPosition().y});
                }
            }
        }
        sf::Time delta = clock.restart();
        timeRemaining -= delta.asSeconds();
        if (!isPaused && timeRemaining <= 0.0f) {
            isPaused = true;
            msgText.setString("Time out!");
            sf::FloatRect rect{msgText.getLocalBounds()};
            msgText.setOrigin({
                rect.position.x + rect.size.x / 2.0f,
                rect.position.y + rect.size.y / 2.0f
            });
            timeBar.setSize({0, TIME_BAR_DEFAULT_HEIGHT});
            oot.play();
        }
        if (!isPaused) {
            timeBar.setSize({timeBarWidthPS * timeRemaining, TIME_BAR_DEFAULT_HEIGHT});
            if (!isBeeMoving) {
                srand(static_cast<int>(time(nullptr)));
                beeSpeed = rand() % 200 + 200;
                srand(static_cast<int>(time(nullptr) * 10));
                float height = rand() % 500 + 500;
                beeSprite.setPosition({2000, height});
                isBeeMoving = true;
            } else {
                beeSprite.setPosition({
                    beeSprite.getPosition().x - (beeSpeed * delta.asSeconds()),
                     beeSprite.getPosition().y
                });
                if (beeSprite.getPosition().x < -100) {
                    isBeeMoving = false;
                }
            }
            for (int i = 0; i < 3; i++) {
                if (!cloudActive[i]) {
                    srand(static_cast<int>(time(nullptr) * 10 * i));
                    cloudSpeeds[i] = rand() % 50 + (10 * i);
                    srand(static_cast<int>(time(nullptr)) * 10 * i);
                    float height = rand() % 150 + (60 * i);
                    clouds.at(i).setPosition({-200, height});
                    cloudActive[i] = true;
                } else {
                    clouds.at(i).setPosition({
                        clouds.at(i).getPosition().x + (cloudSpeeds[i] * delta.asSeconds()),
                        clouds.at(i).getPosition().y
                    });
                    if (clouds.at(i).getPosition().x > 1920) {
                        cloudActive[i] = false;
                    }
                }
            }
            for (int i = 0; i < NUM_BRANCHES; i++) {
                float height = i * 150;
                switch (branchPositions.at(i)) {
                    case SIDE::LEFT:
                        branches.at(i).setPosition({610, height});
                        branches.at(i).setRotation(sf::degrees(180.0f));
                        break;
                    case SIDE::RIGHT:
                        branches.at(i).setPosition({1330, height});
                        branches.at(i).setRotation(sf::degrees(0));
                        break;
                    default:
                            branches.at(i).setPosition({3000, height}); // hides it??
                }
            }
            if (isLogActive) {
                logSprite.setPosition({
                    logSprite.getPosition().x + (logSpeedX * delta.asSeconds()),
                    logSprite.getPosition().y + (logSpeedY * delta.asSeconds())
                });
                if (logSprite.getPosition().x < -100 || logSprite.getPosition().y > 2000) {
                    isLogActive = false;
                    logSprite.setPosition({810, 720});
                }
            }
            if (branchPositions.at(5) == playerSide) {
                isPaused = true;
                isAcceptInput = false;
                ripSprite.setPosition({525, 760});
                playerSprite.setPosition({2000, 660});
                msgText.setString("You died");
                sf::FloatRect rect{msgText.getLocalBounds()};
                msgText.setOrigin({rect.position.x + rect.size.x / 2.0f, rect.position.y + rect.size.y / 2.0f});
                msgText.setPosition({1920/2.0f,1080/2.0f});
                death.play();
            }
            std::stringstream ss;
            ss  << "Score: " << score;
            scoreText.setString(ss.str());
        }
        window.clear();
        window.draw(backgroundSprite);
        for (sf::Sprite cloud : clouds) {
            window.draw(cloud);
        }
        for (sf::Sprite branch : branches) {
            window.draw(branch);
        }
        window.draw(treeSprite);
        window.draw(playerSprite);
        window.draw(axeSprite);
        window.draw(logSprite);
        window.draw(ripSprite);
        window.draw(beeSprite);
        window.draw(scoreText);
        window.draw(timeBar);
        if (isPaused) {
            window.draw(msgText);
        }
        window.display();
    }
}

void updateBranches(int seed) {
    for (int i = NUM_BRANCHES - 1; i > 0; i--) {
        branchPositions.at(i) = branchPositions.at(i - 1);
    }

    srand(static_cast<int>(time(0))+seed);
    int r = rand() % 5;
    switch (r) {
        case 0:
            branchPositions.at(0) = SIDE::LEFT;
            break;
        case 1:
            branchPositions.at(0) = SIDE::RIGHT;
            break;
        default:
            branchPositions.at(0) = SIDE::NONE;
    }
}

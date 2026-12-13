#include<SFML/Graphics.hpp>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<string>

struct Monster
{
    sf::Sprite sprite;
    float speed;
    enum class State { Walk, Idle, Attack, Dead } state;
    int health;
    bool isAlive;
    sf::Clock deathClock;
    float deathDuration;
};

enum class Direction
{
    Left,
    Right,
    Up
};

Direction facing = Direction::Right; // default

struct Bullet
{
    sf::Sprite sprite;
    sf::Vector2f velocity;
    bool active;
};

int main()
{
    // Store the original view size
    const sf::Vector2f VIEW_SIZE = { 1400, 1100 };

    // Create window
    sf::RenderWindow window(sf::VideoMode({ 1400, 1100 }), "Display PNG - SFML 3");

    // Create a view to maintain game's coordinate system
    sf::View gameView(sf::FloatRect(0, 0, VIEW_SIZE.x, VIEW_SIZE.y));
    window.setView(gameView);

    // Load textures
    sf::Texture b1;
    if (!b1.loadFromFile("Assets/postapocalypse4.png"))
    {
        std::cerr << "Failed to load background.png" << std::endl;
        return -1;
    }

    sf::Texture c1;
    if (!c1.loadFromFile("Assets/idlee.png"))
    {
        std::cerr << "Failed to load idle.png" << std::endl;
        return -1;
    }

    sf::Texture c1_2;
    if (!c1_2.loadFromFile("Assets/idlee_left.png"))
    {
        std::cerr << "Failed to load idle_left.png" << std::endl;
        return -1;
    }

    sf::Texture c1_up;
    if (!c1_up.loadFromFile("Assets/up.png"))
    {
        std::cerr << "Failed to load up.png" << std::endl;
        return -1;
    }

    sf::Texture c1_right;
    if (!c1_right.loadFromFile("Assets/right.png"))
    {
        std::cerr << "Failed to load right.png" << std::endl;
        return -1;
    }

    sf::Texture c1_left;
    if (!c1_left.loadFromFile("Assets/left.png"))
    {
        std::cerr << "Failed to load left.png" << std::endl;
        return -1;
    }

    sf::Texture c1_crouch_right;
    if (!c1_crouch_right.loadFromFile("Assets/crouch_right.png"))
    {
        std::cerr << "Failed to load crouch_right.png" << std::endl;
        return -1;
    }

    sf::Texture c1_crouch_left;
    if (!c1_crouch_left.loadFromFile("Assets/crouch_left.png"))
    {
        std::cerr << "Failed to load crouch_left.png" << std::endl;
        return -1;
    }

    // Load bullet textures
    sf::Texture bulletTexture;
    if (!bulletTexture.loadFromFile("Assets/bullet.png"))
    {
        std::cerr << "Failed to load bullet.png" << std::endl;
        return -1;
    }

    sf::Texture bullet_verticalTexture;
    if (!bullet_verticalTexture.loadFromFile("Assets/bullet_vertical.png"))
    {
        std::cerr << "Failed to load bullet_vertical.png" << std::endl;
        return -1;
    }

    // Load monster textures
    sf::Texture d_idle;
    if (!d_idle.loadFromFile("Assets/demon_idle.png"))
    {
        std::cerr << "Failed to load demon_idle.png" << std::endl;
        return -1;
    }

    sf::Texture d_walk;
    if (!d_walk.loadFromFile("Assets/demon_walk.png"))
    {
        std::cerr << "Failed to load demon_walk.png" << std::endl;
        return -1;
    }

    sf::Texture d_attack;
    if (!d_attack.loadFromFile("Assets/demon_attack.png"))
    {
        std::cerr << "Failed to load demon_attack.png" << std::endl;
        return -1;
    }

    sf::Texture d_death;
    if (!d_death.loadFromFile("Assets/demon_death.png"))
    {
        std::cerr << "Failed to load demon_death.png" << std::endl;
        return -1;
    }

    sf::Font font;
    if (!font.loadFromFile("Assets/arial.ttf"))
    {
        std::cerr << "Failed to load font" << std::endl;
    }

    sf::Texture h_death;
    if (!h_death.loadFromFile("Assets/hero_death.png"))
    {
        std::cerr << "Failed to load hero_death.png" << std::endl;
        return -1;
    }

    std::vector<Bullet> bullets;
    float bulletSpeed = 5.0f;

    // Create sprites
    sf::Sprite background(b1);
    sf::Sprite character_idle(c1);
    sf::Sprite character_up(c1_up);
    sf::Sprite character_right(c1_right);
    sf::Sprite character_left(c1_left);
    sf::Sprite initial_left(c1_2);
    sf::Sprite crouch_left(c1_crouch_left);
    sf::Sprite crouch_right(c1_crouch_right);
    sf::Sprite hero_death(h_death);

    // visual height for character
    float desiredHeight = 200.f;

    // function to normalize sprite size and origin
    auto normalize = [&](sf::Sprite& s)
        {
            sf::FloatRect b = s.getLocalBounds();
            float scale = desiredHeight / b.height;
            s.setScale(scale, scale);
            s.setOrigin(b.width / 2.f, b.height);  // bottom-center
        };

    normalize(character_idle);
    normalize(character_up);
    normalize(character_right);
    normalize(character_left);
    normalize(crouch_left);
    normalize(crouch_right);
    normalize(initial_left);
    normalize(hero_death);

    // position on screen
    float posX = 400.f;
    float posY = 1000.f;
    character_idle.setPosition(posX, posY);
    hero_death.setPosition(posX, posY);

    bool is_right = true;
    float moveSpeed = 0.8f;

    // Track current character texture
    sf::Texture* currentTexture = &c1;

    // Add debug visualization 
    bool debugMode = false;
    std::vector<sf::CircleShape> debugPoints;

    // --- CREATE MONSTER OUTSIDE THE LOOP ---
    Monster demon;
    demon.sprite.setTexture(d_walk);   // initial sprite
    demon.speed = 0.25f;                // walking speed
    demon.state = Monster::State::Walk;
    demon.health = 10;                  // 10 hits to kill
    demon.isAlive = true;
    demon.deathDuration = 2.0f;         // Show death animation for 2 seconds

    // Set monster scale to 2.0f
    demon.sprite.setScale(2.0f, 2.0f);

    // Set origin to bottom-center for proper positioning
    sf::FloatRect demonBounds = demon.sprite.getLocalBounds();
    demon.sprite.setOrigin(demonBounds.width / 2.f, demonBounds.height);

    // Place monster ON THE GROUND (same as player)
    demon.sprite.setPosition(VIEW_SIZE.x - 100.f, posY + 115.f); // aligned with player Y

    sf::Clock monsterAnimClock;
    float monsterAnimInterval = 0.2f;
    bool toggleAttackIdle = false;

    // Store the character's position BEFORE movement for collision response
    sf::Vector2f previousPlayerPos = character_idle.getPosition();

    // monster Count and tracking
    int total_monsters = 5;
    int monsters_spawned = 1;  // We've already spawned the first one
    int monsters_killed = 0;   // Track killed monsters
    bool waiting_for_next_spawn = false;
    sf::Clock spawnDelayClock;
    float spawn_delay = 3.0f;  // 3 seconds delay between monsters

    // Create text object for displaying monster count
    sf::Text monsterCountText;
    monsterCountText.setFont(font);
    monsterCountText.setCharacterSize(30);
    monsterCountText.setFillColor(sf::Color::White);
    monsterCountText.setStyle(sf::Text::Bold);
    monsterCountText.setPosition(20.f, 20.f);  // Top-left corner
    monsterCountText.setString("Monsters: 1/5");

    // Player's health
    int playerHealth = 50;
    int playerMaxHealth = 50;
    bool playerIsAlive = true;
    sf::Vector2f playerDeathPosition;  // Store where player died

    // Monster attack timing
    sf::Clock monsterAttackClock;
    float monsterAttackInterval = 1.0f; // Attack every 1 second
    bool canAttack = true;

    // Create health text display
    sf::Text healthText;
    healthText.setFont(font);
    healthText.setCharacterSize(30);
    healthText.setFillColor(sf::Color::Red);
    healthText.setPosition(20.f, 60.f); // Below monster counter
    healthText.setString("Health: " + std::to_string(playerHealth) + "/" + std::to_string(playerMaxHealth));

    // Create health bar
    sf::RectangleShape healthBarBackground(sf::Vector2f(200, 20));
    healthBarBackground.setPosition(20.f, 100.f);
    healthBarBackground.setFillColor(sf::Color(50, 50, 50, 200));
    healthBarBackground.setOutlineColor(sf::Color::White);
    healthBarBackground.setOutlineThickness(1.f);

    sf::RectangleShape healthBar(sf::Vector2f(200, 20));
    healthBar.setPosition(20.f, 100.f);
    healthBar.setFillColor(sf::Color::Green);


    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            // Handle fullscreen toggle
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F11)
            {
                static bool isFullscreen = false;
                isFullscreen = !isFullscreen;

                if (isFullscreen)
                {
                    // Get desktop mode for fullscreen
                    auto desktop = sf::VideoMode::getDesktopMode();
                    window.create(desktop, "Display PNG - SFML 3", sf::Style::Fullscreen);
                }
                else
                {
                    window.create(sf::VideoMode({ 1400, 1100 }), "Display PNG - SFML 3", sf::Style::Default);
                }

                // Always set the view to maintain game coordinates
                window.setView(gameView);
            }

            // Toggle debug mode with D key
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::D)
            {
                debugMode = !debugMode;
            }
        }

        // Store player's position BEFORE movement
        previousPlayerPos = character_idle.getPosition();

        // Handle movement and facing direction (only if player is alive)
        if (playerIsAlive)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            {
                character_idle.setTexture(c1_right, true);
                character_idle.move(moveSpeed, 0.f);
                is_right = true;
                facing = Direction::Right;
                currentTexture = &c1_right;
            }
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            {
                character_idle.setTexture(c1_left, true);
                character_idle.move(-moveSpeed, 0.f);
                is_right = false;
                facing = Direction::Left;
                currentTexture = &c1_left;
            }
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            {
                character_idle.setTexture(c1_up, true);
                facing = Direction::Up;
                currentTexture = &c1_up;
            }
            else
            {
                if (is_right)
                {
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
                    {
                        character_idle.setTexture(c1_crouch_right, true);
                        facing = Direction::Right;
                        currentTexture = &c1_crouch_right;
                    }
                    else
                    {
                        character_idle.setTexture(c1, true);
                        facing = Direction::Right;
                        currentTexture = &c1;
                    }
                }
                else
                {
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
                    {
                        character_idle.setTexture(c1_crouch_left, true);
                        facing = Direction::Left;
                        currentTexture = &c1_crouch_left;
                    }
                    else
                    {
                        character_idle.setTexture(c1_2, true);
                        facing = Direction::Left;
                        currentTexture = &c1_2;
                    }
                }
            }
        }

        // Handle shooting (only if player is alive)
        static bool canShoot = true;

        if (playerIsAlive && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl))
        {
            if (canShoot)
            {
                Bullet bullet;

                // Choose bullet texture based on direction
                if (facing == Direction::Up)
                    bullet.sprite.setTexture(bullet_verticalTexture);
                else
                    bullet.sprite.setTexture(bulletTexture);

                // Set bullet scale and origin
                bullet.sprite.setScale(3.0f, 3.0f);
                sf::FloatRect bulletBounds = bullet.sprite.getLocalBounds();
                bullet.sprite.setOrigin(bulletBounds.width / 2.f, bulletBounds.height / 2.f);

                // --- BULLET SPAWN POSITION ---
                sf::Vector2f spawnPos;
                sf::FloatRect cb = character_idle.getGlobalBounds();

                // Base vertical position (gun height) relative to sprite bottom
                if (facing == Direction::Up)
                {
                    spawnPos.y = character_idle.getPosition().y - cb.height; // top of sprite

                    // Determine horizontal alignment based on current texture
                    if (currentTexture == &c1_right || currentTexture == &c1_crouch_right)
                        spawnPos.x = character_idle.getPosition().x + cb.width * 0.05f;
                    else if (currentTexture == &c1_left || currentTexture == &c1_2 || currentTexture == &c1_crouch_left)
                        spawnPos.x = character_idle.getPosition().x - cb.width * 0.05f;
                    else
                        spawnPos.x = character_idle.getPosition().x; // fallback, center
                }
                else
                {
                    spawnPos.y = character_idle.getPosition().y - cb.height * 0.55f; // shoulder height
                    if (facing == Direction::Right)
                        spawnPos.x = character_idle.getPosition().x + cb.width * 0.35f; // right side
                    else if (facing == Direction::Left)
                        spawnPos.x = character_idle.getPosition().x - cb.width * 0.35f; // left side
                }

                bullet.sprite.setPosition(spawnPos);

                // Set velocity based on facing
                if (facing == Direction::Right)
                    bullet.velocity = { bulletSpeed, 0.f };
                else if (facing == Direction::Left)
                    bullet.velocity = { -bulletSpeed, 0.f };
                else if (facing == Direction::Up)
                    bullet.velocity = { 0.f, -bulletSpeed };

                bullet.active = true;
                bullets.push_back(bullet);
                canShoot = false;

                // Debug points
                if (debugMode)
                {
                    sf::CircleShape debugPoint(5.f);
                    debugPoint.setFillColor(sf::Color::Red);
                    debugPoint.setOrigin(2.5f, 2.5f);
                    debugPoint.setPosition(spawnPos);
                    debugPoints.push_back(debugPoint);

                    if (debugPoints.size() > 50)
                        debugPoints.erase(debugPoints.begin());
                }
            }
        }
        else
        {
            canShoot = true;
        }

        // Check if current monster is dead and death animation finished
        if (!demon.isAlive && !waiting_for_next_spawn)
        {
            if (demon.deathClock.getElapsedTime().asSeconds() > demon.deathDuration)
            {
                // Death animation finished, start spawn timer
                waiting_for_next_spawn = true;
                spawnDelayClock.restart();
                monsters_killed++;
            }
        }

        // Check if it is time to spawn next monster
        if (waiting_for_next_spawn && monsters_spawned < total_monsters)
        {
            if (spawnDelayClock.getElapsedTime().asSeconds() > spawn_delay)
            {
                // Reset monster to alive state
                demon.isAlive = true;
                demon.health = 10;
                demon.state = Monster::State::Walk;
                demon.sprite.setTexture(d_walk, true);

                // Reset position
                demon.sprite.setPosition(VIEW_SIZE.x - 100.f, posY + 115.f);

                monsters_spawned++;
                waiting_for_next_spawn = false;

                // Update text display
                monsterCountText.setString("Monsters: " + std::to_string(monsters_spawned) + "/" + std::to_string(total_monsters));

                std::cout << "Spawning monster " << monsters_spawned << " of " << total_monsters << std::endl;
            }
        }

        if (!demon.isAlive && monsters_spawned >= total_monsters && monsters_killed >= total_monsters)
        {
            // All monsters killed
            monsterCountText.setString("VICTORY! All monsters defeated!");
        }
        else if (waiting_for_next_spawn && monsters_spawned < total_monsters)
        {
            // Waiting for next spawn
            float timeLeft = spawn_delay - spawnDelayClock.getElapsedTime().asSeconds();
            monsterCountText.setString("Monsters: " + std::to_string(monsters_killed) + "/" + std::to_string(total_monsters) +
                " - Next in: " + std::to_string(static_cast<int>(timeLeft)) + "s");
        }

        // --- MONSTER BEHAVIOR ---
        if (demon.isAlive && playerIsAlive)  // Only attack if player is alive
        {
            sf::Vector2f demonPos = demon.sprite.getPosition();
            sf::Vector2f playerPos = character_idle.getPosition();
            float distance = std::abs(demonPos.x - playerPos.x);

            if (distance > 150.f)
            {
                demon.state = Monster::State::Walk;
                demon.sprite.setTexture(d_walk, true);

                float dir = (playerPos.x < demonPos.x ? -1.f : 1.f);
                demon.sprite.move(dir * demon.speed, 0.f);
            }
            else
            {
                demon.state = Monster::State::Attack;

                // Damage player if attack cooldown is ready
                if (playerIsAlive && canAttack)
                {
                    playerHealth -= 10;
                    canAttack = false;
                    monsterAttackClock.restart();

                    // Update health display
                    healthText.setString("Health: " + std::to_string(playerHealth) + "/" + std::to_string(playerMaxHealth));

                    // Update health bar
                    float healthPercent = std::max(0.0f, (float)playerHealth / playerMaxHealth);
                    healthBar.setSize(sf::Vector2f(200 * healthPercent, 20));

                    // Change color based on health
                    if (healthPercent > 0.5f)
                        healthBar.setFillColor(sf::Color::Green);
                    else if (healthPercent > 0.25f)
                        healthBar.setFillColor(sf::Color::Yellow);
                    else
                        healthBar.setFillColor(sf::Color::Red);

                    std::cout << "Player hit! Health: " << playerHealth << "/" << playerMaxHealth << std::endl;

                    if (playerHealth <= 0)
                    {
                        playerIsAlive = false;
                        playerHealth = 0;
                        // Save the position where player died
                        playerDeathPosition = character_idle.getPosition();

                        // Update health display one last time
                        healthText.setString("Health: 0/" + std::to_string(playerMaxHealth));
                        healthBar.setSize(sf::Vector2f(0, 20));

                        std::cout << "GAME OVER! Player died!" << std::endl;
                    }
                }

                // Reset attack cooldown
                if (!canAttack && monsterAttackClock.getElapsedTime().asSeconds() >= monsterAttackInterval)
                {
                    canAttack = true;
                }

                if (monsterAnimClock.getElapsedTime().asSeconds() >= monsterAnimInterval)
                {
                    toggleAttackIdle = !toggleAttackIdle;
                    monsterAnimClock.restart();

                    if (toggleAttackIdle)
                        demon.sprite.setTexture(d_attack, true);
                    else
                        demon.sprite.setTexture(d_idle, true);
                }
            }
        }
        else if (!playerIsAlive)
        {
            // Player is dead, monster can idle or stop
            demon.state = Monster::State::Idle;
            demon.sprite.setTexture(d_idle, true);
        }
        else
        {
            // Monster is dead
            demon.state = Monster::State::Dead;
            demon.sprite.setTexture(d_death, true);
        }

        // Create monster collision bounds FRESH EACH FRAME
        float monsterCollisionWidth = 80.f;
        float monsterCollisionHeight = 300.f;
        float monsterCollisionLeft = demon.sprite.getPosition().x - monsterCollisionWidth / 2.f;
        float monsterCollisionTop = demon.sprite.getPosition().y - monsterCollisionHeight + 20.f;

        sf::FloatRect tightMonsterBounds(
            monsterCollisionLeft,
            monsterCollisionTop,
            monsterCollisionWidth,
            monsterCollisionHeight
        );

        // --- PLAYER and MONSTER COLLISION ---
        sf::FloatRect playerBounds = character_idle.getGlobalBounds();
        sf::Vector2f movement = character_idle.getPosition() - previousPlayerPos;

        if (playerIsAlive && demon.isAlive && movement.x != 0.f)
        {
            // Predict where the player would be after movement
            sf::FloatRect nextBounds = playerBounds;
            nextBounds.left += movement.x;

            // Check if the predicted position would intersect with monster
            if (nextBounds.intersects(tightMonsterBounds))
            {
                float playerCenterX = character_idle.getPosition().x;
                float monsterCenterX = demon.sprite.getPosition().x;

                if (movement.x > 0.f) // Moving right
                {
                    if (playerCenterX < monsterCenterX)
                    {
                        float maxX = tightMonsterBounds.left - playerBounds.width / 2.f;
                        character_idle.setPosition(maxX, character_idle.getPosition().y);
                    }
                }
                else if (movement.x < 0.f) // Moving left
                {
                    if (playerCenterX > monsterCenterX)
                    {
                        float minX = tightMonsterBounds.left + tightMonsterBounds.width + playerBounds.width / 2.f;
                        character_idle.setPosition(minX, character_idle.getPosition().y);
                    }
                }
            }
        }

        // Screen boundaries (only if player is alive)
        if (playerIsAlive)
        {
            playerBounds = character_idle.getGlobalBounds();
            if (playerBounds.left < 0)
            {
                character_idle.setPosition(playerBounds.width / 2, character_idle.getPosition().y);
            }
            if (playerBounds.left + playerBounds.width > VIEW_SIZE.x)
            {
                character_idle.setPosition(VIEW_SIZE.x - playerBounds.width / 2, character_idle.getPosition().y);
            }
        }

        // --- BULLET and MONSTER COLLISION ---
        for (auto it = bullets.begin(); it != bullets.end();)
        {
            bool bulletHit = false;

            if (demon.isAlive && it->active)
            {
                sf::FloatRect bulletBounds = it->sprite.getGlobalBounds();

                if (bulletBounds.intersects(tightMonsterBounds))
                {
                    demon.health--;
                    bulletHit = true;

                    std::cout << "HIT! Demon health: " << demon.health << "/10" << std::endl;

                    if (demon.health <= 0)
                    {
                        demon.isAlive = false;
                        demon.state = Monster::State::Dead;
                        demon.sprite.setTexture(d_death, true);
                        demon.deathClock.restart();
                        std::cout << "Demon died!" << std::endl;
                    }
                }
            }

            if (bulletHit)
            {
                it = bullets.erase(it);
            }
            else
            {
                it->sprite.move(it->velocity);
                sf::Vector2f p = it->sprite.getPosition();
                if (p.x < -100 || p.x > VIEW_SIZE.x + 100 ||
                    p.y < -100 || p.y > VIEW_SIZE.y + 100)
                {
                    it = bullets.erase(it);
                }
                else
                {
                    ++it;
                }
            }
        }

        // Draw everything
        window.clear();
        window.draw(background);

        // Draw character based on alive state
        if (playerIsAlive)
        {
            window.draw(character_idle);
        }
        else
        {
            // Draw death sprite at the position where player died
            hero_death.setPosition(playerDeathPosition);
            window.draw(hero_death);
        }

        // Draw health display
        window.draw(healthBarBackground);
        window.draw(healthBar);
        window.draw(healthText);

        // Draw GAME OVER text if player is dead
        if (!playerIsAlive)
        {
            sf::Text gameOverText;
            gameOverText.setFont(font);
            gameOverText.setString("GAME OVER");
            gameOverText.setCharacterSize(100);
            gameOverText.setFillColor(sf::Color::Red);
            gameOverText.setPosition(VIEW_SIZE.x / 2 - 310, VIEW_SIZE.y / 2 - 50);
            window.draw(gameOverText);
        }

        // Draw monster if it is alive or death animation is still playing
        if (demon.isAlive || demon.deathClock.getElapsedTime().asSeconds() <= demon.deathDuration)
        {
            window.draw(demon.sprite);
        }

        // Draw all bullets
        for (const auto& bullet : bullets)
        {
            window.draw(bullet.sprite);
        }

        // Draw monster count text
        window.draw(monsterCountText);

        // Draw debug points if debug mode is on
        if (debugMode)
        {
            for (const auto& point : debugPoints)
            {
                window.draw(point);
            }

            // Draw monster collision box
            if (demon.isAlive)
            {
                sf::RectangleShape collisionBox(sf::Vector2f(tightMonsterBounds.width, tightMonsterBounds.height));
                collisionBox.setPosition(tightMonsterBounds.left, tightMonsterBounds.top);
                collisionBox.setFillColor(sf::Color(255, 0, 0, 100));
                collisionBox.setOutlineColor(sf::Color::Red);
                collisionBox.setOutlineThickness(1.f);
                window.draw(collisionBox);
            }
        }

        window.display();
    }

    return 0;
}
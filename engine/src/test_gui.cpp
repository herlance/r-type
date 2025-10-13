// #include "include/engine/Registry.hpp"
// #include "include/components/PositionComponent.hpp"
// #include "include/components/VelocityComponent.hpp"
// #include <SFML/Graphics.hpp>
// #include <memory>
// #include <cmath>

// class RenderComponent : public Component {
// public:
//     RenderComponent(sf::Shape* shape) : shape(shape) {}
//     ~RenderComponent() { delete shape; }
//     sf::Shape* shape;
// };

// class ProjectileComponent : public Component {
// public:
//     bool isEnemyProjectile;
//     ProjectileComponent(bool isEnemy = false) : isEnemyProjectile(isEnemy) {}
// };

// class InputSystem {
// public:
//     void update(float dt, Registry& registry, sf::RenderWindow& window) {
//         float speed = 300.0f; // pixels per second
        
//         for (Entity entity : registry.getAliveEntities()) {
//             auto pos = registry.getComponent<PositionComponent>(entity);
//             auto render = registry.getComponent<RenderComponent>(entity);
            
//             if (!pos || !render) continue;
            
//             // Vérifier si c'est le joueur (forme rectangulaire bleue)
//             auto* shape = dynamic_cast<sf::RectangleShape*>(render->shape);
//             if (!shape || shape->getFillColor() != sf::Color::Blue) continue;

//             if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
//                 pos->setX(pos->getX() - speed * dt);
//             if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
//                 pos->setX(pos->getX() + speed * dt);
//             if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
//                 pos->setY(pos->getY() - speed * dt);
//             if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
//                 pos->setY(pos->getY() + speed * dt);
            
//             // Tirer avec la barre d'espace
//             static float shootCooldown = 0.0f;
//             shootCooldown -= dt;
//             if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && shootCooldown <= 0.0f) {
//                 Entity projectile = registry.spawnEntity();
//                 auto projPos = std::make_shared<PositionComponent>(pos->getX() + 25, pos->getY());
//                 auto projVel = std::make_shared<VelocityComponent>(400, 0);
//                 auto proj = std::make_shared<ProjectileComponent>(false);
                
//                 sf::CircleShape* projShape = new sf::CircleShape(5.0f);
//                 projShape->setFillColor(sf::Color::Green);
//                 projShape->setOrigin(5.0f, 5.0f);
//                 auto projRender = std::make_shared<RenderComponent>(projShape);
                
//                 registry.addComponent(projectile, projPos);
//                 registry.addComponent(projectile, projVel);
//                 registry.addComponent(projectile, projRender);
//                 registry.addComponent(projectile, proj);
                
//                 shootCooldown = 0.25f; // Délai entre les tirs
//             }
//         }
//     }
// };

// class CollisionSystem {
// public:
//     void update(float dt, Registry& registry) {
//         std::vector<Entity> toDestroy;

//         for (Entity entity1 : registry.getAliveEntities()) {
//             auto pos1 = registry.getComponent<PositionComponent>(entity1);
//             auto render1 = registry.getComponent<RenderComponent>(entity1);
//             auto proj1 = registry.getComponent<ProjectileComponent>(entity1);
            
//             if (!pos1 || !render1) continue;

//             sf::FloatRect bounds1 = render1->shape->getGlobalBounds();
//             bounds1.left = pos1->getX() - bounds1.width/2;
//             bounds1.top = pos1->getY() - bounds1.height/2;

//             for (Entity entity2 : registry.getAliveEntities()) {
//                 if (entity1 == entity2) continue;

//                 auto pos2 = registry.getComponent<PositionComponent>(entity2);
//                 auto render2 = registry.getComponent<RenderComponent>(entity2);
//                 auto proj2 = registry.getComponent<ProjectileComponent>(entity2);
                
//                 if (!pos2 || !render2) continue;

//                 sf::FloatRect bounds2 = render2->shape->getGlobalBounds();
//                 bounds2.left = pos2->getX() - bounds2.width/2;
//                 bounds2.top = pos2->getY() - bounds2.height/2;

//                 if (bounds1.intersects(bounds2)) {
//                     // Si c'est un projectile qui touche une entité
//                     if (proj1 && !proj2) {
//                         auto* shape2 = render2->shape;
//                         auto* rect = dynamic_cast<sf::RectangleShape*>(shape2);
//                         if ((proj1->isEnemyProjectile && rect && rect->getFillColor() == sf::Color::Blue) ||
//                             (!proj1->isEnemyProjectile && rect && rect->getFillColor() == sf::Color::Red)) {
//                             toDestroy.push_back(entity1);
//                             toDestroy.push_back(entity2);
//                         }
//                     }
//                 }
//             }
//         }

//         // Détruire les entités en collision
//         for (Entity entity : toDestroy) {
//             registry.killEntity(entity);
//         }
//     }
// };

// class RenderSystem {
// public:
//     void update(float dt, Registry& registry, sf::RenderWindow& window) {
//         window.clear(sf::Color::Black);
        
//         for (Entity entity : registry.getAliveEntities()) {
//             auto pos = registry.getComponent<PositionComponent>(entity);
//             auto render = registry.getComponent<RenderComponent>(entity);
            
//             if (pos && render) {
//                 render->shape->setPosition(pos->getX(), pos->getY());
//                 window.draw(*render->shape);
//             }
//         }
        
//         window.display();
//     }
// };

// class AISystem {
// public:
//     void update(float dt, Registry& registry) {
//         for (Entity entity : registry.getAliveEntities()) {
//             auto pos = registry.getComponent<PositionComponent>(entity);
//             auto render = registry.getComponent<RenderComponent>(entity);
            
//             if (!pos || !render) continue;
            
//             // Vérifier si c'est un ennemi (forme triangulaire rouge)
//             auto* shape = dynamic_cast<sf::RectangleShape*>(render->shape);
//             if (!shape || shape->getFillColor() != sf::Color::Red) continue;

//             // Tir aléatoire
//             if (rand() % 100 < 2) { // 2% de chance de tirer à chaque frame
//                 Entity projectile = registry.spawnEntity();
//                 auto projPos = std::make_shared<PositionComponent>(pos->getX() - 25, pos->getY());
//                 auto projVel = std::make_shared<VelocityComponent>(-400, 0);
//                 auto proj = std::make_shared<ProjectileComponent>(true);
                
//                 sf::CircleShape* projShape = new sf::CircleShape(5.0f);
//                 projShape->setFillColor(sf::Color::Yellow);
//                 projShape->setOrigin(5.0f, 5.0f);
//                 auto projRender = std::make_shared<RenderComponent>(projShape);
                
//                 registry.addComponent(projectile, projPos);
//                 registry.addComponent(projectile, projVel);
//                 registry.addComponent(projectile, projRender);
//                 registry.addComponent(projectile, proj);
//             }

//             // Mouvement sinusoïdal
//             static float time = 0.0f;
//             time += dt;
//             pos->setX(pos->getX() - 100.0f * dt); // Déplacement vers la gauche
//             pos->setY(pos->getY() + std::sin(time * 2.0f) * 2.0f); // Mouvement sinusoïdal
//         }
//     }
// };

// class MovementSystem {
// public:
//     void update(float dt, Registry& registry) {
//         for (Entity entity : registry.getAliveEntities()) {
//             auto pos = registry.getComponent<PositionComponent>(entity);
//             auto vel = registry.getComponent<VelocityComponent>(entity);
//             auto proj = registry.getComponent<ProjectileComponent>(entity);
            
//             if (pos && vel) {
//                 pos->setX(pos->getX() + vel->getVx() * dt);
//                 pos->setY(pos->getY() + vel->getVy() * dt);
                
//                 // Si c'est un projectile, vérifier s'il est hors écran
//                 if (proj && (pos->getX() < -50 || pos->getX() > 850 || 
//                             pos->getY() < -50 || pos->getY() > 650)) {
//                     registry.killEntity(entity);
//                 }
//             }
//         }
//     }
// };

// Entity createPlayer(Registry& registry, float x, float y) {
//     Entity player = registry.spawnEntity();
    
//     auto pos = std::make_shared<PositionComponent>(x, y);
//     auto vel = std::make_shared<VelocityComponent>(0, 0);
    
//     sf::RectangleShape* shape = new sf::RectangleShape(sf::Vector2f(50, 50));
//     shape->setFillColor(sf::Color::Blue);
//     shape->setOrigin(25, 25);
//     auto render = std::make_shared<RenderComponent>(shape);
    
//     registry.addComponent(player, pos);
//     registry.addComponent(player, vel);
//     registry.addComponent(player, render);
    
//     return player;
// }

// Entity createEnemy(Registry& registry, float x, float y) {
//     Entity enemy = registry.spawnEntity();
    
//     auto pos = std::make_shared<PositionComponent>(x, y);
//     auto vel = std::make_shared<VelocityComponent>(-100, 0); // Se déplace vers la gauche
    
//     sf::RectangleShape* shape = new sf::RectangleShape(sf::Vector2f(40, 40));
//     shape->setFillColor(sf::Color::Red);
//     shape->setOrigin(20, 20);
//     auto render = std::make_shared<RenderComponent>(shape);
    
//     registry.addComponent(enemy, pos);
//     registry.addComponent(enemy, vel);
//     registry.addComponent(enemy, render);
    
//     return enemy;
// }

// int main() {
//     sf::RenderWindow window(sf::VideoMode(800, 600), "R-Type Test");
//     window.setFramerateLimit(60);
    
//     Registry registry;
//     registry.registerComponent<PositionComponent>();
//     registry.registerComponent<VelocityComponent>();
//     registry.registerComponent<RenderComponent>();
//     registry.registerComponent<ProjectileComponent>();
    
//     InputSystem inputSystem;
//     MovementSystem movementSystem;
//     AISystem aiSystem;
//     CollisionSystem collisionSystem;
//     RenderSystem renderSystem;
    
//     // Créer le joueur
//     createPlayer(registry, 100, 300);
    
//     // Créer quelques ennemis
//     for (int i = 0; i < 5; ++i) {
//         createEnemy(registry, 700 + i * 100, 100 + i * 100);
//     }
    
//     sf::Clock clock;
//     while (window.isOpen()) {
//         sf::Event event;
//         while (window.pollEvent(event)) {
//             if (event.type == sf::Event::Closed)
//                 window.close();
//         }
        
//         float dt = clock.restart().asSeconds();
        
//         // Update des systèmes
//         inputSystem.update(dt, registry, window);
//         movementSystem.update(dt, registry);
//         aiSystem.update(dt, registry);
//         collisionSystem.update(dt, registry);
//         renderSystem.update(dt, registry, window);
        
//         // Vérifier si tous les ennemis sont détruits
//         bool enemiesExist = false;
//         for (Entity entity : registry.getAliveEntities()) {
//             auto render = registry.getComponent<RenderComponent>(entity);
//             if (render && dynamic_cast<sf::RectangleShape*>(render->shape) && 
//                 render->shape->getFillColor() == sf::Color::Red) {
//                 enemiesExist = true;
//                 break;
//             }
//         }
        
//         // Recréer des ennemis si nécessaire
//         if (!enemiesExist) {
//             for (int i = 0; i < 5; ++i) {
//                 createEnemy(registry, 700 + i * 100, 100 + i * 100);
//             }
//         }
//     }
    
//     return 0;
// }
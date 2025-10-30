R-Type Client - Technical Documentation 

   Overview 

   The R-Type client is a graphical application built with SFML that communicates with a game server via UDP. It handles game display, user input, audio, and network synchronization. 

Architecture 

Main Components 

  1. GuiApp (Main Application) 

Entry point of the application that orchestrates all systems. 

Responsibilities: 

    Window, audio, and network initialization 
    Main game loop 
    Server snapshot reception and processing 
    Entity rendering (players, enemies, projectiles) 
    Game state management (running, game over, victory)
    
Key Attributes: 

.cpp 
     Windowwindow; // SFML window 
     AudioManager audio ; // Audio manager 
     InputManager input ; // Input manager 
    sf::UdpSocket socket; // UDP socket for communication 
   GameSnapshot currentSnapshot; // Game state received from server 
 
Main Methods: 
    GuiApp(width, height, title, port) : Initializes the application and connects to the server 
    run() : Main game loop (polling, update, render) 
    updateScoreAndLivesDisplay() : Updates score/lives display 
    renderVictoryScreen() : Displays victory screen 
    sendHello() : Sends HELLO message to server 

   2. Network (Network Communication) 

Manages initial connection with the server and HELLO message sending. 

  Responsibilities: 

    UDP connection establishment 
    Initial HELLO message sending 
    Server HELLO_ACK response verification 

  Methods: 

    Network(ip, port) : Creates socket and configures server address 
    sendCommand() : Sends HELLO message to server 
    handler() : Waits for HELLO_ACK confirmation (2s timeout) 

  Protocol: 

    Client → Server: HELLO (0x01) + HelloMsg 
    Server → Client: HELLO_ACK (0x02) 

   3. Window (Window Management) 

Encapsulates SFML window and handles system events. 

  Methods: 

    pollEvents() :  Processes events (close, ESC) 
    clear() : Clears screen to black 
    display() : Displays buffer 
    Handle() : Direct access to sf::RenderWindow 

   4. InputManager (Input Management) 

Captures keyboard inputs and converts them into game actions. 

Supported Actions: 

    LEFT (0x03) - Left arrow 
    RIGHT (0x04) - Right arrow 
    UP (0x06) - Up arrow 
    DOWN (0x07) - Down arrow 
    SHOOT (0x05) - Space bar 

Method: 

    poll() : Returns a vector of InputType for the current frame 

   5. AudioManager (Audio Management) 

    Manages sound effects and background music. 

  Features: 

    Sound buffer and music loading 
    Sound playback (with volume) 
    Music playback (loop, volume) 
    Master volume and mute 
    Automatic cleanup of finished sounds 

   Main Methods: 

    loadSoundBuffer(id, filepath) : Loads a sound effect 
    loadMusic(id, filepath) : Loads music 
    playSound(id, volume) : Plays a sound 
    playMusic(id, loop, volume) : Plays music 
    update() : Cleans up finished sounds 

   6. SnapshotParser (Server Data Parsing) 

    Deserializes network snapshots into game structures. 

GameSnapshot Structure: 

.cpp 
    struct GameSnapshot {  
    uint32_t tick;  
    uint64_t timestamp;  
    float scroll_position; 
    float scroll_position;  
    uint32_t current_wave; 
    int gameState; // 0=running, 1=game over, 2=victory  
    std::vector players;  
    std::vector enemies; 
    std::vector projectiles; 
    std::vector powerups;  
    std::unordered_map<int, int> playerScores;  
    std::unordered_map<int, int> playerLives ; 
    };

Method: 

    parse() - Converts raw data into GameSnapshot

   7. MapManager (Map Scrolling) 

    Manages automatic scrolling of the background map. 

Function: 

.cpp 
     void manageViewMap(sf::Sprite &sprite_bg, sf::Vector2f &map_pos, float speed, float dt, float minX = -14000.1f); 

    Moves the map to the left at constant speed 
    Limits scrolling to minX 

Communication Flow 

  1. Initial Connection 

    . Client creates UDP socket (random port) 
    . Client sends HELLO (0x01) to server 
    . Network::handler() waits for HELLO_ACK (timeout 2s) 
    . If HELLO_ACK received → connection established 

  2. Game Loop 

For each frame: 
    . Event polling (Window) 
    . Input capture (InputManager) 
    . Input serialization (dx, dy, shoot) 
    . Send INPUT to server (non-blocking) 
    . Receive SNAPSHOT from server (non-blocking) 
    . Snapshot parsing 
    . Display update 
    . Entity rendering 
    . Game state check 
     . Sleep 8ms (~120 FPS max) 

  3. Message Format 

INPUT (Client → Server): 

.cpp 
    struct InputMsg { 
        uint32_t playerId; 
        uint8_t shoot;  // 0 or 2 
        int8_t dx;      // -1, 0, 1 
        int8_t dy;      // -1, 0, 1 
    }; 

SNAPSHOT (Server → Client): 

.cpp 
   MessageType::SNAPSHOT (0x04) + SnapshotMsg 

Rendering 

Render Pipeline 

    . Clear (black) 
    . Draw map sprite (with offset mapPos) 
    . Draw players (absolute position, no offset) 
    . Draw enemies (position + mapPos offset) 
    . Draw projectiles (position + mapPos offset) 
    . Draw UI (score, lives) 
    . Draw victory screen (if gameState == 2) 
    . Display 

Game States 

gameState 

    0 (Running): Game in progress 
    1 (Game Over): Defeat → close window 
    2 (Victory): Victory → display victory screen then close 
   Victory Screen 

Displays: 

    Title "LEVEL COMPLETE!" (with pulsing animation) 
    Subtitle "Congratulations!" 
    Text "Preparing for the next level..." (after 2s, flashing) 
    Semi-transparent black overlay (alpha 150) 

Configuration and Resources 

Required Files 

    resources/ 
    ├── map.png           # Background map 
    ├── player.png        # Player sprite 
    ├── enemy.png         # Enemy sprite 
    ├── missile.png       # Projectile sprite 
    ├── font.ttf          # Font 
    └── sounds/ 
        └── sound.ogg     # Background music 

Error Handling 

Fatal Errors (exit 84) 

    Invalid arguments (usage: ./client <ip> <port>) 
    Invalid port 
    Network::handler() fails (no HELLO_ACK) 
    Uncaught exception 

Non-Fatal Errors (stderr logs) 

    Texture/sound loading failure → continue without the resource 
    Snapshot parsing error → ignore and continue 
    Input sending failure → log error and continue 
    Socket receive timeout → normal, continue 

Important Notes 

Synchronization 

    The client is "dumb" : it displays what the server sends 
    No client-side prediction 
    Positions are authoritative (server)

Cross-platform 

    Windows and Linux support 
    Winsock2 management for Windows

Compilation 

Requirements: 

    SFML 2.5+ 
    C++17 Compiler 
    System libraries (winsock2 on Windows) 

Execution 

    ./r-type_client <server_ip> <server_port> 

Controls 

    Arrow keys : Movement 
    Space : Shoot 
    ESC : Exit 
    Dependencies 

External 

    SFML (Graphics, Window, System, Network, Audio) 
    System socket libraries 

Internal (engine) 

    serialisation.hpp - Message serialization/deserialization 
    ECS Components (VelocityComponent, MovementSystem) - Imported but currently unused 
 
/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.hpp - Fichier temporaire pour compilation sans engine
*/

#ifndef FA5A128E_C3C4_4D2F_A67C_F1A856D08DE1
#define FA5A128E_C3C4_4D2F_A67C_F1A856D08DE1

#include <cstdint>

/**
 * @class Server
 * @brief Temporary stub for the engine's UDP server while integrating standalone components.
 *
 * The definitive implementation resides in the shared engine. This lightweight surrogate keeps
 * the server codebase building in isolation, enabling progressive integration of gameplay logic
 * before wiring the actual networking layer.
 */
class Server {
    public:
        /**
         * @brief Construct the stub server with the desired listening port.
         *
         * @param port Port number the real server would bind to.
         */
        Server(int port) : _port(port) {}
        ~Server() = default;

        /**
         * @brief Placeholder run loop. No-op in the stub version.
         */
        void run() {
            // Placeholder pour la compilation
        }

    private:
        int _port; ///< Cached port value for parity with the real implementation.
};


#endif /* FA5A128E_C3C4_4D2F_A67C_F1A856D08DE1 */

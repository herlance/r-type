/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Error.hpp - Custom exception class for R-Type server error handling
** 
** This file defines a custom Error exception class that extends std::exception.
** It provides a standardized way to handle and propagate error messages
** throughout the R-Type server application.
*/

#pragma once
#ifndef _ERROR_HPP_
#define _ERROR_HPP_
#include <exception>
#include <stdexcept>
#include <string>

/**
 * @class Error
 * @brief Custom exception class for R-Type server error handling
 * 
 * The Error class extends std::exception to provide a custom exception type
 * specifically designed for the R-Type server. It allows for meaningful error
 * messages to be passed and retrieved when exceptions occur.
 * 
 * Key features:
 * - Inherits from std::exception for standard exception handling
 * - Stores custom error messages as strings
 * - Provides thread-safe what() method with noexcept guarantee
 * - Follows RAII principles with proper destructor
 * 
 * Usage examples:
 * @code
 * throw Error("Network connection failed");
 * throw Error("Invalid player ID: " + std::to_string(playerId));
 * @endcode
 */
class Error : public std::exception
{
private:
    /**
     * @brief Error message storage
     * 
     * Stores the descriptive error message that will be returned by what().
     * This message should provide clear information about what went wrong
     * and potentially how to resolve the issue.
     */
    std::string message;

public:
    /**
     * @brief Construct a new Error object
     * 
     * Creates an Error exception with the specified error message.
     * If no message is provided, defaults to "Error".
     * 
     * @param error The descriptive error message explaining what went wrong
     * 
     * Example usage:
     * @code
     * Error networkError("Failed to bind to port 12347");
     * Error genericError(); // Uses default "Error" message
     * @endcode
     */
    Error(std::string const& error = "Error") {
        message = error;
    }

    /**
     * @brief Get the error message
     * 
     * Returns a C-style string containing the error message.
     * This method overrides std::exception::what() and is guaranteed
     * not to throw exceptions (noexcept).
     * 
     * @return const char* Pointer to null-terminated error message string
     * 
     * @note The returned pointer remains valid for the lifetime of the Error object
     * @note This method is thread-safe and noexcept
     */
    virtual const char *what() const throw() {
        return message.c_str();
    }
    
    /**
     * @brief Virtual destructor
     * 
     * Ensures proper cleanup when Error objects are destroyed through
     * base class pointers. Marked as noexcept to guarantee no exceptions
     * are thrown during destruction.
     * 
     * @note Virtual destructor is essential for proper polymorphic behavior
     * @note noexcept guarantee prevents termination during stack unwinding
     */
    virtual ~Error() throw() {};
};

#endif // _ERROR_HPP_
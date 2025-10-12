/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Error.hpp
*/

#pragma once
#ifndef _ERROR_HPP_
#define _ERROR_HPP_
#include <exception>
#include <stdexcept>
#include <string>

class Error : public std::exception
{
private:
    std::string message;
public:
    Error(std::string const& error = "Error") {
        message = error;
    }

    virtual const char *what() const throw() {
        return message.c_str();
    }
    
    virtual ~Error() throw() {};
};

#endif
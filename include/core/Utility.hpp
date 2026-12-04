#ifndef UTILITY_HPP
#define UTILITY_HPP

#include <string>

bool hasWhitespace(const std::string& str);
bool trailingWhitespace(const std::string& str);
bool leadingWhitespace(const std::string& str);
std::string trimWhitespace(const std::string& str);

#endif // !UTILITY_HPP

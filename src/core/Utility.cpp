#include <algorithm>
#include <string>

#include "core/Utility.hpp"

bool hasWhitespace(const std::string& str)
{
  return std::any_of(str.begin(), str.end(),
                     [](unsigned char c)
                     { return std::isspace(c); });
}

bool trailingWhitespace(const std::string& str)
{
  return std::isspace((unsigned char)str[str.length() - 1]);
}

bool leadingWhitespace(const std::string& str)
{
  return std::isspace((unsigned char)str[0]);
}

std::string trimWhitespace(const std::string& str)
{
  constexpr const char* whitespace = " \t\n\r\v\f";

  auto first = str.find_first_not_of(whitespace);
  if (first == std::string::npos) // empty or all whitespace
    return "";

  auto last = str.find_last_not_of(whitespace);
  return str.substr(first, last - first + 1);
}

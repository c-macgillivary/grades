#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstdlib>
#include <filesystem>

namespace Config
{
inline const std::filesystem::path DATA_DIR = []() -> std::filesystem::path
{
  auto gradesDir = std::getenv("GRADES_DATA_HOME");
  auto xdgDataHome = std::getenv("XDG_DATA_HOME");
  auto home = std::getenv("HOME");

  if (gradesDir)
    return std::filesystem::path(gradesDir);
  if (xdgDataHome)
    return std::filesystem::path(xdgDataHome) / "grades";
  return std::filesystem::path(home) / ".local/share/grades";
}();
inline const std::filesystem::path DATA_FILE = DATA_DIR / "courses.json";
} // namespace Config

#endif

#include <fstream>
#include <nlohmann/json.hpp>

#include "core/Assessment.hpp"
#include "core/Calculate.hpp"
#include "core/Config.hpp"
#include "core/Error.hpp"
#include "core/Manager.hpp"

Result<void> Manager::createCourse(const std::string& code)
{
  return addCourse(code, Course());
}

Result<void> Manager::addCourse(const std::string& code, const Course& course)
{
  if (not Course::isValidCode(code))
    return fail(ErrorCode::InvalidCourseCode, "\"" + code + "\"");

  if (_courses.contains(code))
    return fail(ErrorCode::CourseAlreadyExists, code);

  _courses.emplace(code, course);
  return {};
}

Result<void> Manager::removeCourse(const std::string& code)
{
  if (not _courses.contains(code))
    return fail(ErrorCode::CourseNotFound, code);

  _courses.erase(code);

  return {};
}

Result<void> Manager::addAssessment(const std::string& code, const std::string& name, const WeightOrCategory& weightOrCategory, const OptionalGrade& grade)
{
  if (not _courses.contains(code))
    return fail(ErrorCode::CourseNotFound, code);

  return _courses.at(code).addAssessment(name, Assessment(grade, weightOrCategory));
}

Result<void> Manager::removeAssessment(const std::string& code, const std::string& name)
{
  if (not _courses.contains(code))
    return fail(ErrorCode::CourseNotFound, code);

  return _courses.at(code).removeAssessment(name);
}

Result<OptionalGrade> Manager::updateGrade(const std::string& code, const std::string& name, const Grade& grade)
{
  if (not _courses.contains(code))
    return fail(ErrorCode::CourseNotFound, code);

  return _courses.at(code).updateGrade(name, grade);
}

Result<OptionalGrade> Manager::getGrade(const std::string& code, const std::string& name) const
{
  if (not _courses.contains(code))
    return fail(ErrorCode::CourseNotFound, code);

  return _courses.at(code).getGrade(name);
}

Result<OptionalGrade> Manager::getCurrentGrade(const std::string& code) const
{
  if (not _courses.contains(code))
    return fail(ErrorCode::CourseNotFound, code);

  return Calculate::currentGrade(_courses.at(code));
}

Result<void> Manager::addCategory(const std::string& code, const std::string& name, const Weight& weight)
{
  if (not _courses.contains(code))
    return fail(ErrorCode::CourseNotFound, code);

  return _courses.at(code).addCategory(name, CategoryRule(weight));
}

Result<void> Manager::removeCategory(const std::string& code, const std::string& name, bool force)
{
  if (not _courses.contains(code))
    return fail(ErrorCode::CourseNotFound, code);

  return _courses.at(code).removeCategory(name, force);
}

std::string Manager::dump() const
{
  nlohmann::json data = _courses;
  return data.dump(4);
}

void Manager::clean()
{
  std::filesystem::remove(Config::DATA_FILE);
  _clean = true;
}

Result<void> Manager::save() const
{
  if (_clean) // Do not save if the user just cleaned the data
    return {};

  std::filesystem::create_directories(Config::DATA_DIR);
  std::ofstream file(Config::DATA_FILE);
  nlohmann::json data = _courses;

  if (!file.is_open())
    return fail(ErrorCode::CouldNotSaveDataToFile, Config::DATA_FILE.string());

  file << data.dump(4);

  return {};
}

Result<void> Manager::load()
{
  std::ifstream file(Config::DATA_FILE);

  if (!file.is_open())
    return {};

  nlohmann::json data;
  file >> data;

  for (const auto& [code, courseJson] : data.items())
  {
    auto course = courseFromJson(courseJson);

    if (!course)
      return fail(course.error());

    auto result = addCourse(code, *course);

    if (!result)
      return fail(result.error());
  }

  return {};
}

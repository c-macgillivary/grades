#include "core/Course.hpp"
#include "core/Error.hpp"
#include "core/Grade.hpp"
#include "core/Utility.hpp"

Course::Course(const std::string& code) :
  _code(code)
{
}

bool Course::isValidCode(const std::string& code)
{
  return not code.empty() and not hasWhitespace(code);
}

Result<OptionalGrade> Course::getGrade(const std::string& name) const
{
  if (!_assessments.contains(name))
    return fail(ErrorCode::AssessmentNotFound, name);

  return _assessments.at(name).getGrade();
}

Result<OptionalGrade> Course::updateGrade(const std::string& name, const Grade& grade)
{
  if (not _assessments.contains(name))
    return fail(ErrorCode::AssessmentNotFound, name);

  return _assessments.at(name).setGrade(grade);
}

Result<void> Course::addAssessment(const Assessment& a)
{
  const std::string& name = a.getName();
  if (not Assessment::isValidName(name))
    return fail(ErrorCode::InvalidAssessmentName, "\"" + name + "\"");

  if (_assessments.contains(name))
    return fail(ErrorCode::AssessmentAlreadyExists, name);

  auto category = a.getCategory();
  if (category and not _categories.contains(*category))
    return fail(ErrorCode::CategoryNotFound, *category);

  _assessments.emplace(name, a);
  return {};
}

Result<void> Course::removeAssessment(const std::string& name)
{
  if (not _assessments.contains(name))
    return fail(ErrorCode::AssessmentNotFound, name);

  _assessments.erase(name);

  return {};
}

Result<void> Course::addCategory(const std::string& name, const CategoryRule& category)
{
  if (not CategoryRule::isValidName(name))
    return fail(ErrorCode::InvalidCategoryName, "\"" + name + "\"");

  if (_categories.contains(name))
    return fail(ErrorCode::CategoryAlreadyExists, name);

  _categories.emplace(name, category);
  return {};
}

void to_json(nlohmann::json& j, const Course& c)
{
  j = {
    { "code", c._code },
    { "assessments", c._assessments },
    { "categories", c._categories }
  };
}

Result<Course> courseFromJson(const nlohmann::json& j)
{
  Course course(j.at("code").get<std::string>());

  if (j.contains("categories"))
  {
    for (const auto& [name, categoryJson] : j.at("categories").items())
    {
      auto category = categoryRuleFromJson(categoryJson);

      if (!category)
        return fail(category.error());

      auto result = course.addCategory(name, *category);

      if (!result)
        return fail(result.error());
    }
  }

  for (const auto& [name, assessmentJson] : j.at("assessments").items())
  {
    auto assessment = assessmentFromJson(assessmentJson);

    if (!assessment)
      return fail(assessment.error());

    auto result = course.addAssessment(*assessment);

    if (!result)
      return fail(result.error());
  }

  return course;
}

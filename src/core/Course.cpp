#include <cassert>

#include "core/Course.hpp"
#include "core/Error.hpp"
#include "core/Grade.hpp"
#include "core/Utility.hpp"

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

Result<void> Course::addAssessment(const std::string& name, const Assessment& a)
{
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

Result<void> Course::removeCategory(const std::string& name, bool force)
{
  if (not _categories.contains(name))
    return fail(ErrorCode::CategoryNotFound, name);

  auto assessments = assessmentsInCategory(name);

  if (not assessments.empty() and not force)
    return fail(ErrorCode::CategoryNotEmpty, name);

  _categories.erase(name);

  for (const std::string& aName : assessments)
    _assessments.erase(aName);

  return {};
}

Weight Course::effectiveWeight(const std::string& name) const
{
  assert(_assessments.contains(name));
  const Assessment& a = _assessments.at(name);

  if (a.isInCategory())
  {
    std::string category = *(a.getCategory());
    int split = assessmentsInCategory(category).size();

    // Must be at least one assessment in the category
    assert(split > 0);

    Weight catWeight = _categories.at(category).weight;
    double part = catWeight.numerator() / split;
    double total = catWeight.denominator();

    return *(Weight::create(part, total));
  }

  return *(a.getOwnWeight());
}

std::vector<std::string> Course::assessmentsInCategory(const std::string& category) const
{
  std::vector<std::string> inCategory;
  for (const auto& [name, assessment] : _assessments)
    if (assessment.getCategory() == category)
      inCategory.push_back(name);

  return inCategory;
}

void to_json(nlohmann::json& j, const Course& c)
{
  j = {
    { "assessments", c._assessments },
    { "categories", c._categories }
  };
}

Result<Course> courseFromJson(const nlohmann::json& j)
{
  Course course;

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

    auto result = course.addAssessment(name, *assessment);

    if (!result)
      return fail(result.error());
  }

  return course;
}

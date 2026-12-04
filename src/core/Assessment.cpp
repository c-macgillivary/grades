#include "core/Assessment.hpp"
#include "core/Grade.hpp"
#include "core/Utility.hpp"
#include <optional>

Assessment::Assessment(const std::string& name, const OptionalGrade& grade, const Weight& weight) :
  _name(name),
  _grade(grade),
  _weightOrCategory(weight)
{
}

Assessment::Assessment(const std::string& name, const OptionalGrade& grade, const std::string& category) :
  _name(name),
  _grade(grade),
  _weightOrCategory(category)
{
}

std::optional<Weight> Assessment::getOwnWeight() const
{
  if (auto weight = std::get_if<Weight>(&_weightOrCategory))
    return *weight;
  return std::nullopt;
}

std::optional<std::string> Assessment::getCategory() const
{
  if (auto str = std::get_if<std::string>(&_weightOrCategory))
    return *str;
  return std::nullopt;
}

bool Assessment::isValidName(const std::string& name)
{
  return not name.empty() and not trailingWhitespace(name) and not leadingWhitespace(name);
}

OptionalGrade Assessment::setGrade(const Grade& grade)
{
  OptionalGrade og = _grade;
  _grade = grade;
  return og;
}

void to_json(nlohmann::json& j, const Assessment& a)
{
  j = {
    { "name", a._name },
    { "grade", a._grade },
  };

  if (auto category = a.getCategory())
    j["category"] = *category;
  else
    j["weight"] = *(a.getOwnWeight());
}

Result<Assessment> assessmentFromJson(const nlohmann::json& j)
{
  std::string name = j.at("name").get<std::string>();
  OptionalGrade grade = std::nullopt;

  if (!j.at("grade").is_null())
  {
    auto result = gradeFromJson(j.at("grade"));

    if (!result)
      return fail(result.error());

    grade = *result;
  }

  bool hasWeight = j.contains("weight");
  bool hasCategory = j.contains("category");

  if (hasWeight and hasCategory)
    return fail(ErrorCode::InvalidAssessmentInJSON, name);

  if (hasWeight)
  {
    auto weight = weightFromJson(j.at("weight"));

    if (!weight)
      return fail(weight.error());

    return Assessment(name, grade, *weight);
  }
  else if (hasCategory)
  {
    return Assessment(name, grade, j.at("category").get<std::string>());
  }
  else
  {
    return fail(ErrorCode::InvalidAssessmentInJSON, "\"" + name + "\"");
  }
}

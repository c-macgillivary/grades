#ifndef ASSESSMENT_HPP
#define ASSESSMENT_HPP

#include <nlohmann/json.hpp>
#include <string>
#include <variant>

#include "core/Grade.hpp"
#include "core/Weight.hpp"

using WeightOrCategory = std::variant<Weight, std::string>;

class Assessment
{
private:
  OptionalGrade _grade;
  // Either the absolute weight of the assessment, or the name of the category it's in
  // Categories split their weight equally among assessments in them
  WeightOrCategory _weightOrCategory;

public:
  Assessment(const OptionalGrade& grade, const WeightOrCategory& weightOrCategory);

  static bool isValidName(const std::string& name);

  bool isInCategory() const
  {
    return std::holds_alternative<std::string>(_weightOrCategory);
  }

  const OptionalGrade& getGrade() const
  {
    return _grade;
  }

  std::optional<Weight> getOwnWeight() const;
  std::optional<std::string> getCategory() const;

  // Returns the previous value of the grade
  OptionalGrade setGrade(const Grade& grade);

  friend void to_json(nlohmann::json& j, const Assessment& a);
};

Result<Assessment> assessmentFromJson(const nlohmann::json& j);

#endif // !ASSESSMENT_HPP

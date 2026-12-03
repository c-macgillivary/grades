#ifndef ASSESSMENT_HPP
#define ASSESSMENT_HPP

#include <nlohmann/json.hpp>
#include <string>
#include <variant>

#include "core/Grade.hpp"
#include "core/Weight.hpp"

class Assessment
{
private:
  std::string _name = "";
  OptionalGrade _grade;
  // Either the absolute weight of the assessment, or the name of the category it's in
  // Categories split their weight equally among assessments in them
  std::variant<Weight, std::string> _weightOrCategory;

public:
  Assessment(const std::string& name, const OptionalGrade& grade, const Weight& weight);
  Assessment(const std::string& name, const OptionalGrade& grade, const std::string& category);

  static bool isValidName(const std::string& code);

  bool isInCategory() const
  {
    return std::holds_alternative<std::string>(_weightOrCategory);
  }

  const std::string& getName() const
  {
    return _name;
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

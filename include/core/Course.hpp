#ifndef COURSE_HPP
#define COURSE_HPP

#include "core/Assessment.hpp"
#include "core/CategoryRule.hpp"
#include "core/Error.hpp"
#include "core/Grade.hpp"

class Course
{
private:
  std::unordered_map<std::string, Assessment> _assessments;
  std::unordered_map<std::string, CategoryRule> _categories;

public:
  Course() = default;

  static bool isValidCode(const std::string& code);

  const std::unordered_map<std::string, Assessment>& getRawAssessments() const
  {
    return _assessments;
  }

  Result<OptionalGrade> getGrade(const std::string& name) const;
  Result<OptionalGrade> updateGrade(const std::string& name, const Grade& grade);

  Result<void> addAssessment(const std::string& name, const Assessment& a);
  Result<void> removeAssessment(const std::string& name);

  Result<void> addCategory(const std::string& name, const CategoryRule& category);
  Result<void> removeCategory(const std::string& name, bool force = false);

  Weight effectiveWeight(const std::string& name) const;

private:
  std::vector<std::string> assessmentsInCategory(const std::string& category) const;

public:
  friend void to_json(nlohmann::json& j, const Course& c);
};

Result<Course> courseFromJson(const nlohmann::json& j);

#endif // !COURSE_HPP

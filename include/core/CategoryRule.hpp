#ifndef CATEGORY_RULE_HPP
#define CATEGORY_RULE_HPP

#include "core/Error.hpp"
#include "core/Weight.hpp"

struct CategoryRule
{
  Weight weight;

  static bool isValidName(const std::string& name);
};

void to_json(nlohmann::json& j, const CategoryRule& r);
Result<CategoryRule> categoryRuleFromJson(const nlohmann::json& j);

#endif // !CATEGORY_RULE_HPP

#include "core/CategoryRule.hpp"
#include "core/Utility.hpp"

bool CategoryRule::isValidName(const std::string& name)
{
  return not name.empty() and not trailingWhitespace(name) and not leadingWhitespace(name);
}

void to_json(nlohmann::json& j, const CategoryRule& r)
{
  j = {
    { "weight", r.weight }
  };
}

Result<CategoryRule> categoryRuleFromJson(const nlohmann::json& j)
{
  auto weight = weightFromJson(j.at("weight"));

  if (!weight)
    return fail(weight.error());

  return CategoryRule{ *weight };
}

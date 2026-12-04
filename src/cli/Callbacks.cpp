#include <iostream>
#include <optional>
#include <string>
#include <utility>

#include "cli/ErrorHandling.hpp"
#include "core/Error.hpp"
#include "core/Grade.hpp"
#include "core/Manager.hpp"

std::pair<double, double> parseInput(const std::string& input)
{
  try
  {
    size_t slashPos = input.find("/");
    size_t percentPos = input.find("%");
    size_t numParsed = 0;
    size_t denomParsed = 0;
    std::string numStr = input.substr(0, slashPos);
    std::string denomStr = "";

    double num = std::stod(numStr, &numParsed);
    double denom = 100;

    // Read the denominator if input is in fraction form
    if (slashPos != std::string::npos)
    {
      denomStr = input.substr(slashPos + 1);
      denom = std::stod(denomStr, &denomParsed);
    }

    bool invalidPercent = percentPos != std::string::npos and percentPos != input.size() - 1;
    bool invalidNum = numParsed != (numStr.size() - (size_t)(percentPos != std::string::npos));
    bool invalidDenom = denomParsed != denomStr.size();

    // Validate input is in proper numeric form
    if (invalidPercent or invalidNum or invalidDenom)
    {
      std::cerr << "Error: Invalid input \"" << input << "\"" << std::endl;
      exit(1);
    }

    // Validate input values
    if (num < 0)
    {
      std::cerr << "Error: Input must be a non-negative value." << std::endl;
      exit(1);
    }
    if (denom <= 0)
    {
      std::cerr << "Error: Denominator must be positive." << std::endl;
      exit(1);
    }

    return { num, denom };
  }
  // Catch any errors thrown by std::stod
  catch (const std::exception&)
  {
    std::cerr << "Error: Invalid input \"" << input << "\"\n";
    exit(1);
  }
}

std::string gradeToPercent(const Grade& grade, bool exact = false)
{
  double percent = grade.ratio() * 100;
  if (not exact)
    percent = round(percent);
  return std::format("{}", percent) + "%";
}

std::string gradeToScore(const Grade& grade)
{
  auto [part, total] = grade.pair();
  return std::format("{}/{}", part, total);
}

void addCourseCallback(Manager& manager, const std::string& code)
{
  if (not Course::isValidCode(code))
  {
    std::cerr << "Could not add course \"" << code << "\"" << std::endl;
    printErrorMessage({ ErrorCode::InvalidCourseCode, "\"" + code + "\"" });
    exit(1);
  }

  auto result = manager.createCourse(code);
  if (result)
    std::cout << "Successfully added course " << code << std::endl;
  else
  {
    std::cerr << "Could not add course " << code << std::endl;
    printErrorMessage(result.error());
    exit(1);
  }
}

void removeCourseCallback(Manager& manager, const std::string& code)
{
  auto result = manager.removeCourse(code);
  if (result)
    std::cout << "Successfully removed course " << code << std::endl;
  else
  {
    std::cerr << "Could not remove course " << code << std::endl;
    printErrorMessage(result.error());
    exit(1);
  }
}

void listCoursesCallback(Manager& manager)
{
  auto courses = manager.getCourses();
  if (courses.empty())
    std::cout << "There are no courses saved.\nAdd one with \"grades course add <course_name>\"" << std::endl;
  else
    for (auto& [code, c] : courses)
      std::cout << code << std::endl;
}

void addAssessmentCallback(Manager& manager,
                           const std::string& code,
                           const std::string& name,
                           const std::string& weightOrCategoryInput,
                           const std::optional<std::string>& gradeInput,
                           bool category)
{
  if (not Assessment::isValidName(name))
  {
    std::cerr << "Could not add assessment \"" << name << "\"" << std::endl;
    printErrorMessage({ ErrorCode::InvalidAssessmentName, "\"" + name + "\"" });
    exit(1);
  }

  Result<Weight> weight = Weight::create(0, 1);

  if (not category)
  {
    weight = Weight::create(parseInput(weightOrCategoryInput));

    if (!weight)
    {
      std::cerr << "Could not add assessment " << name << std::endl;
      printErrorMessage(weight.error());
      exit(1);
    }
  }

  OptionalGrade grade = std::nullopt;

  if (gradeInput) // if the user inputted a grade
  {
    auto gradeResult = Grade::create(parseInput(*gradeInput));

    if (!gradeResult)
    {
      std::cerr << "Could not add assessment " << name << std::endl;
      printErrorMessage(gradeResult.error());
      exit(1);
    }

    grade = *gradeResult;
  }

  Result<void> result;
  if (category)
    result = manager.addAssessment(code, name, weightOrCategoryInput, grade);
  else
    result = manager.addAssessment(code, name, *weight, grade);

  if (result)
    std::cout << "Successfully added assessment " << name << " to " << code << std::endl;
  else
  {
    std::cerr << "Could not add assessment " << name << " to " << code << std::endl;
    printErrorMessage(result.error());
    exit(1);
  }
}

void removeAssessmentCallback(Manager& manager, const std::string& code, const std::string& name)
{
  auto result = manager.removeAssessment(code, name);
  if (result)
    std::cout << "Successfully removed assessment " << name << " from " << code << std::endl;
  else
  {
    std::cerr << "Could not remove assessment " << name << " from " << code << std::endl;
    printErrorMessage(result.error());
    exit(1);
  }
}

void updateGradeCallback(Manager& manager, const std::string& code, const std::string& name, const std::string& gradeInput)
{
  auto grade = Grade::create(parseInput(gradeInput));

  if (!grade)
  {
    std::cerr << "Could not update grade for " << name << std::endl;
    printErrorMessage(grade.error());
    exit(1);
  }

  auto oldGrade = manager.updateGrade(code, name, *grade);
  if (!oldGrade)
  {
    std::cerr << "Could not update grade for " << name << " in " << code << std::endl;
    printErrorMessage(oldGrade.error());
    exit(1);
  }

  if (*oldGrade == std::nullopt)
    std::cout << "Added grade " << gradeToPercent(*grade) << " to assessment " << name << " in " << code << std::endl;
  else
    std::cout << "Grade for " << name << " in " << code << " updated from " << gradeToPercent(**oldGrade) << " to " << gradeToPercent(*grade) << std::endl;
}

void showGradeCallback(Manager& manager, bool showScore, bool showExact, const std::string& code, const std::string& name)
{
  if (name == "") // If no assessment name was given, show the grade in the given course
  {
    auto result = manager.getCurrentGrade(code);
    if (!result)
    {
      std::cerr << "Could not show current grade in " << code << std::endl;
      printErrorMessage(result.error());
      exit(1);
    }

    if (*result == std::nullopt)
    {
      std::cout << "Cannot calculate grade. No weighted marks have been entered for " << code << std::endl;
      return;
    }

    std::string grade;

    if (showScore)
      grade = gradeToScore(**result);
    else
      grade = gradeToPercent(**result, showExact);

    std::cout << "Current grade in " << code << " is " << grade << std::endl;
  }
  else
  {
    auto gradeResult = manager.getGrade(code, name);

    if (!gradeResult)
    {
      std::cerr << "Could not show grade" << std::endl;
      printErrorMessage(gradeResult.error());
      exit(1);
    }

    if (*gradeResult == std::nullopt)
    {
      std::cout << "Assessment " << name << " in " << code << " has not been completed" << std::endl;
      return;
    }

    std::string grade;

    if (showScore)
      grade = gradeToScore(**gradeResult);
    else
      grade = gradeToPercent(**gradeResult);

    std::cout << "Grade for " << name << " in " << code << " is " << grade << std::endl;
  }
}

void addCategoryCallback(Manager& manager, const std::string& code, const std::string& name, const std::string& weightInput)
{
  if (not CategoryRule::isValidName(name))
  {
    std::cerr << "Could not add category \"" << name << "\"" << std::endl;
    printErrorMessage({ ErrorCode::InvalidCategoryName, "\"" + name + "\"" });
    exit(1);
  }

  auto weight = Weight::create(parseInput(weightInput));

  if (!weight)
  {
    std::cerr << "Could not add category " << name << std::endl;
    printErrorMessage(weight.error());
    exit(1);
  }

  auto result = manager.addCategory(code, name, *weight);
  if (!result)
  {
    std::cerr << "Could not add category " << name << std::endl;
    printErrorMessage(result.error());
    exit(1);
  }
  else
    std::cout << "Successfully added category " << name << " to " << code << std::endl;
}

void removeCategoryCallback(Manager& manager, const std::string& code, const std::string& name, bool force)
{
  auto result = manager.removeCategory(code, name, force);
  if (!result)
  {
    std::cerr << "Could not remove category " << name << std::endl;
    printErrorMessage(result.error());
    exit(1);
  }
  else
    std::cout << "Successfully removed category " << name << std::endl;
}

void dumpCallback(Manager& manager)
{
  std::cout << manager.dump() << '\n';
}

void cleanCallback(Manager& manager)
{
  std::cout << "This will delete ALL stored data. Are you sure? Type \"clean\" to confirm: ";
  std::string input = "";
  std::getline(std::cin, input);
  if (input == "clean")
  {
    manager.clean();
    std::cout << "Successfully deleted ALL stored data at " << manager.getPath() << std::endl;
  }
}

#include <iostream>

#include "cli/Callbacks.hpp"
#include "cli/Commands.hpp"
#include "core/Utility.hpp"

void registerCourseCommands(CLI::App& app, Manager& manager)
{
  // course subcommand
  auto course_cmd = app.add_subcommand("course", "Manage courses");
  course_cmd->alias("c");
  course_cmd->require_subcommand(1);

  // course add subcommand
  auto course_add = course_cmd->add_subcommand("add", "Add courses");
  course_add->alias("a");
  static std::string code = "";
  course_add->add_option("<course_code>", code, "Code of the course to be added")->required()->transform(trimWhitespace);
  course_add->callback([&]()
                       { addCourseCallback(manager, code); });

  // course remove subcommand
  auto course_remove = course_cmd->add_subcommand("remove", "Remove courses");
  course_remove->alias("r");
  course_remove->add_option("<course_code>", code, "Code of the course to be removed")->required()->transform(trimWhitespace);
  course_remove->callback([&]()
                          { removeCourseCallback(manager, code); });

  // course list subcommand
  auto course_list = course_cmd->add_subcommand("list", "List courses");
  course_list->alias("l");
  course_list->callback([&]()
                        { listCoursesCallback(manager); });
}

void registerAssessmentCommands(CLI::App& app, Manager& manager)
{
  // assessment subcommand
  auto assessments_cmd = app.add_subcommand("assessment", "Manage assessments");
  assessments_cmd->alias("a");
  assessments_cmd->require_subcommand(1);

  // assessment add subcommand
  auto assessments_add = assessments_cmd->add_subcommand("add", "Add assessments");
  static std::string code = "";
  static std::string name = "";
  static std::string weight = "";
  static std::string grade = "";
  static std::string categoryName = "";

  assessments_add->alias("a");
  assessments_add->add_option("<course_code>", code, "Code of the course with the assessment")->required()->transform(trimWhitespace);
  assessments_add->add_option("<assessment_name>", name, "Name of the assessment to be added")->required()->transform(trimWhitespace);
  auto a_a_grade = assessments_add->add_option("grade", grade, "Grade achieved, either as a percentage (83.7) or points (25.5/30)");
  auto weightOrCategory = assessments_add->add_option_group("weight or category");
  weightOrCategory->add_option("-w,--weight", weight, "Weight of the assessment towards the final grade\nInput either as a percentage of final grade (83.7) or points (25.5/30)")->transform(trimWhitespace);
  auto a_a_category = weightOrCategory->add_option("-c,--category", categoryName, "Category to add the assessment to, instead of giving it its own weight")->transform(trimWhitespace);
  weightOrCategory->require_option(1);
  assessments_add->callback([&, a_a_grade, a_a_category]()
      {
        std::optional<std::string> gradeInput;
        if (a_a_grade->count() > 0)
          gradeInput = grade;
        if (a_a_category->count() > 0)
          addAssessmentCallback(manager, code, name, categoryName, gradeInput, true);
        else
          addAssessmentCallback(manager, code, name, weight, gradeInput);
      });

  // assessment remove subcommand
  auto assessments_remove = assessments_cmd->add_subcommand("remove", "Remove assessments");
  assessments_remove->alias("r");
  assessments_remove->add_option("<course_code>", code, "Code of the course with the assessment")->required()->transform(trimWhitespace);
  assessments_remove->add_option("<assessment_name>", name, "Name of the assessment to be removed")->required()->transform(trimWhitespace);
  assessments_remove->callback([&]()
                               { removeAssessmentCallback(manager, code, name); });
}

void registerGradeCommands(CLI::App& app, Manager& manager)
{
  // grade subcommand
  auto grade_cmd = app.add_subcommand("grade", "Manage grades");
  grade_cmd->alias("g");
  grade_cmd->require_subcommand(1);

  // grade update subcommand
  auto grade_update = grade_cmd->add_subcommand("update", "Update grades");
  static std::string code = "";
  static std::string name = "";
  static std::string grade = "";

  grade_update->alias("u");
  grade_update->add_option("<course_code>", code, "The course which has the grade to be updated")->required()->transform(trimWhitespace);
  grade_update->add_option("<assessment_name>", name, "The assessment's grade to be updated")->required()->transform(trimWhitespace);
  grade_update->add_option("<new_grade>", grade, "The new grade on the assessment")->required()->transform(trimWhitespace);
  grade_update->callback([&]()
                         { updateGradeCallback(manager, code, name, grade); });

  // grade show subcommand
  auto grade_show = grade_cmd->add_subcommand("show", "Show course/assessment grades");
  static bool showScore = false;
  static bool showExact = false;

  grade_show->alias("s");
  grade_show->add_flag("-s,--score", showScore, "Show assessment grade as a score out of X points");
  grade_show->get_formatter()->column_width(35);
  grade_show->add_option("<course_code>", code, "The course the grade is in")->required()->transform(trimWhitespace);
  grade_show->add_option("assessment_name", name, "The assessment's grade to be shown. Leave blank to show course grade");
  grade_show->add_flag("-e,--exact", showExact, "Show exact grade (no rounding)")->excludes("assessment_name", "-s");
  grade_show->callback([&]()
                       { showGradeCallback(manager, showScore, showExact, code, name); });
}

void registerCategoryCommands(CLI::App& app, Manager& manager)
{
  // category subcommand
  auto category_cmd = app.add_subcommand("category", "Manage categories of assessments in a course");
  category_cmd->alias("t");
  category_cmd->require_subcommand(1);

  // category add command
  auto category_add = category_cmd->add_subcommand("add", "Add a category");
  static std::string code = "";
  static std::string name = "";
  static std::string weight = "";

  category_add->alias("a");
  category_add->add_option("<course_code>", code, "The course to add the category to")->required()->transform(trimWhitespace);
  category_add->add_option("<category_name>", name, "The name of the category to add")->required()->transform(trimWhitespace);
  category_add->add_option("<category_weight>", weight, "Weight of the category towards the final grade, split equally among its assessments\nInput either as a percentage of final grade (20) or points (20/100)")->required()->transform(trimWhitespace);
  category_add->callback([&]()
                         { addCategoryCallback(manager, code, name, weight); });

  // category remove command
  auto category_remove = category_cmd->add_subcommand("remove", "Remove a category");
  static bool force = false;

  category_remove->alias("r");
  category_remove->add_option("<course_code>", code, "The course to remove the category from")->required()->transform(trimWhitespace);
  category_remove->add_option("<category_name>", name, "The name of the category to remove")->required()->transform(trimWhitespace);
  category_remove->add_flag("-f,--force", force, "Force delete any assessments in non-empty categories");
  category_remove->callback([&]()
                            { removeCategoryCallback(manager, code, name, force); });
}

void registerCommands(CLI::App& app, Manager& manager)
{
  registerCourseCommands(app, manager);
  registerAssessmentCommands(app, manager);
  registerGradeCommands(app, manager);
  registerCategoryCommands(app, manager);

  auto dump = app.add_subcommand("dump", "DEBUG: Dump all saved data to the screen");
  dump->alias("d");
  dump->require_subcommand(0);
  dump->callback([&]()
                 { dumpCallback(manager); });

  // Register the command to appear in the help screen
  // Even though it is handled before CLI parsing
  app.add_subcommand("clean", "WARNING !!! REMOVES ALL STORED DATA !!! WARNING");
}

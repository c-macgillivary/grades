#ifndef CALLBACKS_HPP
#define CALLBACKS_HPP

#include <optional>
#include <string>

#include "core/Manager.hpp"

void addCourseCallback(Manager& manager, const std::string& code);
void removeCourseCallback(Manager& manager, const std::string& code);
void listCoursesCallback(Manager& manager);

void addAssessmentCallback(Manager& manager,
                           const std::string& code,
                           const std::string& name,
                           const std::string& weightOrCategoryInput,
                           const std::optional<std::string>& gradeInput,
                           bool category = false);
void removeAssessmentCallback(Manager& manager, const std::string& code, const std::string& name);

void updateGradeCallback(Manager& manager, const std::string& code, const std::string& name, const std::string& gradeInput);
void showGradeCallback(Manager& manager, bool showScore, bool showExact, const std::string& code, const std::string& name);

void addCategoryCallback(Manager& manager, const std::string& code, const std::string& name, const std::string& weightInput);
void removeCategoryCallback(Manager& manager, const std::string& code, const std::string& name, bool force);

void dumpCallback(Manager& manager);
void cleanCallback(Manager& manager);

#endif // !CALLBACKS_HPP

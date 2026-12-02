# Grades Tracker
[![Build](https://github.com/c-macgillivary/grades/actions/workflows/build.yaml/badge.svg?branch=main)](https://github.com/c-macgillivary/grades/actions/workflows/build.yaml)
[![Tests](https://github.com/c-macgillivary/grades/actions/workflows/tests.yaml/badge.svg?branch=main)](https://github.com/c-macgillivary/grades/actions/workflows/tests.yaml)

This is a project meant to track grades in a given course.
Functionality is being added daily.
Planned features include:
- Current mark calcuation
- Best of X assignments
- What grade do I need to get X final grade?
- Highest possible final grade 
- AND much more (seriously I have an ideas file with 40+ lines)

Saves to `grades.json` in the first of these directories whose environment variable is set: `$GRADES_DATA_HOME`, `$XDG_DATA_HOME/grades`, or `$HOME/.local/share/grades`.

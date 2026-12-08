/*
 * Name: Shayn Hornik
 * Course: CSC1111
 * Project: PLA test out project
 */

#include <iostream>
#include <iomanip>
#include <fstream>
#include <cctype>
#include <limits>
using namespace std;

const string COURSE_FILE = "courses.txt";
const string REPORT_FILE = "gpa_report.txt";
const int MAX_COURSES = 60;
const int MIN_CREDIT_HOURS = 1;
const int MAX_CREDIT_HOURS = 6;

const double MIN_GPA = 0.00;
const double MAX_GPA = 4.00;
const double HONORS_GPA = 3.40;
const double HIGH_HONORS_GPA = 3.90;
const double EPSILON = 0.0001;		// for comparing doubles

const int NUM_GRADE_CODES = 15;
const string GRADE_CODES[NUM_GRADE_CODES] = { "A", "B", "C", "D", "F", "Z", "U", "I", "W", "N", "IP", "X", "S", "P", "Y" };
const string IN_PROGRESS = "IP";

const int VIEW_TRANSCRIPT = 1;
const int ADD_COURSE = 2;
const int GPA_SUMMARY = 3;
const int TERM_PLANNER = 4;
const int SAVE_AND_QUIT = 5;





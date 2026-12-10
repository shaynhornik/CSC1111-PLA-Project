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
#include <string>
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

int load_courses(string codes[], int hours[], string grades[], int *skipped);
string to_upper(string text);
int read_int(int low, int high);
int is_valid_grade(string grade);
int grade_points(string grade);
int counts_in_gpa(string grade);
void show_transcript(const string codes[], const int hours[], const string grades[], int count);
int add_courses(string codes[], int hours[], string grades[], int count);
double calculate_totals(const int hours[], const string grades[], int count, int *quality_points, int *hours_attempted, int *hours_in_progress);
void show_gpa_summary(const int hours[], const string grades[], int count);
void run_term_planner(const int hours[], const string grades[], int count);
void save_data(const string codes[], const int hours[], const string grades[], int count);

// main function, displays menu and calls relevant functions for user's choice
int main (void)
{
	string codes[MAX_COURSES];
	int hours[MAX_COURSES];
	string grades[MAX_COURSES];
	int count;
	int skipped;
	int choice;

	cout << "Sinclair GPA and Grade Planner\n";
	cout << "==============================\n";

	count = load_courses(codes, hours, grades, &skipped);
	cout << "Courses loaded: " << count << "\n";
	if (skipped > 0)
		cout << "Invalid lines skipped: " << skipped << "\n";

	do {
		cout <<"\n---------- MENU ----------\n";
		cout << "1. View transcript\n";
		cout << "2. Add a course\n";
		cout << "3. GPA Summary\n";
		cout << "4. Term planner\n";
		cout << "5. Save and quit\n";
		cout << "Enter your choice(1-5): ";
		choice = read_int(1, 5);

		switch(choice) {
		case VIEW_TRANSCRIPT:
			show_transcript(codes, hours, grades, count);
			break;
		case ADD_COURSE:
			count = add_courses(codes, hours, grades, count);
			break;
		case GPA_SUMMARY:
			show_gpa_summary(hours, grades, count);
			break;
		case TERM_PLANNER:
			run_term_planner(hours, grades, count);
			break;
		case SAVE_AND_QUIT:
			save_data(codes, hours, grades, count);
			cout << "Goodbye!\n";
			break;
		}
	} while (choice != SAVE_AND_QUIT);

	return 0;
}

//returns how many courses were loaded
int load_courses(string codes[], int hours[], string grades[], int *skipped)
{
	ifstream in_file;
	string code, grade;
	int credit;
	int count = 0;

	*skipped = 0;

	in_file.open(COURSE_FILE);
	if (!in_file) {
		cout << COURSE_FILE << " was not found. Starting with no courses.\n";
		return 0;
	}

	while (count < MAX_COURSES && in_file >> code) {
		//credit hours weren't a number: skip the rest of this line and keep going
		if (!(in_file >> credit >> grade)) {
			in_file.clear();
			in_file.ignore(numeric_limits<streamsize>::max(), '\n');
			(*skipped)++;
			continue;
		}
		grade = to_upper(grade);
		if (credit >= MIN_CREDIT_HOURS && credit <= MAX_CREDIT_HOURS && is_valid_grade(grade)) {
			codes[count] = to_upper(code);
			hours[count] = credit;
			grades[count] = grade;
			count++;
		} else {
			(*skipped)++;
		}
	}

	if (count == MAX_COURSES && in_file >> code)
		cout << "Warning: the course list is full. The rest of the file was not loaded.\n";

	in_file.close();
	return count;
}

// keeps asking until the user types a whole number from low to high
int read_int(int low, int high)
{
	int number;

	// cin >> will fail on letters, so we clear the error and throw out the bad line
	while (!(cin >> number) || number < low || number > high) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Please enter a number from " << low << " to " << high << ": ";
	}
	return number;
}

//creating the equivalent of .upper() in python here in C++ by iterating over each char
string to_upper(string text)
{
	int i;
	for (i = 0; i < text.length(); i++)
		text[i] = toupper(text[i]);
	return text;
}

//checks if grade is valid
int is_valid_grade(string grade)
{
	int i;
	for (i=0; i < NUM_GRADE_CODES; i++) {
		if (GRADE_CODES[i] == grade)
			return 1;
	}
	return 0;
}

//converts grade to grade points
int grade_points(string grade)
{
	if (grade == "A") return 4;
	if (grade == "B") return 3;
	if (grade == "C") return 2;
	if (grade == "D") return 1;
	return 0;    //F, Z, and all the grades that don't count
}

//F and Z are worth 0 but still count against GPA
int counts_in_gpa(string grade)
{
	return grade == "A" || grade == "B" || grade == "C" || grade == "D" || grade == "F" || grade == "Z";
}

//shows transcript, "--" for grade points for grades that don't count in GPA so W or IP doesn't look like an F at 0
void show_transcript(const string codes[], const int hours[], const string grades[], int count)
{
	int i;
	if (count ==0) {
		cout <<"\nNo courses to show.\n";
		return;
	}

	cout << "\n" << left << setw(10) << "Course" << right << setw(9) << "Credits" << setw(7) << "Grade" << setw(16) << "Quality Points" << "\n";
	cout << left << setw(10) << "------" << right << setw(9) << "-------" << setw(7) << "-----" << setw(16) << "--------------" << "\n";

	for (i = 0; i < count; i++) {
		cout << left << setw(10) << codes[i] << right << setw(9) << hours[i] << setw(7) << grades[i];
		if (counts_in_gpa(grades[i]))
			cout << setw(16) << hours[i] * grade_points(grades[i]) << "\n";
		else
			cout << setw(16) << "--" << "\n";
	}
}

//returns new course count
int add_courses(string codes[], int hours[], string grades[], int count)
{
	string code, grade;
	int credit;
	char answer;
	int duplicate;
	int i;

	do {
		if (count >= MAX_COURSES) {
			cout << "The course list is full. No more courses can be added.\n";
			return count;
		}

		do {
			cout << "\nCourse code (example, CSC1111): ";
			cin >> code;
			code = to_upper(code);

			duplicate = 0;
			for (i = 0; i < count; i++) {
				if (codes[i] == code)
					duplicate = 1;
			}
			if (duplicate)
				cout << "That course is already listed.";
		} while (duplicate);

		cout << "Credit hours (" << MIN_CREDIT_HOURS << "-" << MAX_CREDIT_HOURS << "): ";
		credit = read_int(MIN_CREDIT_HOURS, MAX_CREDIT_HOURS);

		cout << "Grade (example, B or IP): ";
		cin >> grade;
		grade = to_upper(grade);
		while (!is_valid_grade(grade)) {
			cout << "Not a Sinclair grade code. Valid codes:";
			for (i = 0; i < NUM_GRADE_CODES; i++)
				cout << " " << GRADE_CODES[i];
			cout << "\nGrade: ";
			cin >> grade;
			grade = to_upper(grade);
		}

		codes[count] = code;
		hours[count] = credit;
		grades[count] = grade;
		count++;
		cout << code << " was added.\n";

		do {
			cout << "Add another course? (Y/N): ";
			cin >> answer;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			answer = toupper(answer);
		} while (answer != 'Y' && answer != 'N');
	} while (answer == 'Y');

	return count;
}

//fills in the three totals and returns the GPA
double calculate_totals(const int hours[], const string grades[], int count, int *quality_points, int *hours_attempted, int *hours_in_progress)
{
	int i;

	*quality_points = 0;
	*hours_attempted = 0;
	*hours_in_progress = 0;

	for (i = 0; i < count; i++) {
		if (counts_in_gpa(grades[i])) {
			*quality_points += hours[i] * grade_points(grades[i]);
			*hours_attempted += hours[i];
		}
		if (grades[i] == IN_PROGRESS)
			*hours_in_progress += hours[i];
	}

	if (*hours_attempted == 0)
		return 0.0;
	return (double)*quality_points / *hours_attempted;
}

void show_gpa_summary(const int hours[], const string grades[], int count)
{
	int quality_points, hours_attempted, hours_in_progress;
	double gpa;

	gpa = calculate_totals(hours, grades, count, &quality_points, &hours_attempted, &hours_in_progress);

	cout << "\nGPA Summary\n";
	cout << "-----------\n";
	cout << left << setw(18) << "Quality points:" << right << setw(4) << quality_points << "\n";
	cout << left << setw(18) << "Hours attempted:" << right << setw(4) << hours_attempted << "\n";
	cout << left << setw(18) << "Hours in progress:" << right << setw(4) << hours_in_progress << "\n";
	if (hours_attempted > 0)
		cout << left << setw(18) << "GPA:" << right << setw(4) << fixed << setprecision(2) << gpa << "\n";
	else
		cout << "GPA: No GPA yet. No completed courses count in the GPA.\n";
}

void run_term_planner(const int hours[], const string grades[], int count)
{
	int quality_points, hours_attempted, hours_in_progress;
	double gpa, target, needed;
	char letter;
	int i;

	gpa = calculate_totals(hours, grades, count, &quality_points, &hours_attempted, &hours_in_progress);

	if (hours_in_progress == 0) {
		cout << "\nNo current term courses found. Mark current courses with the grade " << IN_PROGRESS << ".\n";
		return;
	}

	cout << fixed << setprecision(1);
	cout << "\nEnter your target GPA (" << MIN_GPA << "-" << MAX_GPA << "): ";
	while (!(cin >> target) || target < MIN_GPA || target > MAX_GPA) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "The target must be from " << MIN_GPA << " to " << MAX_GPA << ". Try again: ";
	}

	const int NUM_GOALS = 3;
	double goals[NUM_GOALS] = {target, HONORS_GPA, HIGH_HONORS_GPA};
	string goal_names[NUM_GOALS] = {"Your target", "Honors", "High Honors"};

	if (hours_attempted > 0)
		cout << "\nCurrent GPA: " << setprecision(2) << gpa << "   Hours in progress: " << hours_in_progress << "\n\n";
	else
		cout << "\nCurrent GPA: none yet   Hours in progress: " << hours_in_progress << "\n\n";

	for (i = 0; i < NUM_GOALS; i++) {
		needed = (goals[i] * (hours_attempted + hours_in_progress) - quality_points) / hours_in_progress;

		cout << setprecision(2) << left << setw(12) << goal_names[i] << right << " (" << goals[i] << "): ";

		if (needed > MAX_GPA + EPSILON) {
			cout << "Not possible this term (it would take a " << needed << " average).\n";
		} else if (needed <= EPSILON) {
			cout << "Guaranteed, whatever grades you earn this term.\n";
		} else {
			if (needed <= grade_points("D") + EPSILON)
				letter = 'D';
			else if (needed <= grade_points("C") + EPSILON)
				letter = 'C';
			else if (needed <= grade_points("B") + EPSILON)
				letter = 'B';
			else
				letter = 'A';
			cout << "You need a " << needed << " average this term. All " << letter << "'s would get you there.\n";
		}
	}
}

void save_data(const string codes[], const int hours[], const string grades[], int count)
{
	ofstream course_file, report_file;
	int quality_points, hours_attempted, hours_in_progress;
	double gpa;
	int i;

	course_file.open(COURSE_FILE);
	if (!course_file) {
		cout << "Error: could not open " << COURSE_FILE << ". Courses were not saved.\n";
	} else {
		for (i = 0; i < count; i++)
			course_file << codes[i] << " " << hours[i] << " " << grades[i] << "\n";
		course_file.close();
		cout << count << " courses saved to " << COURSE_FILE << ".\n";
	}

	gpa = calculate_totals(hours, grades, count, &quality_points, &hours_attempted, &hours_in_progress);

	report_file.open(REPORT_FILE);
	if (!report_file) {
		cout << "Error: could not open " << REPORT_FILE << ". The report was not written.\n";
		return;
	}

	report_file << "Sinclair GPA Report\n";
	report_file << "-------------------\n";
	report_file << left << setw(18) << "Quality points:" << right << setw(4) << quality_points << "\n";
	report_file << left << setw(18) << "Hours attempted:" << right << setw(4) << hours_attempted << "\n";
	report_file << left << setw(18) << "Hours in progress:" << right << setw(4) << hours_in_progress << "\n";
	report_file << left << setw(18) << "GPA:" << right << setw(4);
	if (hours_attempted > 0)
		report_file << fixed << setprecision(2) << gpa << "\n";
	else
		report_file << "N/A\n";

	report_file.close();
	cout << "GPA summary written to " << REPORT_FILE << ".\n";
}








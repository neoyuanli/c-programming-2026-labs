#include <stdio.h>
#include <assert.h>

// Returns 1 if year is a leap year in the Gregorian calendar, 0 otherwise.
int is_leap_year(int year) {
  return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Returns the number of days in the given month (1..12) of the given year.
int days_in_month(int year, int month) {
  static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (month == 2 && is_leap_year(year)) {
    return 29;
  }
  return days[month - 1];
}

// Converts a given date (year, month, day) to the number of days that have
// elapsed since January 1, Year 1, using the proleptic Gregorian calendar
// (i.e., Gregorian leap-year rules are applied to all years, including
// those before 1582).
//
// Convention: date_to_days(1, 1, 1) == 0, date_to_days(1, 1, 2) == 1.
//
// Leap year rule: a year is a leap year if it is divisible by 4,
// except years divisible by 100, unless also divisible by 400.
//
// Returns -1 if the date is invalid (year < 1, month not in 1..12,
// or day not in 1..days_in_month).
int date_to_days(int year, int month, int day) {
  // Validate input.
  if (year < 1 || month < 1 || month > 12) {
    return -1;
  }
  if (day < 1 || day > days_in_month(year, month)) {
    return -1;
  }

  // Days in all complete years before `year`.
  // Among years 1..y, there are y/4 multiples of 4, y/100 multiples of 100,
  // and y/400 multiples of 400, so the number of leap years is
  // y/4 - y/100 + y/400.
  int y = year - 1;
  int days = y * 365 + y / 4 - y / 100 + y / 400;

  // Days in all complete months before `month` in the current year.
  for (int m = 1; m < month; m++) {
    days += days_in_month(year, m);
  }

  // Days elapsed within the current month (Jan 1, Year 1 maps to 0).
  days += day - 1;

  return days;
}

void TestCase1() {
  // Test Case 1: 2016-02-29 (leap year, valid)
  int days = date_to_days(2016, 2, 29);
  assert(days == 736022);
  printf("Passed %s\n", __func__);
}

void TestCase2() {
  // Test Case 2: 2017-02-29 (common year, invalid)
  int days = date_to_days(2017, 2, 29);
  assert(days == -1);
  printf("Passed %s\n", __func__);
}

void TestCase3() {
  // Test Case 3: 2024-10-12
  int days = date_to_days(2024, 10, 12);
  assert(days == 739170);
  printf("Passed %s\n", __func__);
}

void TestCase4() {
  // Test Case 4: Century non-leap year 1900-02-29 (should be invalid)
  int days = date_to_days(1900, 2, 29);
  assert(days == -1);
  printf("Passed %s\n", __func__);
}

void TestCase5() {
  // Test Case 5: Day 31 in months with only 30 days (should be invalid)
  int months_with_30_days[] = {4, 6, 9, 11};
  int year = 2024;

  for (int i = 0; i < 4; i++) {
    int month = months_with_30_days[i];
    int result = date_to_days(year, month, 31);
    assert(result == -1);
  }
  printf("Passed %s\n", __func__);
}

void TestCase6() {
  // Test Case 6: Century leap year 2000-02-29 (divisible by 400, valid)
  int days = date_to_days(2000, 2, 29);
  assert(days == 730178);
  printf("Passed %s\n", __func__);
}

void TestCase7() {
  // Test Case 7: Boundary values at the very beginning of the calendar
  assert(date_to_days(1, 1, 1) == 0);
  assert(date_to_days(1, 1, 2) == 1);
  assert(date_to_days(1, 12, 31) == 364);
  assert(date_to_days(2, 1, 1) == 365);
  printf("Passed %s\n", __func__);
}

void TestCase8() {
  // Test Case 8: Day 31 in months with 31 days (should be valid)
  int months_with_31_days[] = {1, 3, 5, 7, 8, 10, 12};
  int year = 2024;

  for (int i = 0; i < 7; i++) {
    int month = months_with_31_days[i];
    int result = date_to_days(year, month, 31);
    assert(result != -1);
  }
  printf("Passed %s\n", __func__);
}

void TestCase9() {
  // Test Case 9: Out-of-range month, day, and year (should be invalid)
  assert(date_to_days(2024, 0, 1) == -1);    // month too small
  assert(date_to_days(2024, 13, 1) == -1);   // month too large
  assert(date_to_days(2024, 1, 0) == -1);    // day too small
  assert(date_to_days(2024, 1, -5) == -1);   // negative day
  assert(date_to_days(2024, 2, 30) == -1);   // Feb 30 in a leap year
  assert(date_to_days(0, 1, 1) == -1);       // year 0 does not exist
  assert(date_to_days(-1, 1, 1) == -1);      // negative year
  printf("Passed %s\n", __func__);
}

void TestCase10() {
  // Test Case 10: Consecutive dates across month and year boundaries
  assert(date_to_days(2023, 12, 31) + 1 == date_to_days(2024, 1, 1));
  assert(date_to_days(2024, 2, 29) + 1 == date_to_days(2024, 3, 1));
  assert(date_to_days(2023, 2, 28) + 1 == date_to_days(2023, 3, 1));
  printf("Passed %s\n", __func__);
}

int main() {
  TestCase1();
  TestCase2();
  TestCase3();
  TestCase4();
  TestCase5();
  TestCase6();
  TestCase7();
  TestCase8();
  TestCase9();
  TestCase10();
  printf("\nAll tests passed!\n");
  return 0;
}
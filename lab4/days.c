#include <stdio.h>
#include <assert.h>

// Converts a given date (year, month, day) to the number of days that have
// elapsed since January 1, Year 1.
//
// Convention: date_to_days(1, 1, 1) == 0, date_to_days(1, 1, 2) == 1.
//
// Leap year rule: a year is a leap year if it is divisible by 4,
// except years divisible by 100, unless also divisible by 400.
//
// Returns -1 if the date is invalid (year < 1, month not in 1..12,
// or day not in 1..days_in_month).
int date_to_days(int year, int month, int day) {
  // TODO: implement this function
  return 0;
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
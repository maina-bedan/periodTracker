#include <stdio.h>
#include <stdbool.h>

// Structure to hold date values
struct Date {
    int day;
    int month;
    int year;
};

// Check if a year is a leap year
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Get the maximum days in a given month
int getDaysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

// Add a specific number of days to a date
struct Date addDays(struct Date start, int daysToAdd) {
    struct Date result = start;
    result.day += daysToAdd;

    while (result.day > getDaysInMonth(result.month, result.year)) {
        result.day -= getDaysInMonth(result.month, result.year);
        result.month++;
        if (result.month > 12) {
            result.month = 1;
            result.year++;
        }
    }
    return result;
}

int main() {
    struct Date lastPeriod;
    int cycleLength = 28; // Default standard cycle length

    printf("=== Simple C Period Tracker ===\n\n");

    // Get user input
    printf("Enter the start date of your last period:\n");
    printf("Day (DD): ");
    scanf("%d", &lastPeriod.day);
    printf("Month (MM): ");
    scanf("%d", &lastPeriod.month);
    printf("Year (YYYY): ");
    scanf("%d", &lastPeriod.year);

    printf("Enter your average cycle length in days (default is 28): ");
    scanf("%d", &cycleLength);

    // Calculate predictions
    // Next period is exactly 1 cycle length away
    struct Date nextPeriod = addDays(lastPeriod, cycleLength);
    
    // Ovulation typically happens roughly 14 days before the next period
    struct Date ovulation = addDays(lastPeriod, cycleLength - 14);

    // Display Results
    printf("\n--- Your Predictions ---\n");
    printf("Next Expected Period: %02d/%02d/%04d\n", nextPeriod.day, nextPeriod.month, nextPeriod.year);
    printf("Estimated Ovulation Day: %02d/%02d/%04d\n", ovulation.day, ovulation.month, ovulation.year);
    printf("------------------------\n");

    return 0;
}

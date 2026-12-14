#include <stdio.h>
#include <string.h>

struct Date {
    int day, month, year;
};

struct Food {
    char name[50];
    struct Date manufacturing;
    struct Date expiry;
};

// Check leap year
int isLeapYear(int year) {
    return (year % 400 == 0 ||
           (year % 4 == 0 && year % 100 != 0));
}

// Validate date
int isValidDate(struct Date d) {
    int days[] = {0,31,28,31,30,31,30,
                  31,31,30,31,30,31};

    if (d.year < 1 || d.month < 1 || d.month > 12)
        return 0;

    if (isLeapYear(d.year))
        days[2] = 29;

    return d.day >= 1 && d.day <= days[d.month];
}

// Convert date into total days
long dateToDays(struct Date d) {
    int monthDays[] = {0,31,28,31,30,31,30,
                       31,31,30,31,30,31};

    long y = d.year - 1;
    long total = 365 * y + y / 4 - y / 100 + y / 400;

    if (isLeapYear(d.year))
        monthDays[2] = 29;

    for (int i = 1; i < d.month; i++)
        total += monthDays[i];

    return total + d.day;
}

// Read a valid date
struct Date readDate(char message[]) {
    struct Date d;

    do {
        printf("%s (DD MM YYYY): ", message);
        scanf("%d %d %d", &d.day, &d.month, &d.year);

        if (!isValidDate(d))
            printf("Invalid date! Enter again.\n");

    } while (!isValidDate(d));

    return d;
}

// Display food status
void checkStatus(struct Food f, struct Date today) {
    long remaining = dateToDays(f.expiry)
                   - dateToDays(today);

    printf("\nFood Name: %s\n", f.name);

    if (remaining < 0)
        printf("Status: EXPIRED\n");

    else if (remaining <= 3)
        printf("Status: EXPIRING SOON\n");

    else
        printf("Status: FRESH\n");
}

int main() {
    struct Food f[10];
    struct Date today;
    int n;

    printf("====================================\n");
    printf("  INTELLIGENT FRIDGE MANAGEMENT\n");
    printf("====================================\n");

    printf("Enter number of food items (1-10): ");
    scanf("%d", &n);

    if (n < 1 || n > 10) {
        printf("Invalid number of items!\n");
        return 0;
    }

    today = readDate("Enter today's date");

    for (int i = 0; i < n; i++) {
        printf("\nEnter details of food item %d\n", i + 1);

        printf("Food name: ");
        scanf(" %49[^\n]", f[i].name);

        f[i].manufacturing =
            readDate("Manufacturing date");

        do {
            f[i].expiry = readDate("Expiry date");

            if (dateToDays(f[i].expiry) <
                dateToDays(f[i].manufacturing)) {
                printf("Expiry date cannot be before "
                       "manufacturing date!\n");
            }

        } while (dateToDays(f[i].expiry) <
                 dateToDays(f[i].manufacturing));
    }

    printf("\n========== FRIDGE REPORT ==========\n");

    for (int i = 0; i < n; i++) {
        checkStatus(f[i], today);
    }

    printf("\n====================================\n");
    printf("       FRIDGE REPORT COMPLETED\n");
    printf("====================================\n");

    return 0;
}


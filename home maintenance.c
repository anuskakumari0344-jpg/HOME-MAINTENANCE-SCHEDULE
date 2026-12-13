
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

struct Job {
    int id;
    char name[50];
    int interval;
    int nextDate;
    int nextMonth;
    int nextYear;
    float cost;
};

struct History {
    int id;
    char name[50];
    int day, month, year;
    float cost;
};

struct Job jobs[MAX];
struct History history[MAX];

int jobCount = 0;
int historyCount = 0;

// Function to load jobs
void loadJobs() {
    FILE *fp = fopen("jobs.dat", "rb");

    if (fp != NULL) {
        jobCount = fread(jobs, sizeof(struct Job),
                         MAX, fp);
        fclose(fp);
    }
}

// Function to save jobs
void saveJobs() {
    FILE *fp = fopen("jobs.dat", "wb");

    if (fp != NULL) {
        fwrite(jobs, sizeof(struct Job),
               jobCount, fp);
        fclose(fp);
    }
}

// Function to load history
void loadHistory() {
    FILE *fp = fopen("history.dat", "rb");

    if (fp != NULL) {
        historyCount = fread(history,
                     sizeof(struct History),
                     MAX, fp);
        fclose(fp);
    }
}

// Function to save history
void saveHistory() {
    FILE *fp = fopen("history.dat", "wb");

    if (fp != NULL) {
        fwrite(history, sizeof(struct History),
               historyCount, fp);
        fclose(fp);
    }
}

// Function to add a job
void addJob() {
    if (jobCount >= MAX) {
        printf("Job limit reached!\n");
        return;
    }

    struct Job j;

    j.id = jobCount + 1;

    printf("\nEnter job name: ");
    scanf(" %49[^\n]", j.name);

    printf("Enter maintenance interval (days): ");
    scanf("%d", &j.interval);

    printf("Enter next maintenance date (DD MM YYYY): ");
    scanf("%d %d %d",
          &j.nextDate, &j.nextMonth, &j.nextYear);

    if (j.interval <= 0 ||
        j.nextDate < 1 || j.nextDate > 31 ||
        j.nextMonth < 1 || j.nextMonth > 12 ||
        j.nextYear < 2020) {
        printf("Invalid input!\n");
        return;
    }

    j.cost = 0;

    jobs[jobCount] = j;
    jobCount++;

    saveJobs();

    printf("\nJob added successfully!\n");
}

// Function to display all jobs
void displayJobs() {
    int i;

    printf("\n------ MAINTENANCE JOBS ------\n");

    if (jobCount == 0) {
        printf("No jobs available.\n");
        return;
    }

    for (i = 0; i < jobCount; i++) {
        printf("\nJob ID: %d", jobs[i].id);
        printf("\nJob Name: %s", jobs[i].name);
        printf("\nInterval: %d days", jobs[i].interval);

        printf("\nNext Date: %02d-%02d-%04d\n",
               jobs[i].nextDate,
               jobs[i].nextMonth,
               jobs[i].nextYear);
    }
}

// Convert a date into number of days
long dateToDays(int d, int m, int y) {
    struct tm date = {0};

    date.tm_mday = d;
    date.tm_mon = m - 1;
    date.tm_year = y - 1900;

    return (long)(mktime(&date) / 86400);
}

// Get today's date
void getToday(int *d, int *m, int *y) {
    time_t t = time(NULL);
    struct tm *today = localtime(&t);

    *d = today->tm_mday;
    *m = today->tm_mon + 1;
    *y = today->tm_year + 1900;
}

// Function to show jobs due this week
void dueThisWeek() {
    int i, d, m, y;

    getToday(&d, &m, &y);

    long today = dateToDays(d, m, y);

    printf("\n------ JOBS DUE THIS WEEK ------\n");

    int found = 0;

    for (i = 0; i < jobCount; i++) {
        long due = dateToDays(
            jobs[i].nextDate,
            jobs[i].nextMonth,
            jobs[i].nextYear
        );

        if (due >= today && due <= today + 7) {
            printf("\n%s - Due on %02d-%02d-%04d",
                   jobs[i].name,
                   jobs[i].nextDate,
                   jobs[i].nextMonth,
                   jobs[i].nextYear);
            found = 1;
        }
    }

    if (!found) {
        printf("No jobs due in the next 7 days.\n");
    }
}

// Function to mark a job completed
void markCompleted() {
    int id, i;
    int d, m, y;

    printf("\nEnter Job ID: ");
    scanf("%d", &id);

    for (i = 0; i < jobCount; i++) {
        if (jobs[i].id == id) {

            if (historyCount >= MAX) {
                printf("History limit reached!\n");
                return;
            }

            printf("Enter completion date (DD MM YYYY): ");
            scanf("%d %d %d", &d, &m, &y);

            printf("Enter amount spent: ");
            scanf("%f", &jobs[i].cost);

            history[historyCount].id = id;

            strcpy(history[historyCount].name,
                   jobs[i].name);

            history[historyCount].day = d;
            history[historyCount].month = m;
            history[historyCount].year = y;
            history[historyCount].cost = jobs[i].cost;

            historyCount++;

            long next = dateToDays(d, m, y)
                        + jobs[i].interval;

            time_t t = (time_t)next * 86400;
            struct tm *nextDate = localtime(&t);

            if (nextDate != NULL) {
                jobs[i].nextDate = nextDate->tm_mday;
                jobs[i].nextMonth = nextDate->tm_mon + 1;
                jobs[i].nextYear = nextDate->tm_year + 1900;
            }

            saveJobs();
            saveHistory();

            printf("\nJob marked as completed!");
            printf("\nNext maintenance date: %02d-%02d-%04d\n",
                   jobs[i].nextDate,
                   jobs[i].nextMonth,
                   jobs[i].nextYear);

            return;
        }
    }

    printf("Job ID not found!\n");
}

// Function to display job history
void showHistory() {
    int i;

    printf("\n------ MAINTENANCE HISTORY ------\n");

    if (historyCount == 0) {
        printf("No history available.\n");
        return;
    }

    for (i = 0; i < historyCount; i++) {
        printf("\nJob: %s", history[i].name);

        printf("\nCompletion Date: %02d-%02d-%04d",
               history[i].day,
               history[i].month,
               history[i].year);

        printf("\nMoney Spent: Rs. %.2f\n",
               history[i].cost);
    }
}

// Function to calculate yearly expenses
void yearlyExpense() {
    int year, i;
    float total = 0;

    printf("\nEnter year: ");
    scanf("%d", &year);

    for (i = 0; i < historyCount; i++) {
        if (history[i].year == year) {
            total += history[i].cost;
        }
    }

    printf("\nTotal maintenance expense in %d: Rs. %.2f\n",
           year, total);
}

// Main function
int main() {
    int choice;

    loadJobs();
    loadHistory();

    do {
        printf("\n\n================================");
        printf("\n     HOME MAINTENANCE SCHEDULE");
        printf("\n================================");

        printf("\n1. Add Maintenance Job");
        printf("\n2. Display All Jobs");
        printf("\n3. Show Jobs Due This Week");
        printf("\n4. Mark Job as Completed");
        printf("\n5. View Job History");
        printf("\n6. Show Yearly Expenses");
        printf("\n7. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addJob();
                break;

            case 2:
                displayJobs();
                break;

            case 3:
                dueThisWeek();
                break;

            case 4:
                markCompleted();
                break;

            case 5:
                showHistory();
                break;

            case 6:
                yearlyExpense();
                break;

            case 7:
                printf("\nThank you for using the program!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}

#include <stdio.h>
#define MAX 50
#define SUBJECTS 5
void getDetails(int n, char name[][30], int total[], float avg[]);
char calculateGrade(float avg);
void displayReport(int n, char name[][30], int total[], float avg[]);
void displayTopper(int n, char name[][30], float avg[]);
void getDetails(int n, char name[][30], int total[], float avg[])
{
    int marks[SUBJECTS];
    for(int i = 0; i < n; i++)
    {
        total[i] = 0;
        printf("\nEnter details of Student %d\n", i + 1);
        printf("Enter student name: ");
        scanf("%29s", name[i]);
        for(int j = 0; j < SUBJECTS; j++)
        {
            do
            {
                printf("Enter marks in Subject %d (0-100): ", j + 1);
                scanf("%d", &marks[j]);
                if(marks[j] < 0 || marks[j] > 100)
                    printf("Invalid marks! Try again.\n");
            } while(marks[j] < 0 || marks[j] > 100);
            total[i] += marks[j];
        }
        avg[i] = total[i] / (float)SUBJECTS;
    }
}
char calculateGrade(float avg)
{
    if(avg >= 90)
        return 'A';
    else if(avg >= 75)
        return 'B';
    else if(avg >= 60)
        return 'C';
    else if(avg >= 50)
        return 'D';
    else
        return 'F';
}
void displayReport(int n, char name[][30], int total[], float avg[])
{
    printf("\n========== STUDENT MARKS REPORT ==========\n");

    printf("%-15s %-10s %-10s %-10s %-10s\n",
           "Name", "Total", "Average", "Grade", "Result");

    for(int i = 0; i < n; i++)
    {
        printf("%-15s %-10d %-10.2f %-10c %-10s\n",
               name[i], total[i], avg[i],
               calculateGrade(avg[i]),
               avg[i] >= 50 ? "PASS" : "FAIL");
    }
}

void displayTopper(int n, char name[][30], float avg[])
{
    int high = 0, low = 0;
    float classTotal = 0;

    for(int i = 0; i < n; i++)
    {
        classTotal += avg[i];

        if(avg[i] > avg[high])
            high = i;

        if(avg[i] < avg[low])
            low = i;
    }

    printf("\n========== CLASS ANALYSIS ==========\n");

    printf("Class Average : %.2f\n", classTotal / n);

    printf("Topper        : %s (%.2f)\n",
           name[high], avg[high]);

    printf("Lowest Average: %s (%.2f)\n",
           name[low], avg[low]);
}

int main()
{
    int n;
    char name[MAX][30];
    int total[MAX];
    float avg[MAX];

    printf("====================================\n");
    printf("     STUDENT MARKS ANALYSIS SYSTEM\n");
    printf("====================================\n");
    printf("Enter number of students (1-50): ");
    scanf("%d", &n);
    if(n < 1 || n > MAX)
    {
        printf("Invalid number of students!\n");
        return 0;
    }
    getDetails(n, name, total, avg);
    displayReport(n, name, total, avg);
    displayTopper(n, name, avg);
    printf("\nAnalysis completed successfully!\n");
    return 0;
}
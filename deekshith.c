#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SUBJECTS 5
#define MAX 50

struct Student
{
    char id[20];
    char name[30];
    int marks[SUBJECTS];
    int total;
    float percentage;
    char grade[3];
    float cgpa;
};

/* ---------- Validation Functions ---------- */

int validID(char id[])
{
    for (int i = 0; id[i]; i++)
        if (!isalnum(id[i]))
            return 0;
    return 1;
}

int uniqueID(struct Student s[], int count, char id[])
{
    for (int i = 0; i < count; i++)
        if (strcmp(s[i].id, id) == 0)
            return 0;
    return 1;
}

int validName(char name[])
{
    for (int i = 0; name[i]; i++)
        if (!isalpha(name[i]))
            return 0;
    return 1;
}

int validMarks(int m)
{
    return (m >= 0 && m <= 100);
}

/* ---------- Grade Calculation ---------- */

void assignGrade(struct Student *s)
{
    float p = s->percentage;

    if (p >= 90) strcpy(s->grade, "O");
    else if (p >= 85) strcpy(s->grade, "A+");
    else if (p >= 75) strcpy(s->grade, "A");
    else if (p >= 65) strcpy(s->grade, "B+");
    else if (p >= 60) strcpy(s->grade, "B");
    else if (p >= 55) strcpy(s->grade, "C");
    else if (p >= 50) strcpy(s->grade, "D");
    else strcpy(s->grade, "F");

    s->cgpa = p / 10;
}

/* ---------- Main Program ---------- */

int main()
{
    FILE *fin = fopen("input.txt", "r");
    FILE *fout = fopen("output.txt", "w");

    if (!fin || !fout)
    {
        printf("File error!\n");
        return 1;
    }

    struct Student s[MAX];
    int n, i, j;
    float classAvg = 0, high = 0, low = 100;
    int gradeCount[8] = {0};

    fscanf(fin, "%d", &n);

    for (i = 0; i < n; i++)
    {
        fscanf(fin, "%s %s", s[i].id, s[i].name);

        if (!validID(s[i].id) || !uniqueID(s, i, s[i].id))
            continue;

        if (!validName(s[i].name))
            continue;

        s[i].total = 0;

        for (j = 0; j < SUBJECTS; j++)
        {
            fscanf(fin, "%d", &s[i].marks[j]);
            if (!validMarks(s[i].marks[j]))
                s[i].marks[j] = 0;
            s[i].total += s[i].marks[j];
        }

        s[i].percentage = s[i].total / (float)SUBJECTS;
        assignGrade(&s[i]);

        classAvg += s[i].percentage;
        if (s[i].percentage > high) high = s[i].percentage;
        if (s[i].percentage < low) low = s[i].percentage;

        if (strcmp(s[i].grade, "O") == 0) gradeCount[0]++;
        else if (strcmp(s[i].grade, "A+") == 0) gradeCount[1]++;
        else if (strcmp(s[i].grade, "A") == 0) gradeCount[2]++;
        else if (strcmp(s[i].grade, "B+") == 0) gradeCount[3]++;
        else if (strcmp(s[i].grade, "B") == 0) gradeCount[4]++;
        else if (strcmp(s[i].grade, "C") == 0) gradeCount[5]++;
        else if (strcmp(s[i].grade, "D") == 0) gradeCount[6]++;
        else gradeCount[7]++;
    }

    classAvg /= n;

    /* ---------- Output ---------- */

    fprintf(fout, "ID\tName\tTotal\tPercentage\tGrade\tCGPA\n");
    fprintf(fout, "----------------------------------------------------\n");

    for (i = 0; i < n; i++)
        fprintf(fout, "%s\t%s\t%d\t%.2f\t\t%s\t%.2f\n",
                s[i].id, s[i].name, s[i].total,
                s[i].percentage, s[i].grade, s[i].cgpa);

    fprintf(fout, "\nClass Average: %.2f\n", classAvg);
    fprintf(fout, "Highest Percentage: %.2f\n", high);
    fprintf(fout, "Lowest Percentage: %.2f\n", low);

    fprintf(fout, "\nGrade Distribution:\n");
    fprintf(fout, "O : %d\nA+: %d\nA : %d\nB+: %d\nB : %d\nC : %d\nD : %d\nF : %d\n",
            gradeCount[0], gradeCount[1], gradeCount[2], gradeCount[3],
            gradeCount[4], gradeCount[5], gradeCount[6], gradeCount[7]);

    fclose(fin);
    fclose(fout);

    return 0;
}


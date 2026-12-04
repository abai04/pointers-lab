#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct date{
    int year;
    int month;
    int day;
};

struct student{
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct date *makedate(int year, int month, int day){
    struct date *newDate = (struct date *)malloc(sizeof(struct date));
    newDate->year = year;
    newDate->month = month;
    newDate->day = day;

    return newDate;
}

struct student makestudentcard(int number, char name[10], double grade, struct date *birthday){
    struct student *newStudent = (struct student *)malloc(sizeof(struct student));
    newStudent->number = number;
    strcpy(newStudent->name, name);
    newStudent->grade = grade;
    newStudent->birthday = birthday;
    newStudent->next = NULL;

    return *newStudent;
}

int main(void){
    struct student *head = NULL;
    struct student *s1 = (struct student *)malloc(sizeof(struct student));
    struct student *s2 = (struct student *)malloc(sizeof(struct student));
    struct student *s3 = (struct student *)malloc(sizeof(struct student));
    struct student *s4 = (struct student *)malloc(sizeof(struct student));

    *s1 = makestudentcard(202611111, "Park", 3.42, makedate(2000, 1, 15));
    *s2 = makestudentcard(202622222, "Kim", 4.31, makedate(2001, 2, 20));
    *s3 = makestudentcard(202633333, "Lee", 2.98, makedate(1999, 3, 25));

    int num4, year, month, day;
    char name4[10];
    double grade4;

    double total;
    double average;
   

    scanf("%d %9s %lf", &num4, &name4, &grade4);
    scanf("%d %d %d", &year, &month, &day);
    *s4 = makestudentcard(num4, name4, grade4, makedate(year, month, day));

    head = s1;
    struct student *best = head;
    s1->next = s2;
    s2->next = s3;
    s3->next = s4;
    s4->next = NULL;

    int i = 1;

    for (struct student *cur = head; cur != NULL; cur = cur->next){
        total += cur->grade;
        if(best->grade < cur->grade){
            best->grade = cur->grade;
            best = cur;
        }
        printf("Student %d: %d, Name: %s, Grade: %.2f, Birthday: %d-%02d-%02d\n", 
            i,
            cur->number, cur->name, cur->grade, 
            cur->birthday->year, cur->birthday->month, cur->birthday->day);
            i++;
    }
    printf("Total: %.2f\n", total);

    average = total/4;
    printf("Average: %.2f\n", average);

    printf("Best student: %s\n", best->name);

    for (struct student *cur = head; cur != NULL; cur = cur->next){
        free(cur->birthday);
        free(cur);
    }
}
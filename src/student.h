#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>

#define MAX_NAME_LEN   64
#define MAX_COURSE_LEN 64
#define MAX_STUDENTS   256

typedef struct {
    int   id;              /* unique student id */
    char  name[MAX_NAME_LEN];
    int   age;
    float gpa;
    char  course[MAX_COURSE_LEN];
} Student;

/* Student list operations. Return 0 on success, -1 on failure. */
int  students_load(const char *path);
int  students_save(const char *path);

int  student_count(void);
const Student *student_at(int index);
int  student_add(const Student *s);
int  student_remove(int id);
int  student_update(int id, const Student *s);
const Student *student_find_by_id(int id);
int  student_find_by_name(const char *name, Student *out, int out_cap);
void students_sort_by_name(void);
void students_sort_by_gpa(void);

#endif /* STUDENT_H */

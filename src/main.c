#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "student.h"

#define DATA_FILE "students.csv"

static void clear_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

static void read_string(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin)) {
        buf[strcspn(buf, "\n")] = '\0';
    }
}

static int read_int(const char *prompt)
{
    char line[32];
    printf("%s", prompt);
    if (!fgets(line, sizeof(line), stdin)) return -1;
    return atoi(line);
}

static void add_student(void)
{
    Student s;

    printf("\n--- Add Student ---\n");
    s.id = read_int("ID: ");
    if (s.id <= 0) { printf("Invalid id.\n"); return; }
    if (student_find_by_id(s.id)) { printf("Id %d already exists.\n", s.id); return; }

    read_string("Name:   ", s.name, sizeof(s.name));
    s.age = read_int("Age:    ");
    printf("GPA:    ");
    {
        char line[32];
        if (fgets(line, sizeof(line), stdin)) s.gpa = (float)atof(line);
    }
    read_string("Course: ", s.course, sizeof(s.course));

    if (s.name[0] == '\0' || s.course[0] == '\0') {
        printf("Name/course cannot be empty.\n");
        return;
    }
    if (student_add(&s) == 0)
        printf("Added student id=%d.\n", s.id);
    else
        printf("Add failed (list full or duplicate).\n");
}

static void remove_student(void)
{
    int id = read_int("\nRemove student, ID: ");
    if (student_remove(id) == 0)
        printf("Removed id=%d.\n", id);
    else
        printf("No student with id=%d.\n", id);
}

static void update_student(void)
{
    int id = read_int("\nUpdate student, ID: ");
    const Student *old = student_find_by_id(id);
    Student s;

    if (!old) { printf("No student with id=%d.\n", id); return; }

    s = *old;
    printf("Leave blank to keep current value.\n");
    {
        char buf[MAX_NAME_LEN];
        read_string("Name [%s]: ", buf, sizeof(buf));
        if (buf[0] != '\0') snprintf(s.name, sizeof(s.name), "%s", buf);
    }
    s.age = read_int("Age: ");
    if (s.age <= 0) s.age = old->age;
    printf("GPA: ");
    {
        char line[32];
        if (fgets(line, sizeof(line), stdin) && line[0] != '\n')
            s.gpa = (float)atof(line);
    }
    {
        char buf[MAX_COURSE_LEN];
        read_string("Course [%s]: ", buf, sizeof(buf));
        if (buf[0] != '\0') snprintf(s.course, sizeof(s.course), "%s", buf);
    }

    if (student_update(id, &s) == 0)
        printf("Updated id=%d.\n", id);
    else
        printf("Update failed.\n");
}

static void search_menu(void)
{
    int id;
    const Student *s;
    char name[MAX_NAME_LEN];
    Student hits[16];
    int n, i;

    printf("\n--- Search ---\n");
    printf("1) By id\n2) By name (substring)\nChoice: ");
    switch (read_int("")) {
    case 1:
        id = read_int("ID: ");
        s = student_find_by_id(id);
        if (s) printf("Found: id=%d, %s, age=%d, gpa=%.2f, %s\n",
                      s->id, s->name, s->age, s->gpa, s->course);
        else   printf("Not found.\n");
        break;
    case 2:
        read_string("Name fragment: ", name, sizeof(name));
        n = student_find_by_name(name, hits, 16);
        printf("%d match(es).\n", n);
        for (i = 0; i < n; i++)
            printf("  id=%d, %s, age=%d, gpa=%.2f, %s\n",
                   hits[i].id, hits[i].name, hits[i].age, hits[i].gpa, hits[i].course);
        break;
    default:
        printf("Bad choice.\n");
    }
}

static void list_all(void)
{
    int i;

    printf("\n--- Students (%d) ---\n", student_count());
    if (student_count() == 0) { printf("(empty)\n"); return; }
    for (i = 0; i < student_count(); i++) {
        const Student *s = student_at(i);
        printf("%4d | %-20s | age %3d | gpa %.2f | %s\n",
               s->id, s->name, s->age, s->gpa, s->course);
    }
}

static void save_or_die(void)
{
    if (students_save(DATA_FILE) == 0)
        printf("Saved to %s.\n", DATA_FILE);
    else
        printf("ERROR: could not save to %s.\n", DATA_FILE);
}

int main(void)
{
    int choice;

    if (students_load(DATA_FILE) == 0)
        printf("Loaded %d student(s) from %s.\n", student_count(), DATA_FILE);
    else
        printf("No data file yet (%s) - starting empty.\n", DATA_FILE);

    for (;;) {
        printf("\n======== Student Manager ========\n");
        printf("1) Add student\n2) List students\n3) Search\n");
        printf("4) Update student\n5) Remove student\n");
        printf("6) Sort by name\n7) Sort by GPA (desc)\n8) Exit\n");
        printf("Choice: ");
        choice = read_int("");
        if (choice == -1) { clear_input(); continue; }

        switch (choice) {
        case 1: add_student();  save_or_die(); break;
        case 2: list_all(); break;
        case 3: search_menu(); break;
        case 4: update_student(); save_or_die(); break;
        case 5: remove_student(); save_or_die(); break;
        case 6: students_sort_by_name(); printf("Sorted by name.\n"); save_or_die(); break;
        case 7: students_sort_by_gpa();  printf("Sorted by GPA.\n");  save_or_die(); break;
        case 8: save_or_die(); printf("Goodbye.\n"); return 0;
        default: printf("Bad choice.\n");
        }
    }
}

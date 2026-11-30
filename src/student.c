#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "student.h"

static Student g_students[MAX_STUDENTS];
static int     g_count = 0;

static int parse_student_line(char *line, Student *out)
{
    char *id_s, *name, *age_s, *gpa_s, *course;

    id_s    = strtok(line, ",");
    name    = strtok(NULL, ",");
    age_s   = strtok(NULL, ",");
    gpa_s   = strtok(NULL, ",");
    course  = strtok(NULL, "\r\n");
    if (!id_s || !name || !age_s || !gpa_s || !course)
        return -1;

    out->id   = atoi(id_s);
    out->age  = atoi(age_s);
    out->gpa  = (float)atof(gpa_s);
    snprintf(out->name,   sizeof(out->name),   "%s", name);
    snprintf(out->course, sizeof(out->course), "%s", course);
    return 0;
}

int students_load(const char *path)
{
    FILE *fp = fopen(path, "r");
    char line[512];

    g_count = 0;
    if (!fp) return -1;               /* no file yet -> empty list */

    while (g_count < MAX_STUDENTS && fgets(line, sizeof(line), fp)) {
        if (parse_student_line(line, &g_students[g_count]) == 0)
            g_count++;
    }
    fclose(fp);
    return 0;
}

int students_save(const char *path)
{
    FILE *fp = fopen(path, "w");
    int i;

    if (!fp) return -1;
    for (i = 0; i < g_count; i++) {
        fprintf(fp, "%d,%s,%d,%.2f,%s\n",
                g_students[i].id,
                g_students[i].name,
                g_students[i].age,
                g_students[i].gpa,
                g_students[i].course);
    }
    fclose(fp);
    return 0;
}

int student_count(void)
{
    return g_count;
}

const Student *student_at(int index)
{
    if (index < 0 || index >= g_count) return NULL;
    return &g_students[index];
}

int student_add(const Student *s)
{
    int i;

    if (g_count >= MAX_STUDENTS) return -1;
    for (i = 0; i < g_count; i++) {
        if (g_students[i].id == s->id) return -1;   /* duplicate id */
    }
    g_students[g_count++] = *s;
    return 0;
}

int student_remove(int id)
{
    int i, found = -1;

    for (i = 0; i < g_count; i++) {
        if (g_students[i].id == id) { found = i; break; }
    }
    if (found < 0) return -1;

    for (i = found; i < g_count - 1; i++)
        g_students[i] = g_students[i + 1];
    g_count--;
    return 0;
}

int student_update(int id, const Student *s)
{
    int i;

    for (i = 0; i < g_count; i++) {
        if (g_students[i].id == id) { g_students[i] = *s; return 0; }
    }
    return -1;
}

const Student *student_find_by_id(int id)
{
    int i;

    for (i = 0; i < g_count; i++) {
        if (g_students[i].id == id) return &g_students[i];
    }
    return NULL;
}

int student_find_by_name(const char *name, Student *out, int out_cap)
{
    int i, n = 0;

    for (i = 0; i < g_count && n < out_cap; i++) {
        if (strstr(g_students[i].name, name)) out[n++] = g_students[i];
    }
    return n;
}

static int cmp_name(const void *a, const void *b)
{
    return strcmp(((const Student *)a)->name, ((const Student *)b)->name);
}

static int cmp_gpa(const void *a, const void *b)
{
    float x = ((const Student *)a)->gpa;
    float y = ((const Student *)b)->gpa;
    if (x < y) return 1;
    if (x > y) return -1;
    return 0;
}

void students_sort_by_name(void)
{
    qsort(g_students, g_count, sizeof(Student), cmp_name);
}

void students_sort_by_gpa(void)
{
    qsort(g_students, g_count, sizeof(Student), cmp_gpa);
}

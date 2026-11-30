# Student Management System (C)

Simple console-based student manager written in C99. Add, list, search, update,
and remove students; data persists to a CSV file (`students.csv`).

## Features

- Add students (unique id enforced)
- List all students
- Search by id or name substring
- Update / remove students
- Sort by name or GPA (descending)
- Data saved to `students.csv` after every mutation

## Build

Requires a C99 compiler (GCC, MinGW, Clang, MSVC).

```sh
make            # build
make run        # build + run
./student_manager
```

Windows (MinGW):

```sh
mingw32-make
student_manager.exe
```

Or directly:

```sh
gcc -std=c99 -Wall -Wextra -pedantic -o student_manager src/main.c src/student.c
```

## Usage

Run the program and follow the menu. Example session:

```
1) Add student
2) List students
...
```

## Data format

`students.csv`, one student per line:

```
id,name,age,gpa,course
```

## Project layout

```
src/student.h   -- Student struct + public API
src/student.c   -- in-memory list, CSV load/save, sort
src/main.c      -- interactive menu
Makefile
```

## License

MIT

# 🗃️ GitLite — A Mini Git Clone Built From Scratch in C++

An interactive command-line tool that reimplements core Git concepts — users, repositories, staging, commits, branches, and checkout — using **custom-built data structures**, without relying on the STL containers (`vector`, `list`, `map`) for the core repository logic, as required by the Data Structures coursework this was built for.

![C++](https://img.shields.io/badge/C++-00599C?style=flat&logo=c%2B%2B&logoColor=white)
![Data Structures](https://img.shields.io/badge/Custom-Data%20Structures-blueviolet)

## What it does

GitLite is an interactive REPL that supports:

**User authentication**
```
signup <username> <password>
login <username> <password>
logout
change-password <old> <new>
```

**Repository management**
```
init <repo_name>
add-file <filepath> <filename>
commit <message>
```

**Branching & history**
```
log
branch <branch_name>
checkout <branch_name>
branches
```

The point of the project: implement the *concepts* behind Git's data model (commit history as a chain/list, branches as named pointers into that history, staged files as a holding structure) using hand-rolled data structures instead of leaning on `std::vector`/`std::map`.

## Project structure
```
.
├── main.cpp           # CLI command loop / dispatcher
├── User.h             # User accounts, auth, password management
├── Repository.h       # Repo init, staging, commit, branch, checkout, log
├── DataStructures.h    # Custom linked-list / structures backing the repo model
├── Utils.h             # Shared helper utilities
└── users.txt           # Persisted user credentials
```

## How to run
```bash
g++ -std=c++17 main.cpp -o gitlite
./gitlite
```

Then interact with it like a tiny git:
```
> signup alice pass123
> login alice pass123
> init my-project
> add-file ./notes.txt notes.txt
> commit "first commit"
> branch feature-x
> checkout feature-x
> log
```

## Known issues / TODO
- A compiled `gitlite.exe` was previously committed to the repo — removed; add a `.gitignore` with `*.exe`, `*.o` going forward so build artifacts never get tracked again.
- Passwords are stored in `users.txt` without real hashing — fine for a coursework demo, but worth calling out explicitly as "not production-grade auth" if this goes on a resume.
- No persistence of commits/branches between runs yet (in-memory only per session) — a natural next feature.

## License
Add a license (MIT recommended) if you'd like others to reuse this.

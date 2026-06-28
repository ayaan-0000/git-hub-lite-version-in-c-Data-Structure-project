<h1 align="center">🗃️ GitLite — A Mini Git Clone in C++</h1>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white" />
  <img src="https://img.shields.io/badge/Custom%20Data%20Structures-blueviolet?style=for-the-badge" />
</p>

<p align="center"><b>An interactive command-line tool that reimplements core Git concepts using hand-built data structures instead of the STL.</b></p>

---

## 📖 Project Explanation

GitLite is a REPL-style command-line application that models the core ideas behind Git's data model — commit history, named branches, and a staging area — without relying on `std::vector`, `std::list`, or `std::map` for the core repository logic.

It supports three command groups:

**User Authentication**
```
signup <username> <password>
login <username> <password>
logout
change-password <old> <new>
```

**Repository Management**
```
init <repo_name>
add-file <filepath> <filename>
commit <message>
```

**Branching & History**
```
log
branch <branch_name>
checkout <branch_name>
branches
```

## 🛠️ Tech Stack

<p>
  <img src="https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=flat-square&logo=c%2B%2B" />
  <img src="https://img.shields.io/badge/Architecture-Modular%20Headers-informational?style=flat-square" />
</p>

## 🧩 Things Used

- **Custom linked-list based structures** — back the commit history and staging area without STL containers
- **Modular header design** — `User.h`, `Repository.h`, `DataStructures.h`, and `Utils.h` each own a single responsibility
- **File-based persistence** — user credentials persisted to `users.txt`

## 📂 Project Structure

```
.
├── main.cpp           # Command-line interface and dispatcher
├── User.h             # User accounts and authentication
├── Repository.h       # Repository, staging, commit, and branch logic
├── DataStructures.h    # Custom data structures backing the repository model
├── Utils.h             # Shared utility functions
└── users.txt           # Persisted user credentials
```

## 🚀 Build & Run

```bash
g++ -std=c++17 main.cpp -o gitlite
./gitlite
```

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

## ⭐ Honest Review

**Strengths:** The header separation here is genuinely good practice — splitting user management, repository logic, data structures, and utilities into distinct files is exactly the kind of modular design that's easy to overlook in a quick coursework project but signals real engineering discipline. The concept itself (reimplementing git's mental model) is also a clever, memorable choice that's more interesting to talk about in an interview than a generic CRUD app.

**Areas for improvement:** Commit and branch state currently only exist in memory for the duration of a session — persisting the actual repository structure to disk (not just user credentials) would make this feel like a complete tool rather than a demo. The credential storage in `users.txt` also doesn't use real password hashing, which is fine for a coursework constraint but worth being upfront about if it comes up in conversation. A short note in the README about *why* STL containers were avoided (the actual coursework constraint) helps a reader understand the design isn't accidental — it's a deliberate, harder version of the problem.

## 👤 Author

Ayaan Amir — Data Structures coursework project.

## 📄 License

MIT

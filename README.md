# CP Journal

A lightweight, zero-dependency **C++11 command-line journal** for tracking competitive programming problems — including ratings, solve times, tags, dates, whether you solved them independently, and personal notes.

Built with modular headers, STL-backed indexing, and a custom single-pass CSV parser (no `<regex>` or external libraries).

## Features

- **Add & delete problems** with input validation, duplicate ID rejection, and rating bounds checking (`800`–`3700`)
- **Fast lookup** by exact problem code and by rating range
- **Flashcard review mode** by rating range, assisted-only (`Hint`) problems, or random shuffle (hides notes/time/status until you press Enter)
- **Statistics** including total solved, self-solved percentage, average and median solve time, rating bucket distribution, and top 10 tags
- **Persistent CSV storage** handling quoted commas, escaped quotes (`""`), multiline notes, and `;`-separated tags

## Project Structure

```text
CP-JOURNAL/
├── include/
│   ├── problem.h       # Problem model, getters/setters, rating check
│   ├── database.h      # In-memory store with ID hash map & rating buckets
│   └── storage.h       # CSV serializer and single-pass parser
├── src/
│   └── main.cpp        # CLI command loop, review mode, and statistics
├── sample_problems.csv # Example entries you can copy to problems.csv
├── CMakeLists.txt
└── .gitignore
```

## Design & Complexity

| Component | Data Structure | Complexity |
| :--- | :--- | :--- |
| Lookup / duplicate check by ID | `unordered_map<string, Problem>` | **O(1)** avg |
| Rating bucket mapping | `vector<vector<string>>` indexed by `(rating - 800) / 100` | **O(1)** bucket lookup |
| Rating range query `[low, high]` | Direct scan across overlapping rating buckets | **O(B + k)** (`B <= 30` buckets, `k` matches) |
| CSV load / save | Hand-written single-pass `inQuotes` parser/writer (no regex) | **O(n)** file size |

## Build & Run

### Using CMake
```bash
cmake -S . -B build
cmake --build build
cd build
./cp_journal        # Windows: .\cp_journal.exe
```

### Using `g++` directly
```bash
g++ -std=c++11 -O2 -Iinclude src/main.cpp -o cp_journal
./cp_journal
```

Data is read from and saved to `problems.csv` in the directory where you launch the executable. On first run, if `problems.csv` does not exist yet, the app starts empty and creates it on the first `add`.

To try it with sample data, copy `sample_problems.csv` to `problems.csv` in your run directory before launching.

## Commands

| Command | Description |
| :--- | :--- |
| `add` | Add a new problem (code, rating, time in minutes, self-solved `1`/`0`, tags, date, notes) |
| `del` | Delete a problem by code |
| `list` | List all saved problems with a summary line each |
| `id` | Look up a problem by exact code and show its full notes |
| `rating` | Find all problems in a rating range (`low high`) |
| `review` | Flashcard review: `1)` rating range, `2)` assisted only, `3)` random |
| `stats` | Show totals, self-solved %, avg/median time, rating buckets, and top 10 tags |
| `help` | Print the available commands |
| `exit` | Quit the application |

## Example Session

```text
Commands: add, del, list, id, rating, review, stats, help, exit
> add
Enter code, rating, time(min), self(1/0): 455A 1500 52 0
Number of tags: 1
dp
Date (YYYY-MM-DD): 2026-12-30
Enter Notes: House robber DP, use long long
Added 455A
> id
Problem code: 455A
455A | 1500 | 52m | Hint | 2026-12-30 | dp
Notes: House robber DP, use long long
> stats
Total Solved: 1
Self-Solved: 0 (0.0%)
Avg Time: 52.0m | Median Time: 52.0m
```

## CSV Format

```csv
problem_code,rating,time_taken,self_solved,tags,notes,date
455A,1500,52,0,dp,"House robber DP, use long long",2026-12-30
```

- `rating`: integer in `800`–`3700`
- `time_taken`: non-negative integer (minutes)
- `self_solved`: `1` (solved independently) or `0` (assisted/editorial)
- `tags`: separated by `;` (single-word tags without spaces when entered via CLI)
- `notes`: automatically quoted when containing `,`, `"`, or newlines

Malformed rows, wrong column counts, negative solve times, invalid ratings, and duplicate problem codes are skipped with a warning during `load()`.

## Planned Improvements

- `edit` command to update existing entries (including rating/ID changes)
- Case-insensitive problem code lookup and deduplication
- Automated unit tests via CTest
- Optional Codeforces API / browser extension integration to auto-fill metadata

# FindIt | Campus Lost & Found

Robeul Nadem · CIS 277 · Major Applied Project · C++23

## Project overview and chosen pathway

**Pathway B — Original project.** A student asks about a black wallet lost at the library. Three wallets and a backpack have been turned in. Which report should the desk worker check first?

FindIt is a terminal program for one campus desk. It records lost and found items, searches open reports, ranks possible matches and keeps a history of confirmed returns. The worker verifies ownership in person before closing a pair. Even a perfect score only means the recorded details agree.

## Initial plan and success criteria

[The original plan](PLAN.md) was committed before implementation. The goals were predictable rankings, safe rejection of invalid returns and storage that survives a restart. The demo and tests below cover all three.

## Setup and run instructions

Use a C++23 compiler. Python 3 runs the checks. The application needs no account, network or external packages. In the project folder on macOS, run

```sh
clang++ -std=c++23 -Wall -Wextra -pedantic main.cpp FindIt.cpp -o findit
./findit
```

The default file is `reports.db`. The program saves each successful change automatically. Use a fresh filename such as `./findit practice.db` to start a separate session.

Try these commands in an empty directory of reports.

```text
lost wallet | black | Library | 2026-12-08
found wallet | black | Gym | 2026-12-08
found wallet | black | Library | 2026-12-08
search wallet
match 1
return 1 3
history
quit
```

Report 3 should score 100 and report 2 should score 80. After the return, only report 2 stays open. Use `search` alone for all open reports. The four fields are category, color, place and date. Use a valid YYYY-MM-DD date and leave out the pipe character inside fields.

## Data structures, algorithms and design decisions

[FindIt.h](FindIt.h) defines the report and a standard C++ unordered map keyed by report ID. This lets the worker look up both sides of a return directly. A zero partner ID means the report is open. A confirmed pair stores each other's IDs.

[FindIt.cpp](FindIt.cpp) contains the matching rules and merge sort. A candidate must be open, on the opposite side and in the same category. It starts with 40 points. Matching color adds 30, place adds 20 and date adds 10. The weights are a design choice. A score of 80 means 80 points, with no statistical probability attached.

The recursive sort splits candidates into halves and merges them using one reusable buffer. Higher scores go first. Smaller IDs break ties so the order stays predictable even if the hash table changes its iteration order. Only the ID and score move during sorting.

[main.cpp](main.cpp) handles commands, validates dates and IDs, and saves both sides of a return together. It writes a temporary file before replacing the data file.

## Tests and results

Run `python3 tests/check.py` after compiling. The checks use temporary files. [Recorded output](demo/results.txt) shows 11 passing checks on Apple Clang 17. The ranking tests use [the demo input](demo/input.txt) through report 5 plus a second lost wallet as report 6.

| Input or setup | Expected | Actual | Result |
|---|---|---|---|
| Search empty desk | 0 reports | 0 | Pass |
| February 29, 2026 and unknown ID 90 | Two errors, no records | Both rejected, 0 records | Pass |
| Match wallet 1 | Only 3, 2, 4 | 3 at 100, 2 and 4 at 80 | Pass |
| Repeat after restart | Same tie order | 3, 2, 4 | Pass |
| Return wallet 1 with backpack 5 | Reject | Invalid pair | Pass |
| Compare file after rejection | Identical | Byte-for-byte unchanged | Pass |
| Return 1 with 3 | Close both | Confirmed 1 and 3 | Pass |
| Restart and check both IDs | Both closed, 2 history records, 3 open wallets | Both closed, 2 and 3 | Pass |
| Match backpack 5 | No lost backpack | No candidates | Pass |
| Add red wallet 7 at Gym on the next day, match 6 | Category alone earns 40 | 40 | Pass |
| Open malformed file | Stop without overwriting | Nonzero exit, original row intact | Pass |

I suspected that tied matches could switch order after reloading because hash tables do not guarantee iteration order. The test launched the program again on the same file. Both runs placed ID 2 before ID 4. The explicit ID comparison handles that tie.

## Demonstration

These annotated terminal views render the [captured session](demo/transcript.txt). To reproduce both sessions on macOS or Linux, run `python3 demo/replay.py`. It uses [initial commands](demo/input.txt) and [restart commands](demo/reopen.txt) with a fresh temporary database. Search and history rows may appear in a different order.

**1.** Enter five fictional reports. The program assigns an ID to each one.

![Terminal capture of lost and found reports](demo/step1.png)

**2.** The ranking puts the library wallet first and breaks the 80-point tie by ID. The worker tries a wrong category before confirming the correct pair.

![Ranked results and rejected return](demo/step2.png)

**3.** Restart the program. History still records the pair. The open search shows the two remaining wallets. This demo uses five reports, while the automated test adds a sixth.

![History after restart](demo/step3.png)

## Complexity, tradeoffs and limitations

Let n be the total reports and k the eligible candidates. With bounded field lengths, the scan takes O(n) time. Merge sort takes O(k log k) comparisons, O(k) temporary records and O(log k) stack space for k greater than one. The result uses O(k) space. The hash table stores O(n) reports and ID lookup averages O(1), with O(n) worst case. Saving rewrites all n records.

For a larger campus, a second index by category could reduce the scan. Every new report and return would then need to keep both indexes consistent. A single scan is easier to check for a small desk.

This version supports one local writer. It uses simple English case folding and exact category names, so "bag" and "backpack" do not match. It has no authentication or automatic ownership verification. Use fictional data for demonstrations.

## Future plan

The next step is a web application for students and desk staff. Students could submit a report from a phone and receive a reference number. Staff could review a ranked shortlist behind a sign-in and confirm a return after checking a detail kept private. I would keep the existing ranking tests as a check that the browser and terminal give the same results.

Before a campus trial, I would replace the local file with a database, add staff permissions and define when old reports are deleted. The current release runs entirely in the terminal.

## My contribution and development evidence

Robeul Nadem chose the lost-and-found use case, the terminal-first scope and the future web direction. The technical work in this repository was AI-assisted. The development stages are recorded in Git.

- `6ab897d` — initial plan and success criteria
- `297e02f` — eligibility, scoring and merge sort
- `40f01f6` — commands and storage
- `ea3413f` — automated checks and terminal replay

## AI use and reflection

Last semester, I lost my wallet in a classroom. I eventually got it back, but finding it took a lot of effort. That experience inspired me to choose this project.

I used ChatGPT to structure my plan before implementation. ChatGPT and Codex also helped generate some portions of the code, matching algorithm, tests, and documentation. I chose a terminal-based application to keep the first version simple.

I personally tested the matching scores, return process, and search results. I learned how hashing, merge sort, and weighted matching can solve everyday problems. I still need practice adjusting matching scores.

In the future, I plan to turn FindIt into a web application so students can easily report and recover lost items from their phones.

## Sources and credits

The CIS 277 sorting and hashing lessons informed the design. The merge strategy follows the course's Assignment 7 example, adapted to rank a score and an ID. C++ provides the hash table, vectors, calendar validation and file operations. The ranking and merging steps are implemented in FindIt.cpp. All sample reports are fictional.

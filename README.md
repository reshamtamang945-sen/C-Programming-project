# CS Vocabulary Learning & Quiz App

A menu-driven C console application developed for the **C Programming Final Project** at **Kyungwoon University** (Department of AI Software).

## Team Alpha
* **Resham Tamang** (Student ID: `202605065`) — Vocabulary Management & Lookup (`displayWords`, `addWord`, `searchWord`, `deleteWord`)
* **Subash Kunwar** (Student ID: `202605085`) — Quiz Engine & Missed-Word Review (`startQuiz`, `reviewMissedWords`)

## Repository
* **GitHub URL:** https://github.com/reshamtamang945-sen/C-Programming-project

## Features
1. **View All Vocabulary Words:** Displays all stored computer science terms, definitions, and miss counts.
2. **Add New Word:** Adds custom terms and multi-word definitions (up to 50 words) with input validation.
3. **Search Word:** Performs case-insensitive lookup to quickly inspect a word's meaning and miss count.
4. **Delete Word:** Removes a target word and shifts remaining entries cleanly across parallel arrays.
5. **Take Quiz:** Quizzes the user on all stored words, tracks mistakes per word, and calculates final score and percentage.
6. **Review Missed Words:** Lists only the words answered incorrectly during quizzes for targeted study.

## Project Files
* `src/main.c` — Complete C source code
* `docs/project_plan.pdf` — Project plan and architecture document
* `docs/presentation.pdf` — Team presentation slides
* `screenshots/` — Program execution screenshots (`Screenshot 2026-12-07 212317.png`, `Screenshot 2026-12-07 212428.png`)

## How to Compile & Run
```bash
gcc src/main.c -o vocab_app
./vocab_app

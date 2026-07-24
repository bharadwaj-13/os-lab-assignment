# Step-by-Step: Turning This Into Your Submission

## 0. What you need
A Linux machine, WSL (Windows Subsystem for Linux), or macOS terminal with
`bash`, `gcc`, and `vi`/`vim` installed. Check with:
```bash
bash --version
gcc --version
vi --version
```

## 1. Create the GitHub repository
1. Go to github.com → New repository.
2. Name it something like `os-lab-assignment`.
3. Set visibility to **Public** (private repos get 0 marks per instructions).
4. Do NOT initialize with a README (you already have one).
5. Copy the repo's clone URL.

## 2. Get these files onto your machine
Download/extract the zip you received into a folder, then:
```bash
cd os-lab-assignment      # wherever you cloned the empty repo
# copy every Question folder + README.md + SETUP_INSTRUCTIONS.md into here
git init                  # only if not already a git repo after cloning
git add .
git commit -m "Initial lab structure"
git remote add origin <YOUR_REPO_URL>
git branch -M main
git push -u origin main
```

## 3. Run Question 1
```bash
cd Question1
chmod +x dedupe_backup.sh
mkdir -p submissions
echo "print('hello world')" > submissions/alice_hw1.py
cp submissions/alice_hw1.py submissions/bob_hw1.py
echo "print('different code')" > submissions/carol_hw1.py
cp submissions/alice_hw1.py submissions/dave_hw1.py
echo "x = 42" > submissions/eve_hw1.py
./dedupe_backup.sh
cat report.txt
cat errors.log
ls backup/
```
Take a screenshot after each command (or group of setup commands + the run +
each `cat`). Save screenshots into `Question1/screenshots/`. Fill your own
observations into `Question1/explanation.md` under each step (the file already
has drafted explanations — read them, then write them in your own words based
on what you actually saw).

## 4. Run Question 2
```bash
cd ../Question2
gcc -o child_manager child_manager.c
./child_manager
ps aux | grep -i defunct
```
Screenshot the compile step and the full program run (it takes ~7 seconds to
finish). Screenshot the empty `defunct` check to prove no zombies remained.

## 5. Run Question 3
```bash
cd ../Question3
gcc -o employee_records employee_records.c
./employee_records
ls -l employees.dat
xxd employees.dat | head -20     # optional: view raw bytes
```
Screenshot the program output (shows before/after update, retrieval, and the
out-of-range error).

## 6. Run Question 4
This one needs **two terminal windows/tabs** open in `Question4/` at once:
```bash
# Terminal A
chmod +x monitor.sh
./monitor.sh
```
```bash
# Terminal B (while Terminal A is running)
echo "$(date) INFO Server started" >> app.log
echo "$(date) ERROR Database connection failed" >> app.log
echo "$(date) INFO Handling request" >> app.log
echo "$(date) ERROR Disk full on /var" >> app.log
```
Watch Terminal A — only the two ERROR lines should appear live. Screenshot
both terminals side by side. Then press `Ctrl+C` in Terminal A and:
```bash
cat error_report.txt
```

## 7. Do Question 5
Follow `Question5/commands_and_explanations.md` exactly — it walks you through
opening `vi`, making an unsaved edit, force-killing vi to simulate a crash,
then recovering with `vim -r`. Screenshot the recovery prompt and the
recovered content. Read `Question5/vi_recovery_analysis.md` for the full
written evaluation to include as-is (it already answers the question in full).

## 8. Fill in explanations everywhere
Every `explanation.md` / `commands_and_explanations.md` file already has
drafted 1-2 sentence explanations per command as a *starting point*. Read
each one, run the command yourself, confirm the behavior matches, and adjust
the wording into your own words if you want — but factually they are correct
and you may keep them if they match what you observed.

## 9. Commit everything and push again
```bash
cd ..            # back to repo root
git add .
git commit -m "Add outputs, screenshots, and explanations for all 5 questions"
git push
```

## 10. Final check before submitting
- [ ] Repo is **public**
- [ ] All 5 `QuestionN/` folders exist with commands, outputs, screenshots, explanations
- [ ] Every command has a 1-2 sentence explanation
- [ ] Submit the repository URL

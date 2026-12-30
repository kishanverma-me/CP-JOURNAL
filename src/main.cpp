#include "database.h"
#include "problem.h"
#include "storage.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

Database db;
Storage storage("problems.csv");

void clearline() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printshort(const Problem& p) {
    cout << p.getid() << " | " << p.getrating() << " | "
         << p.gettime() << "m | " << (p.isselfsolved() ? "Self" : "Hint")
         << " | " << p.getdate();
    const auto& tags = p.gettags();
    if (!tags.empty()) {
        cout << " | ";
        for (size_t i = 0; i < tags.size(); i++) {
            if (i > 0) cout << ", ";
            cout << tags[i];
        }
    }
    cout << "\n";
}

void printfull(const Problem& p) {
    printshort(p);
    cout << "Notes: " << (p.getnotes().empty() ? "(none)" : p.getnotes()) << "\n";
}

void add() {
    cout << "Enter code, rating, time(min), self(1/0): ";
    string problem_code;
    int rating;
    int timetaken;
    int selfint;
    if (!(cin >> problem_code >> rating >> timetaken >> selfint) ||
        timetaken < 0 || (selfint != 0 && selfint != 1)) {
        clearline();
        cout << "Invalid input\n";
        return;
    }

    Problem p(problem_code, rating, timetaken, selfint == 1);

    cout << "Number of tags: ";
    int t;
    if (!(cin >> t) || t < 0) {
        clearline();
        cout << "Invalid tag count\n";
        return;
    }
    while (t--) {
        string tg;
        cin >> tg;
        p.addtag(tg);
    }

    cout << "Date (YYYY-MM-DD): ";
    string date;
    cin >> date;
    p.setdate(date);

    cout << "Enter Notes: ";
    string notes;
    clearline();
    getline(cin, notes);
    p.addnotes(notes);

    if (!db.add(p)) {
        cout << "Duplicate ID or invalid rating\n";
        return;
    }
    if (!storage.save(db)) {
        cout << "Saved in memory, failed to write file\n";
        return;
    }
    cout << "Added " << problem_code << "\n";
}

void del() {
    cout << "Problem code: ";
    string problem_code;
    cin >> problem_code;
    if (!db.del(problem_code)) {
        cout << "Not found\n";
        return;
    }
    storage.save(db);
    cout << "Deleted " << problem_code << "\n";
}

void listall() {
    auto all = db.getall();
    cout << "Total Problems Solved: " << all.size() << "\n";
    for (auto& entry : all) {
        printshort(entry.second);
    }
}

void searchid() {
    cout << "Problem code: ";
    string problem_code;
    cin >> problem_code;
    Problem* p = db.getbyid(problem_code);
    if (!p) {
        cout << "Not found\n";
        return;
    }
    printfull(*p);
}

void searchrating() {
    cout << "Enter low and high rating: ";
    int low, high;
    if (!(cin >> low >> high)) {
        clearline();
        cout << "Invalid input\n";
        return;
    }
    auto ids = db.getbyratingrange(low, high);
    if (ids.empty()) {
        cout << "No problems found\n";
        return;
    }
    for (auto& id : ids) {
        Problem* p = db.getbyid(id);
        if (p) printshort(*p);
    }
}

void review() {
    auto all = db.getall();
    if (all.empty()) {
        cout << "No problems yet\n";
        return;
    }

    cout << "1) Rating range  2) Assisted only  3) Random\n> ";
    int choice;
    if (!(cin >> choice)) {
        clearline();
        cout << "Invalid choice\n";
        return;
    }

    vector<Problem> items;
    if (choice == 1) {
        cout << "Enter low and high rating: ";
        int low, high;
        if (!(cin >> low >> high)) {
            clearline();
            cout << "Invalid input\n";
            return;
        }
        for (auto& id : db.getbyratingrange(low, high)) {
            Problem* p = db.getbyid(id);
            if (p) items.push_back(*p);
        }
    } else if (choice == 2) {
        for (auto& entry : all) {
            if (!entry.second.isselfsolved()) items.push_back(entry.second);
        }
    } else if (choice == 3) {
        for (auto& entry : all) items.push_back(entry.second);
        mt19937 rng(random_device{}());
        shuffle(items.begin(), items.end(), rng);
    } else {
        cout << "Invalid choice\n";
        return;
    }

    if (items.empty()) {
        cout << "No matching problems\n";
        return;
    }

    clearline();
    string dummy;
    for (size_t i = 0; i < items.size(); i++) {
        Problem& p = items[i];
        cout << "\n[" << i + 1 << "/" << items.size() << "] "
             << p.getid() << " | " << p.getrating();
        const auto& tags = p.gettags();
        if (!tags.empty()) {
            cout << " | ";
            for (size_t j = 0; j < tags.size(); j++) {
                if (j > 0) cout << ", ";
                cout << tags[j];
            }
        }
        cout << "\nPress Enter to reveal...";
        if (!getline(cin, dummy)) return;
        cout << "Time: " << p.gettime() << "m | "
             << (p.isselfsolved() ? "Self" : "Assisted")
             << " | Date: " << p.getdate() << "\n"
             << "Notes: " << (p.getnotes().empty() ? "(none)" : p.getnotes()) << "\n";
    }
}

void stats() {
    auto all = db.getall();
    if (all.empty()) {
        cout << "No problems yet\n";
        return;
    }

    int total = (int)all.size();
    int selfcount = 0;
    long long totaltime = 0;
    vector<int> times;
    unordered_map<string, int> tagcount;

    vector<pair<string, int>> buckets = {
        {"800-1199", 0}, {"1200-1399", 0}, {"1400-1599", 0},
        {"1600-1899", 0}, {"1900-2099", 0}, {"2100-2399", 0},
        {"2400+", 0}
    };

    for (auto& entry : all) {
        Problem& p = entry.second;
        if (p.isselfsolved()) selfcount++;
        totaltime += p.gettime();
        times.push_back(p.gettime());
        for (auto& tg : p.gettags()) tagcount[tg]++;

        int r = p.getrating();
        if (r < 1200) buckets[0].second++;
        else if (r < 1400) buckets[1].second++;
        else if (r < 1600) buckets[2].second++;
        else if (r < 1900) buckets[3].second++;
        else if (r < 2100) buckets[4].second++;
        else if (r < 2400) buckets[5].second++;
        else buckets[6].second++;
    }

    sort(times.begin(), times.end());
    double avg = (double)totaltime / total;
    double median = (total % 2 == 1)
        ? times[total / 2]
        : (times[total / 2 - 1] + times[total / 2]) / 2.0;

    cout << fixed << setprecision(1);
    cout << "Total Solved: " << total << "\n"
         << "Self-Solved: " << selfcount << " (" << (100.0 * selfcount / total) << "%)\n"
         << "Avg Time: " << avg << "m | Median Time: " << median << "m\n\n";

    cout << "By Rating:\n";
    for (auto& b : buckets) {
        cout << "  " << b.first << ": " << b.second << "\n";
    }

    vector<pair<string, int>> top(tagcount.begin(), tagcount.end());
    sort(top.begin(), top.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    cout << "\nTop Tags:\n";
    for (size_t i = 0; i < top.size() && i < 10; i++) {
        cout << "  " << top[i].first << ": " << top[i].second << "\n";
    }
}

void help() {
    cout << "Commands: add, del, list, id, rating, review, stats, help, exit\n";
}

int main() {
    if (!storage.load(db)) {
        cout << "Warning: could not load problems.csv\n";
    }
    help();
    while (1) {
        cout << "> ";
        string input;
        if (!(cin >> input)) return 0;
        if (input == "add") add();
        else if (input == "del") del();
        else if (input == "list") listall();
        else if (input == "id") searchid();
        else if (input == "rating") searchrating();
        else if (input == "review") review();
        else if (input == "stats") stats();
        else if (input == "help") help();
        else if (input == "exit") return 0;
        else cout << "Invalid Command\n";
    }
}

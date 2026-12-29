#pragma once
#include "database.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Storage {
    string filepath;

    string escapeCsv(const string& s) {
        if (s.find_first_of(",\"\n\r") == string::npos) return s;
        string res = "\"";
        for (char c : s) {
            if (c == '"') res += "\"\"";
            else res += c;
        }
        res += '"';
        return res;
    }

    string joinTags(const vector<string>& tags) {
        string res;
        for (size_t i = 0; i < tags.size(); i++) {
            if (i > 0) res += ';';
            res += tags[i];
        }
        return res;
    }

    vector<string> splitTags(const string& s) {
        vector<string> tags;
        string cur;
        for (char c : s) {
            if (c == ';') {
                if (!cur.empty()) tags.push_back(cur);
                cur.clear();
            } else {
                cur += c;
            }
        }
        if (!cur.empty()) tags.push_back(cur);
        return tags;
    }

    vector<vector<string>> parseCsv(const string& data) {
        vector<vector<string>> rows;
        vector<string> row;
        string field;
        bool inQuotes = false;

        for (size_t i = 0; i < data.size(); i++) {
            char c = data[i];
            if (inQuotes) {
                if (c == '"') {
                    if (i + 1 < data.size() && data[i + 1] == '"') {
                        field += '"';
                        i++;
                    } else {
                        inQuotes = false;
                    }
                } else if (c != '\r') {
                    field += c;
                }
            } else if (c == '"' && field.empty()) {
                inQuotes = true;
            } else if (c == ',') {
                row.push_back(field);
                field.clear();
            } else if (c == '\n') {
                row.push_back(field);
                field.clear();
                if (!(row.size() == 1 && row[0].empty())) rows.push_back(row);
                row.clear();
            } else if (c != '\r') {
                field += c;
            }
        }
        if (!inQuotes && (!row.empty() || !field.empty())) {
            row.push_back(field);
            if (!(row.size() == 1 && row[0].empty())) rows.push_back(row);
        }
        return rows;
    }

public:
    Storage(const string& path = "problems.csv") : filepath(path) {}

    bool save(Database& db) {
        ofstream out(filepath, ios::binary);
        if (!out.is_open()) return false;

        out << "problem_code,rating,time_taken,self_solved,tags,notes,date\n";
        for (auto& entry : db.getall()) {
            Problem& p = entry.second;
            out << escapeCsv(p.getid()) << ','
                << p.getrating() << ','
                << p.gettime() << ','
                << (p.isselfsolved() ? 1 : 0) << ','
                << escapeCsv(joinTags(p.gettags())) << ','
                << escapeCsv(p.getnotes()) << ','
                << escapeCsv(p.getdate()) << '\n';
        }
        return out.good();
    }

    bool load(Database& db) {
        ifstream in(filepath, ios::binary);
        if (!in.is_open()) return true;

        stringstream buf;
        buf << in.rdbuf();
        auto rows = parseCsv(buf.str());
        if (!rows.empty() && (rows[0].size() != 7 || rows[0][0] != "problem_code")) {
            return false;
        }

        for (size_t i = 1; i < rows.size(); i++) {
            auto& cols = rows[i];
            if (cols.size() != 7) {
                cout << "Skipping bad row " << i + 1 << "\n";
                continue;
            }
            try {
                size_t p1 = 0, p2 = 0, p3 = 0;
                int rating = stoi(cols[1], &p1);
                int timeTaken = stoi(cols[2], &p2);
                int selfInt = stoi(cols[3], &p3);
                if (cols[0].empty() || p1 != cols[1].size() ||
                    p2 != cols[2].size() || p3 != cols[3].size() ||
                    timeTaken < 0 || (selfInt != 0 && selfInt != 1)) {
                    cout << "Skipping invalid row " << i + 1 << "\n";
                    continue;
                }
                Problem p(cols[0], rating, timeTaken, selfInt == 1);
                for (auto& tag : splitTags(cols[4])) p.addtag(tag);
                p.addnotes(cols[5]);
                p.setdate(cols[6]);
                if (!db.add(p)) {
                    cout << "Skipping duplicate/invalid row " << i + 1 << "\n";
                }
            } catch (...) {
                cout << "Skipping bad row " << i + 1 << "\n";
            }
        }
        return true;
    }
};

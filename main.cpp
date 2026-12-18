#include "FindIt.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace std;
namespace fs = std::filesystem;

string trim(const string& s) {
    auto first = s.find_first_not_of(" \t\r");
    if (first == string::npos) return "";
    return s.substr(first, s.find_last_not_of(" \t\r") - first + 1);
}

int number(const string& s) {
    if (s.empty() || s.size() > 9 || s.find_first_not_of("0123456789") != string::npos)
        throw invalid_argument("Use a numeric ID of up to nine digits.");
    return stoi(s);
}

vector<string> split(string line) {
    vector<string> fields;
    istringstream input(line + "|");
    string field;
    while (getline(input, field, '|')) fields.push_back(trim(field));
    return fields;
}

Report parse(const vector<string>& f) {
    if (f.size() != 7) throw invalid_argument("Expected seven fields.");
    for (const auto& s : f)
        if (s.empty() || s.size() > 60 || s.find_first_of("\r\t\033") != string::npos)
            throw invalid_argument("Use 1 to 60 printable characters per field.");
    Report r{number(f[0]), lower(f[1]), f[2], f[3], f[4], f[5], number(f[6])};
    if (!r.id || (r.side != "lost" && r.side != "found"))
        throw invalid_argument("Use a positive ID and lost or found.");
    const string& d = r.date;
    if (d.size() != 10 || d[4] != '-' || d[7] != '-')
        throw invalid_argument("Use YYYY-MM-DD.");
    int year = number(d.substr(0,4));
    unsigned month = number(d.substr(5,2)), day = number(d.substr(8));
    if (!year || !(chrono::year(year)/month/day).ok())
        throw invalid_argument("Invalid calendar date.");
    return r;
}

Desk load(const fs::path& path) {
    Desk desk;
    if (!fs::exists(path)) return desk;
    ifstream file(path);
    if (!file) throw runtime_error("Cannot open data file.");
    string line;
    while (getline(file, line)) {
        auto r = parse(split(line));
        if (!desk.emplace(r.id, r).second) throw runtime_error("Duplicate report ID.");
    }
    if (!file.eof()) throw runtime_error("Read failed.");
    for (const auto& [id, r] : desk) {
        if (!r.partner) continue;
        auto& other = desk.at(r.partner);
        if (other.partner != id || other.side == r.side ||
            lower(other.category) != lower(r.category))
            throw runtime_error("Broken return pair.");
    }
    return desk;
}

void save(const Desk& desk, const fs::path& path) {
    auto temp = path.string() + ".tmp";
    ofstream file(temp);
    for (const auto& [id, r] : desk)
        file << id << '|' << r.side << '|' << r.category << '|' << r.color
             << '|' << r.place << '|' << r.date << '|' << r.partner << '\n';
    file.close();
    if (!file) throw runtime_error("Could not save. Original file unchanged.");
    fs::rename(temp, path);
}

void show(const Report& r) {
    cout << '#' << r.id << "  " << r.side << "  " << r.color << ' '
         << r.category << "  |  " << r.place << "  |  " << r.date;
    if (r.partner) cout << "  returned with #" << r.partner;
    cout << '\n';
}

void run(Desk& desk, const fs::path& path, const string& line) {
    istringstream input(line);
    string command, rest;
    input >> command;
    getline(input, rest);
    rest = trim(rest);
    if (command == "lost" || command == "found") {
        auto f = split(rest);
        if (f.size() != 4) throw invalid_argument("Enter category | color | place | date");
        int id = 1;
        for (const auto& entry : desk) if (entry.first >= id) id = entry.first + 1;
        auto r = parse({to_string(id), command, f[0], f[1], f[2], f[3], "0"});
        desk.emplace(id, r);
        save(desk, path);
        cout << "Saved ";
        show(r);
    } else if (command == "search" || command == "history") {
        int count = 0;
        for (const auto& [id, r] : desk) {
            if (bool(r.partner) != (command == "history")) continue;
            string text = r.category + " " + r.color + " " + r.place;
            if (lower(text).find(lower(rest)) == string::npos) continue;
            show(r);
            ++count;
        }
        cout << count << " report(s)\n";
    } else if (command == "match") {
        int id = number(rest);
        if (!desk.contains(id)) throw invalid_argument("Unknown report.");
        if (desk.at(id).partner) throw invalid_argument("Already returned.");
        auto ranked = matches(desk, id);
        if (ranked.empty()) cout << "No candidates.\n";
        for (auto m : ranked) {
            cout << m.score << " points  ";
            show(desk.at(m.id));
        }
    } else if (command == "return") {
        istringstream ids(rest);
        string a, b, extra;
        if (!(ids >> a >> b) || ids >> extra) throw invalid_argument("Use return ID ID.");
        int x = number(a), y = number(b);
        if (!desk.contains(x) || !desk.contains(y)) throw invalid_argument("Unknown report.");
        if (!eligible(desk.at(x), desk.at(y))) throw invalid_argument("Invalid return pair.");
        desk.at(x).partner = y;
        desk.at(y).partner = x;
        save(desk, path);
        cout << "Returned #" << x << " and #" << y << ".\n";
    } else throw invalid_argument("Unknown command.");
}

int main(int argc, char** argv) {
    try {
        if (argc > 2) throw runtime_error("Use ./findit [data-file]");
        fs::path path = argc == 2 ? argv[1] : "reports.db";
        Desk desk = load(path);
        cout << "FindIt | Campus lost and found\n"
             << "lost or found CATEGORY | COLOR | PLACE | YYYY-MM-DD\n"
             << "search [word]   match ID   history   quit\n"
             << "After verifying ownership in person, use return ID ID.\n";
        string line;
        while (cout << "> " && getline(cin,line)) {
            if (trim(line) == "quit") break;
            if (trim(line).empty()) continue;
            try { run(desk, path, line); }
            catch (const invalid_argument& e) { cout << "Error: " << e.what() << '\n'; }
        }
    } catch (const exception& e) {
        cerr << "Stopped: " << e.what() << '\n';
        return 1;
    }
}

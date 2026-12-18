#pragma once
#include <string>
#include <unordered_map>
#include <vector>

struct Report {
    int id;
    std::string side, category, color, place, date;
    int partner = 0; // Zero means open.
};

using Desk = std::unordered_map<int, Report>;
struct Match { int id, score; };

std::string lower(std::string text);
bool eligible(const Report& a, const Report& b);
std::vector<Match> matches(const Desk& desk, int id);

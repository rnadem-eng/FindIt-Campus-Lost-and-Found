#include "FindIt.h"
#include <cctype>
using namespace std;

string lower(string text) {
    for (char& c : text)
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return text;
}

bool eligible(const Report& a, const Report& b) {
    return !a.partner && !b.partner && a.side != b.side &&
           lower(a.category) == lower(b.category);
}

namespace {
    bool comesFirst(Match a, Match b) {
        if (a.score != b.score) return a.score > b.score;
        return a.id < b.id;
    }

    // Sort the half-open range [begin, end) using one shared buffer.
    void rankRange(vector<Match>& items, vector<Match>& buffer,
                   size_t begin, size_t end) {
        if (end - begin < 2) return;
        size_t mid = begin + (end - begin) / 2;
        rankRange(items, buffer, begin, mid);
        rankRange(items, buffer, mid, end);

        size_t left = begin, right = mid;
        for (size_t i = begin; i < end; ++i) {
            if (right == end || (left < mid && comesFirst(items[left], items[right])))
                buffer[i] = items[left++];
            else
                buffer[i] = items[right++];
        }
        for (size_t i = begin; i < end; ++i) items[i] = buffer[i];
    }
}

vector<Match> matches(const Desk& desk, int id) {
    const Report& target = desk.at(id);
    vector<Match> result;
    for (const auto& [key, candidate] : desk) {
        if (!eligible(target, candidate)) continue;
        int score = 40;
        if (lower(target.color) == lower(candidate.color)) score += 30;
        if (lower(target.place) == lower(candidate.place)) score += 20;
        if (target.date == candidate.date) score += 10;
        result.push_back({key, score});
    }
    vector<Match> buffer(result.size());
    rankRange(result, buffer, 0, result.size());
    return result;
}

#ifndef SUGGESTION_H
#define SUGGESTION_H

#include <string>

struct Suggestion {
    std::string word;
    double score;

    bool operator<(const Suggestion& other) const {
        return score < other.score;
    }
};

#endif // SUGGESTION_H
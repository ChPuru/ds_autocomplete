#include "InvertedIndex.h"
#include <algorithm>

void InvertedIndex::addDocument(const std::string& docId, const std::vector<std::string>& tokens) {
    for (const auto& token : tokens) {
        if (index.count(token)) {
            if (std::find(index[token].begin(), index[token].end(), docId) == index[token].end()) {
                index[token].push_back(docId);
            }
        } else {
            index[token] = {docId};
        }
    }
}

std::vector<std::string> InvertedIndex::find(const std::string& token) {
    if (index.count(token)) {
        return index[token];
    }
    return {};
}
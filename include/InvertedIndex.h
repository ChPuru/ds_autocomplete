#ifndef INVERTEDINDEX_H
#define INVERTEDINDEX_H

#include <string>
#include <vector>
#include <unordered_map>

class InvertedIndex {
public:
    void addDocument(const std::string& docId, const std::vector<std::string>& tokens);
    std::vector<std::string> find(const std::string& token);

private:
    std::unordered_map<std::string, std::vector<std::string>> index;
};

#endif // INVERTEDINDEX_H
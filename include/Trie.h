#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <unordered_map>

struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEndOfWord;
    int frequency;

    TrieNode() : isEndOfWord(false), frequency(0) {}
};

class Trie {
public:
    Trie();
    ~Trie();
    void insert(const std::string& word);
    TrieNode* findPrefixNode(const std::string& prefix);
    void collectWords(TrieNode* node, const std::string& currentPrefix, std::vector<std::string>& suggestions);
    int getFrequency(const std::string& word);

private:
    TrieNode* root;
    void destroy(TrieNode* node);
};

#endif // TRIE_H
#include "Trie.h"
Trie::Trie() {
root = new TrieNode();
}
Trie::~Trie() {
destroy(root);
}
void Trie::destroy(TrieNode* node) {
if (!node) return;
for (auto const& [key, val] : node->children) {
destroy(val);
}
delete node;
}
void Trie::insert(const std::string& word) {
TrieNode* current = root;
for (char c : word) {
if (current->children.find(c) == current->children.end()) {
current->children[c] = new TrieNode();
}
current = current->children[c];
}
current->isEndOfWord = true;
current->frequency++;
}
TrieNode* Trie::findPrefixNode(const std::string& prefix) {
TrieNode* current = root;
for (char c : prefix) {
if (current->children.find(c) == current->children.end()) {
return nullptr;
}
current = current->children[c];
}
return current;
}
void Trie::collectWords(TrieNode* node, const std::string& currentPrefix, std::vector<std::string>& suggestions) {
if (!node) return;
if (node->isEndOfWord) {
suggestions.push_back(currentPrefix);
}
for (auto const& [key, val] : node->children) {
collectWords(val, currentPrefix + key, suggestions);
}
}
int Trie::getFrequency(const std::string& word) {
TrieNode* node = findPrefixNode(word);
if (node && node->isEndOfWord) {
return node->frequency;
}
return 0;
}
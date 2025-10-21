#ifndef CIRCULARLINKEDLIST_H
#define CIRCULARLINKEDLIST_H

#include <string>
#include <vector>

struct StoryNode {
    std::string author;
    std::string content;
    StoryNode* next;

    StoryNode(std::string auth, std::string cont) : author(auth), content(cont), next(nullptr) {}
};

class CircularLinkedList {
public:
    CircularLinkedList();
    ~CircularLinkedList();
    void addStory(const std::string& author, const std::string& content);
    StoryNode* getHead() const;
    bool isEmpty() const;

private:
    StoryNode* head;
};

#endif // CIRCULARLINKEDLIST_H
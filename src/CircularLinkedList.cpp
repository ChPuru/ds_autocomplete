#include "CircularLinkedList.h"

CircularLinkedList::CircularLinkedList() : head(nullptr) {}

CircularLinkedList::~CircularLinkedList() {
    if (!head) return;
    StoryNode* current = head->next;
    while (current != head) {
        StoryNode* temp = current;
        current = current->next;
        delete temp;
    }
    delete head;
}

void CircularLinkedList::addStory(const std::string& author, const std::string& content) {
    StoryNode* newNode = new StoryNode(author, content);
    if (!head) {
        head = newNode;
        head->next = head;
    } else {
        StoryNode* tail = head;
        while (tail->next != head) {
            tail = tail->next;
        }
        tail->next = newNode;
        newNode->next = head;
    }
}

StoryNode* CircularLinkedList::getHead() const {
    return head;
}

bool CircularLinkedList::isEmpty() const {
    return head == nullptr;
}
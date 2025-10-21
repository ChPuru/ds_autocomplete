#ifndef AUTOCOMPLETESYSTEM_H
#define AUTOCOMPLETESYSTEM_H

#include "Trie.h"
#include "Graph.h"
#include "BST.h"
#include "CircularLinkedList.h"
#include "HistoryStack.h"
#include "UpdateQueue.h"
#include "LRUCache.h"
#include "InvertedIndex.h"
#include "UserProfile.h"
#include <vector>
#include <string>
#include <unordered_map>

class AutocompleteSystem {
public:
    AutocompleteSystem(const std::string& currentUsername);

    // Core Autocomplete
    std::vector<std::string> getSuggestions(const std::string& prefix);

    // User Management
    void addUser(const std::string& username, const std::string& displayName);
    std::optional<UserProfile> getUserProfile(const std::string& username);

    // Social Graph
    void addConnection(const std::string& user1, const std::string& user2);

    // Content & Hashtags
    void createPost(const std::string& author, const std::string& content);
    std::vector<std::string> findPostsByHashtag(const std::string& hashtag);

    // Stories
    void createStoriesFromFriends();
    CircularLinkedList& getStoryFeed();

    // History
    HistoryStack& getNavigationHistory();
    
    // BST
    std::vector<UserProfile> findUsersByUsernameRange(const std::string& start, const std::string& end);

    // Update Queue
    UpdateQueue updateQueue;
    void processUpdates();

private:
    std::string currentUser;
    Trie usernameTrie;
    Graph socialGraph;
    std::unordered_map<std::string, UserProfile> userDatabase;
    BST<UserProfile> userBST;
    LRUCache<std::string, UserProfile> profileCache;
    InvertedIndex hashtagIndex;
    CircularLinkedList storyFeed;
    HistoryStack navigationHistory;

    double calculateScore(const std::string& suggestion);
    std::vector<std::string> extractHashtags(const std::string& content);
};

#endif // AUTOCOMPLETESYSTEM_H
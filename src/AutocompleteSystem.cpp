#include "AutocompleteSystem.h"
#include "Suggestion.h"
#include <iostream>
#include <queue>
#include <sstream>
#include <algorithm> 
#include <cctype>    
#include <chrono>

AutocompleteSystem::AutocompleteSystem(const std::string& currentUsername)
    : currentUser(currentUsername), profileCache(10) { 
    navigationHistory.visit("Home");
}

void AutocompleteSystem::addUser(const std::string& username, const std::string& displayName) {
    long timestamp = std::chrono::system_clock::now().time_since_epoch().count();
    UserProfile profile(username, displayName, timestamp);
    userDatabase[username] = profile;
    usernameTrie.insert(username);
    userBST.insert(username, profile);
    socialGraph.addUser(username);
}

void AutocompleteSystem::addConnection(const std::string& user1, const std::string& user2) {
    socialGraph.addConnection(user1, user2);
}

std::optional<UserProfile> AutocompleteSystem::getUserProfile(const std::string& username) {
    auto cachedProfile = profileCache.get(username);
    if (cachedProfile) {
        std::cout << "(Retrieved " << username << " from cache)\n";
        return cachedProfile;
    }

    if (userDatabase.count(username)) {
        UserProfile profile = userDatabase.at(username);
        profileCache.put(username, profile);
        std::cout << "(Retrieved " << username << " from database and cached)\n";
        return profile;
    }

    return std::nullopt;
}

std::vector<std::string> AutocompleteSystem::getSuggestions(const std::string& prefix) {
    TrieNode* prefixNode = usernameTrie.findPrefixNode(prefix);
    if (!prefixNode) {
        return {};
    }

    std::vector<std::string> allMatches;
    usernameTrie.collectWords(prefixNode, prefix, allMatches);

    std::priority_queue<Suggestion> rankedSuggestions;
    for (const auto& match : allMatches) {
        double score = calculateScore(match);
        rankedSuggestions.push({match, score});
    }

    std::vector<std::string> topResults;
    int count = 0;
    while (!rankedSuggestions.empty() && count < 5) { 
        topResults.push_back(rankedSuggestions.top().word);
        rankedSuggestions.pop();
        count++;
    }
    return topResults;
}

double AutocompleteSystem::calculateScore(const std::string& suggestion) {
    double baseScore = usernameTrie.getFrequency(suggestion);
    int distance = socialGraph.getSocialDistance(currentUser, suggestion);

    if (distance == 0) return baseScore * 2.0;  
    if (distance == 1) return baseScore * 1.5;  
    if (distance == 2) return baseScore * 1.2;   
    return baseScore;                           
}

void AutocompleteSystem::createPost(const std::string& author, const std::string& content) {
    if (userDatabase.count(author)) {
        std::string postId = author + "_" + std::to_string(userDatabase[author].postIDs.size());
        userDatabase[author].postIDs.push_back(postId);

        std::vector<std::string> hashtags = extractHashtags(content);
        hashtagIndex.addDocument(postId, hashtags);
    }
}

std::vector<std::string> AutocompleteSystem::findPostsByHashtag(const std::string& hashtag) {
    return hashtagIndex.find(hashtag);
}

std::vector<std::string> AutocompleteSystem::extractHashtags(const std::string& content) {
    std::vector<std::string> hashtags;
    std::stringstream ss(content);
    std::string word;
    while (ss >> word) {
        if (word.length() > 1 && word[0] == '#') {
            std::string hashtag = word.substr(1);
            std::transform(hashtag.begin(), hashtag.end(), hashtag.begin(),
                           [](unsigned char c){ return std::tolower(c); });
            hashtags.push_back(hashtag);
        }
    }
    return hashtags;
}

void AutocompleteSystem::createStoriesFromFriends() {
    auto connections = socialGraph.getConnections(currentUser);
    for (const auto& friendUser : connections) {
        storyFeed.addStory(friendUser, "This is a story from " + friendUser);
    }
}

CircularLinkedList& AutocompleteSystem::getStoryFeed() {
    return storyFeed;
}

HistoryStack& AutocompleteSystem::getNavigationHistory() {
    return navigationHistory;
}

std::vector<UserProfile> AutocompleteSystem::findUsersByUsernameRange(const std::string& start, const std::string& end) {
    return userBST.findRange(start, end);
}

void AutocompleteSystem::processUpdates() {
    while (updateQueue.hasTasks()) {
        UpdateTask task = updateQueue.getNextTask();
        std::cout << "Processing task...\n";
    }
}
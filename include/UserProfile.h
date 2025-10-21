#ifndef USERPROFILE_H
#define USERPROFILE_H

#include <string>
#include <vector>

struct UserProfile {
    std::string username;
    std::string displayName;
    int followerCount;
    long joinTimestamp;
    std::vector<std::string> postIDs;

    UserProfile(std::string name = "", std::string display = "", long timestamp = 0)
        : username(name), displayName(display), followerCount(0), joinTimestamp(timestamp) {}
};

#endif // USERPROFILE_H
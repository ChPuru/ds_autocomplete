#ifndef DATALOADER_H
#define DATALOADER_H

#include "AutocompleteSystem.h"
#include <string>

class DataLoader {
public:
    static void loadData(AutocompleteSystem& system, const std::string& userFile, const std::string& connectionFile, const std::string& postFile);
};

#endif // DATALOADER_H
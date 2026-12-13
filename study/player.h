#pragma once

#include "NPC.h"
#include <memory>

class Player
{
private:
    std::unique_ptr<NPC> currentCharacter{nullptr};

public:
    void Create(std::unique_ptr<NPC> character);
    NPC* GetCharacter();
    void GetInfo();
    bool Save(const std::string& filename) const;
    bool Load(const std::string& filename);
};
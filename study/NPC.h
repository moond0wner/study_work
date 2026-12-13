#pragma once

#include <string>
#include <iosfwd>
#include "type_character.h"

class NPC
{
protected:
    std::string name{"npc"};
    unsigned int damage{2};
    unsigned int health{10};
    short lvl = 1;
    unsigned int armor = 5;

private:
    bool isEnemy = true;

public:
    virtual ~NPC() = default;

    unsigned int GetDamage();
    unsigned int GetHealth();
    void SetHealth(unsigned int health);

    virtual void GetInfo();
    virtual void Create();
    void LvlUp();
    void Recalculate();

    friend void TakeDamage(NPC* npc, unsigned int damage);

    bool operator==(const NPC &other) const;
    bool operator!=(const NPC &other) const;
    bool operator<(const NPC &other) const;
    bool operator>(const NPC &other) const;
    bool operator<=(const NPC &other) const;
    bool operator>=(const NPC &other) const;

    virtual void Save(std::ostream& out) const;
    virtual bool Load(std::istream& in);

    virtual TypeCharacter Class() const
    {
        return TypeCharacter::none;
    }
};

void TakeDamage(NPC *npc, unsigned int damage);
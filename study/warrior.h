#pragma once

#include "NPC.h"
#include "weapon.h"
#include <vector>
#include <string>

class Warrior : virtual public NPC
{
protected:
    short strength{21};
    std::vector<Weapon> weapons;
    void SaveWarrior(std::ostream& out) const;
    bool LoadWarrior(std::istream& in);

public:
    Warrior();
    Warrior(std::string name, unsigned int lvl = 1);
    ~Warrior() override;

    void Create() override;
    void GetInfo() override;
    Weapon& GetWeapon();
    void Recalculate();
    void SortWeapons();
    void BestWeapon();
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    TypeCharacter Class() const override
    {
     return TypeCharacter::warrior;
    }
};
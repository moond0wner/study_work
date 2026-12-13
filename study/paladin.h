#pragma once

#include "warrior.h"
#include "wizard.h"

class Paladin : public Warrior, public Wizard
{
public:
    Paladin();
    ~Paladin() override;

    void Create() override;
    void GetInfo() override;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    TypeCharacter Class() const override
    {
        return TypeCharacter::paladin;
    }
};
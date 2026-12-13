#include "wizard.h"
#include <iostream>
#include <ostream>
#include <istream>
#include <iomanip>
#include <cstddef>

using namespace std;

Wizard::Wizard()
{
    damage = 27;
    health = 21;
    armor = 10;
}

Wizard::Wizard(string name, unsigned int lvl)
{
    this->name = name;
    for (size_t i = 0; i < lvl - 1; i++)
    {
        LvlUp();
    }
    this->lvl = lvl;
}

Wizard::~Wizard()
{
    cout << name << " испускает дух" << endl;
}

void Wizard::Create()
{
    cout << "Вы создали Мага\nЗадайте имя игрока\n";
    cin >> name;

    LearnSpell();
}

void Wizard::GetInfo()
{
    NPC::GetInfo();
    cout << "Интеллект: " << intellect << endl;
}

Spell& Wizard::LearnSpell()
{
    if (spells.empty()) {
        Spell spell;
        spell.damage = 1;
        spell.name = "Вспышка";
        spells.push_back(spell);

        cout << name << " изучил заклинание " << spells[0].name << endl;
        cout << "Добавка к урона = " << spells[0].damage << endl;
    }

    return spells.back();
}

void Wizard::Recalculate()
{
    damage += (1 + lvl * intellect * 0.1);
    health += (1 + lvl * intellect * 0.1);
    armor += (1 + lvl * intellect * 0.1);
}

void Wizard::SaveWizard(std::ostream& out) const
{
    out << intellect << '\n';
    out << spells.size() << '\n';
    for (const Spell& spell: spells)
    {
        out << quoted(spell.name) << ' '
            << spell.damage << ' '
            << static_cast<int>(spell.quality) << '\n';
    }
}

bool Wizard::LoadWizard(std::istream& in)
{
    std::size_t count = 0;
    if (!(in >> intellect >> count) || count > 1000)
    {
        return false;
    }
    spells.clear();
    for (std::size_t i = 0; i < count; ++i)
    {
        Spell spell;
        int quality = 0;
        if (!(in >> quoted(spell.name) >> spell.damage >> quality))
        {
            return false;
        }
        if (quality < 0 || quality > 5) // 0 то есть none может быть допустимым для оружия как обозначающее его отсутствие
        {
            return false;
        }
        spell.quality = static_cast<WeaponQuality>(quality);
        spells.push_back(spell);
    }
    return true;
}

void Wizard::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWizard(out);
}
bool Wizard::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWizard(in);
}
#include "warrior.h"
#include <iostream>
#include <algorithm>
#include <ostream>
#include <istream>
#include <iomanip>
#include <cstddef>

using namespace std;

Warrior::Warrior()
{
    damage = 20;
    health = 30;
    armor = 15;
}

Warrior::Warrior(string name, unsigned int lvl)
{
    this->name = name;
    for (size_t i = 0; i < lvl - 1; i++)
    {
        LvlUp();
    }
    this->lvl = lvl;
}

Warrior::~Warrior()
{
    cout << name << " пал смертью храбрых" << endl;
}

void Warrior::Create()
{
    cout << "Вы создали война\nЗадайте имя игрока\n";
    cin >> name;

    GetWeapon();
}

void Warrior::GetInfo()
{
    NPC::GetInfo();
    cout << "Сила " << strength << endl;
}

Weapon& Warrior::GetWeapon()
{
    if (weapons.empty()) {
        Weapon weapon;
        weapon.damage = 1;
        weapon.name = "Кулаки";
        weapons.push_back(weapon);

        cout << name << " взял в руки оружие " << weapons[0].name << endl;
        cout << "Добавка к урона = " << weapons[0].damage << endl;
    }

    return weapons.back();
}

void Warrior::Recalculate()
{
    damage += (1 + lvl * strength * 0.1);
    health += (1 + lvl * strength * 0.1);
    armor += (1 + lvl * strength * 0.1);
}

void Warrior::SortWeapons()
{
    sort(weapons.begin(), weapons.end(), [](const Weapon& a, const Weapon& b) {
        return a < b; 
    });
}

void Warrior::BestWeapon()
{
    if (!weapons.empty())
    {
        auto bestWeapon = std::max_element(weapons.begin(), weapons.end(), [](const Weapon& a, const Weapon& b) {
            return a < b; 
        });

        if (bestWeapon != weapons.end())
        {
            cout << "Лучшее оружие: " << bestWeapon->name << ", Урон: " << bestWeapon->damage << ", Качество: " << static_cast<int>(bestWeapon->quality) << endl;
        }
    }
}

void Warrior::SaveWarrior(std::ostream& out) const
{
    out << strength << '\n';
    out << weapons.size() << '\n';
    for (const Weapon& weapon : weapons)
    {
        out << std::quoted(weapon.name) << ' '
            << weapon.damage << ' '
            << static_cast<int>(weapon.quality) << '\n';
    }
}

bool Warrior::LoadWarrior(std::istream& in)
{
    std::size_t count = 0;
    if (!(in >> strength >> count) || count > 1000)
    {
        return false;
    }
    weapons.clear();
    for (std::size_t i = 0; i < count; ++i)
    {
        Weapon weapon;
        int quality = 0;
        if (!(in >> std::quoted(weapon.name) >> weapon.damage >> quality))
        {
            return false;
        }
        if (quality < 0 || quality > 5) // 0 то есть none может быть допустимым для оружия как обозначающее его отсутствие
        {
            return false;
        }
        weapon.quality = static_cast<WeaponQuality>(quality);
        weapons.push_back(weapon);
    }
    return true;
}

void Warrior::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWarrior(out);
}
bool Warrior::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWarrior(in);
}
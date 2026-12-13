#include "paladin.h"
#include <iostream>

using namespace std;

Paladin::Paladin()
{
    intellect = 25;
    strength = 19;
    health = 25;
    damage = 25;
}

Paladin::~Paladin()
{
    cout << "Отправляется к праотцам" << endl;
}

void Paladin::Create()
{
    cout << "Вы создали Паладина\nЗадайте имя игрока\n";
    cin >> name;

    LearnSpell();
    GetWeapon();
}

void Paladin::GetInfo()
{
    NPC::GetInfo();
    cout << "Сила: " << strength << endl;
    cout << "Интеллект: " << intellect << endl;
}

void Paladin::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWarrior(out);
    SaveWizard(out);
}

bool Paladin::Load(std::istream& in)
{
    return NPC::Load(in)
        && LoadWarrior(in)
        && LoadWizard(in);
}
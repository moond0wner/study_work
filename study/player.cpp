#include "player.h"
#include <utility>
#include <fstream>
#include "character_factory.h"

using namespace std;

const string FORMAT_VERSION = "AGRARNII_SAVE_V1";

void Player::Create(unique_ptr<NPC> character)
{
    currentCharacter = move(character);
    currentCharacter->Create();
}

NPC* Player::GetCharacter()
{
    return currentCharacter.get();
}

void Player::GetInfo()
{
    if (currentCharacter)
    {
        currentCharacter->GetInfo();
    }
}

const string SAVE_FOLDER = "../study/";

bool Player::Save(const std::string& filename) const
{
    if (!currentCharacter)
    {
        return false;
    }

    std::ofstream file(SAVE_FOLDER+filename, std::ios::trunc);
    if (!file)
    {
        return false;
    }
    file << FORMAT_VERSION << '\n';
    file << static_cast<int>(currentCharacter->Class()) << '\n';
    currentCharacter->Save(file);

    file.close();
    return static_cast<bool>(file);
}

bool Player::Load(const std::string& filename)
{
    std::ifstream file(SAVE_FOLDER+filename);
    if (!file)
    {
        return false;
    }

    std::string version;
    int type = 0;
    if (!(file >> version >> type))
    {
        return false;
    }

    if (version != FORMAT_VERSION)
    {
        return false;
    }

    if (type != static_cast<int>(TypeCharacter::warrior)
        && type != static_cast<int>(TypeCharacter::wizard)
        && type != static_cast<int>(TypeCharacter::paladin))
    {
        return false;
    }

    auto hero = CreateCharacter(static_cast<TypeCharacter>(type));
    if (!hero)
    {
        return false;
    }
    if (!hero->Load(file))
    {
        return false;
    }
    currentCharacter = std::move(hero);
    return true;
}
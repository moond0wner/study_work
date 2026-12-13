#include <iostream>
#include <memory>
#include <limits>
#include "player.h"
#include "type_character.h"
#include "weapon_qualitiy.h"
#include "game_state.h"
#include "character_factory.h"
#include "paladin.h"

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

using namespace std;

void ClearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void WaitEnter() {
    cout << "\nНажмите Enter, чтобы продолжить...";
    ClearInput();
    string dummy;
    getline(cin, dummy);
 
}

void PrintMenu() {
    cout << "\n\tМеню:\n";
    cout << "1. Создать героя\n";
    cout << "2. Сюжет\n";
    cout << "3. Характеристики\n";
    cout << "4. Сохранить игру" << endl;
    cout << "5. Загрузить игру" << endl;
    cout << "6. Выход" << endl;
    cout << "Выберите действие: ";
}

bool CreatePlayer(Player &player) {
    short choice = 0; 
    
    cout << "Присядь, путник, к нашему костру.\n";
    cout << "Поведай, кто ты и каким путем идешь по этому миру?\n";
    cout << "\t1 - Воин\n";
    cout << "\t2 - Маг\n";
    cout << "\t3 - Паладин\n\n";
    cout << "Твой выбор: ";

    if (!(cin >> choice)) {
        ClearInput();
        cout << "Ошибка: неверный ввод\n";
        return false;
    }

    if (choice < 1 || choice > 3) {
        ClearInput();
        cout << "Таких героев еще не было в наших краях...\n";
        return false;
    }

    auto playerChoice = static_cast<TypeCharacter>(choice);
    auto newCharacter = CreateCharacter(playerChoice);
    if (!newCharacter) {
        cout << "Таких героев еще не было в наших краях...\n";
        return false;
    }

    player.Create(move(newCharacter));

    cout << "\nНастало время выбрать, каким качеством обладает твое снаряжение.\n";
    cout << "\t1 - обычное\n";
    cout << "\t2 - необычное\n";
    cout << "\t3 - редкое\n";
    cout << "\t4 - эпическое\n";
    cout << "\t5 - легендарное\n";
    cout << "Так выбери же: ";

    if (!(cin >> choice)) {
        ClearInput();
        cout << "Ошибка: неверный ввод\n";
        return false;
    }

    if (choice < 1 || choice > 5) {
        ClearInput();
        cout << "Такого качества не существует в этом мире\n";
        return false;
    }

    switch (static_cast<WeaponQuality>(choice)) {
        case WeaponQuality::common:
            cout << "Ты выбрал обычное оружие. Ничего особенного\n";
            break;
        case WeaponQuality::uncommon:
            cout << "Ты выбрал необычное оружие. Слегка светится в темноте\n";
            break;
        case WeaponQuality::rare:
            cout << "Ты выбрал редкое оружие. О нем ходят слухи в тавернах, такое ведь не везде достанешь\n";
            break;
        case WeaponQuality::epic:
            cout << "Ты выбрал эпическое оружие. Создано искусным мастером\n";
            break;
        case WeaponQuality::legendary:
            cout << "Ты выбрал легендарное оружие. Оружие богов\n";
            break;
    }


    cout << "\nВот кто встал на твой путь:\n";
    player.GetInfo();
    WaitEnter();
    
    return true;
}


int main()
{
    // Player player;
    // GameState state = GameState::MainMenu;

    // int choicedClass = 0;
    // const char* classes[] = {"Warrior", "Wizard", "Paladin"};
    // const TypeCharacter characterValues[] = {
    //     TypeCharacter::warrior, TypeCharacter::wizard, TypeCharacter::paladin
    // };

    // const int ARRAY_SIZE = sizeof(characterValues) / sizeof(characterValues[0]);

    // sf::RenderWindow window(sf::VideoMode({ 1000,700 }), "Study work");
    // window.setFramerateLimit(60);

    // if (!ImGui::SFML::Init(window))
    // {
    //     return 1;
    // }
    // sf::Clock clock;


    // while (window.isOpen() && state != GameState::Exit)
    // {
    //     while (const auto event = window.pollEvent())
    //     {
    //         ImGui::SFML::ProcessEvent(window, *event);
    //         if (event->is<sf::Event::Closed>())
    //         {
    //             state = GameState::Exit;
    //             break;
    //         }
    //     }
    //     if (state == GameState::Exit)
    //     {
    //         break;
    //     }
    //     ImGui::SFML::Update(window, clock.restart());
        
    //     switch (state)
    //     {
    //         case GameState::MainMenu:
    //         {
    //             ImGui::Begin("Main Menu");
    //             ImGui::Text("Select a button");
    //             ImGui::Separator();
    //             if (ImGui::Button("Create chatacter"))
    //             {
    //                 state = GameState::CharacterCreation;
    //             }
    //             if (ImGui::Button("Story"))
    //             {
    //                 state = GameState::Story;
    //             }
    //             if (ImGui::Button("Character info"))
    //             {
    //                 state = GameState::CharacterInfo;
    //             }
    //             if (ImGui::Button("Exit"))
    //             {
    //                 state = GameState::Exit;
    //             }
    //             ImGui::End();
    //             break;
    //         }
    //         case GameState::CharacterCreation:
    //         {
    //             ImGui::Begin("Character creation");
    //             ImGui::Combo("Class", &choicedClass, classes, ARRAY_SIZE);
    //             ImGui::Text("Select your class:");
    //             ImGui::Separator();

    //             static char nameBuffer[128] = ""; 
    //             ImGui::InputText("Name", nameBuffer, sizeof(nameBuffer));

    //             if (ImGui::Button("Create"))
    //             {
    //                 if (strlen(nameBuffer) > 0) 
    //                 {
    //                     auto newHero = CreateCharacter(characterValues[choicedClass]);
    //                     if (newHero)
    //                     {   
    //                         player.Create(std::move(newHero)); // нужно убирать консольный ввод 
                        
    //                         state = GameState::MainMenu; 
    //                     }
    //                 }
    //             }

    //             //возврат в основное меню - ДЗ
    //             if (ImGui::Button("Back to Menu"))
    //             {
    //                 state = GameState::MainMenu;
    //             }
    //             ImGui::End();
    //             break;
    //         }
    //     default:
    //         break;
    //     }
        

    //     window.clear(sf::Color(30, 30, 40));
    //     ImGui::SFML::Render(window);
    //     window.display();
    // }
    // ImGui::SFML::Shutdown();


    Player player;
    GameState state = GameState{GameState::MainMenu};

    
    short choice = 0;

    while (state != GameState::Exit) {
        switch (state) {
            case GameState::MainMenu:
                PrintMenu();
                
                if (!(cin >> choice)) {
                    ClearInput();
                    cout << "Ошибка: неверный ввод\n";
                    break;
                }

                switch (choice) {
                    case 1:
                        state = GameState::CharacterCreation;
                        break;
                    case 2:
                        state = GameState::Story;
                        break;
                    case 3:
                        state = GameState::CharacterInfo;
                        break;
                    case 4:
                        {
                            if (player.Save("save.txt"))
                                cout << "Игра сохранена!" << endl;
                            else
                                cout << "Ошибка сохранения!" << endl;
                            WaitEnter();
                            break;
                        }
                    case 5:
                        {
                            if (player.Load("save.txt"))
                                cout << "Игра загружена!" << endl;
                            else
                                cout << "Ошибка загрузки!" << endl;
                            WaitEnter();
                            break;
                        }
                    case 6: 
                        state = GameState::Exit;
                        break;
                    default:
                        cout << "Ошибка: неверный пункт меню! Введите 1, 2 или 3\n";
                        break;
                }
                break;
             case GameState::CharacterCreation:
                if (!CreatePlayer(player)) {
                    cout << "Попробуйте создать заново\n\n";
                } else { 
                    state = GameState::MainMenu;
                }
                break;
             case GameState::Story:
                    cout << "\t\tСюжет:\n";
                    cout << "Путник поднялся с места, поправил экипировку и направился к заброшенным руинам.\n";
                    cout << "Впереди завывал холодный ветер, предвещая скорую схватку с порождениями тьмы...\n";
                    WaitEnter();
                    state = GameState::MainMenu;
                    break;
            case GameState::CharacterInfo:
                if (player.GetCharacter() == nullptr) {
                    cout << "Сначала создайте персонажа\n";
                } else {
                    cout << "\t\tХарактеристики:\n";
                    player.GetInfo();
                }
                WaitEnter();
                state = GameState::MainMenu;
                break;
            case GameState::Exit:
                break;
        }
    }
}
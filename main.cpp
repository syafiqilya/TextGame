#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

struct Stats { // 4. Capitalized to avoid colliding with 'stats' member variable
    int MaxHP;
    int MaxMana;
    int intelegence;
    int attack;
};

class item {
    string name;
    Stats bonus;
};

class character {
public:
    string name;
    Stats stats;
    int hp;
    int mana;

    // 2. Added TakeDamage so player.TakeDamage() compiles
    void TakeDamage(int damage) {
        if (damage <= 0) {
            return;
        }
        hp = max(0, hp - damage);
    }
};

class enemy {
public:
    string name;
    Stats stats;
    int hp;
    int mana;

    void TakeDamage(int damage) {
        if (damage <= 0) {
            return;
        }
        hp = max(0, hp - damage);
    }
};

int main() {
    string usn;
    character player;
    cout << " enter character name ; ";
    getline(cin, usn);
    player.name = usn;
    player.stats = {100, 200, 20, 10};
    player.hp = player.stats.MaxHP;
    player.mana = player.stats.MaxMana;
    cout << player.name << " |HP " << player.hp << " |Mana " << player.mana
         << "|attack " << player.stats.attack << "|Intelegence " << player.stats.intelegence << "\n";

    enemy slime;
    slime.name = "Slime"; // Added so slime.name isn't blank
    slime.stats = {200, 10, 20, 4};
    slime.hp = slime.stats.MaxHP;
    slime.mana = slime.stats.MaxMana;
    cout << "you encounter a slime!!" << "\n"
         << "|HP " << slime.stats.MaxHP << " |attack " << slime.stats.attack;
    cout << "\n" << "type 'attack' to attack, and 'heal' to heal\n";

    while (player.hp > 0 && slime.hp > 0) {
        cout << "\nbattle encounter\n";
        cout << player.name << " HP: " << player.hp << "/" << player.stats.MaxHP
             << " | " << slime.name << " HP: " << slime.hp << "/" << slime.stats.MaxHP << "\n";
        string user_input;
        getline(cin, user_input);

        // 1. Changed '=' to '==' and added quotes around "attack" and "heal"
        if (user_input == "attack") {
            slime.TakeDamage(player.stats.attack);
            cout << " attacked slime, dealing " << player.stats.attack << " damage" << "\n";
            cout << " slime hp " << slime.hp << "\n";
        }
        else if (user_input == "heal" && player.mana >= 10) {
            player.hp = min(player.stats.MaxHP, player.hp + 15);
            player.mana = player.mana - 10;
            cout << "consume 10 mana, heal 15 hp \n";
            cout << "current hp " << player.hp << " current mana " << player.mana << "\n";
        }
        else if (user_input == "heal" && player.mana < 10) {
            cout << "mana empty \n";
            continue;
        }
        else {
            cout << "false input, retry \n";
            continue;
        }

        if (slime.hp == 0) {
            cout << "\n" << slime.name << " has been defeated!\n";
            break;
        }

        player.TakeDamage(slime.stats.attack);
        cout << "slime attacks you for " << slime.stats.attack << " damage!\n";

        if (slime.hp < 50 && slime.mana == 10) {
            slime.hp = min(slime.stats.MaxHP, slime.hp + 50);
            slime.mana = 0;
            cout << " slime in critical condition, heal 50 hp \n";
        }
        if (player.hp == 0) {
            cout << "game over \n";
        }
    }

    cout << "\nPress Enter to exit...";
    cin.get();
    return 0;
} // 3. Removed extra closing brace

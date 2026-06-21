//
// Created for ZOOrk Part 2.
//

#include "Door.h"
#include "Player.h"

#include <iostream>
#include <utility>

Door::Door(const std::string &n, const std::string &d, Room* from, Room* to, std::string requiredItem)
        : Passage(n, d, from, to), locked(true), requiredItem(std::move(requiredItem)) {}

void Door::createDoor(Room* from, Room* to, const std::string &direction,
                      const std::string &requiredItem, bool bidirectional = true) {
    std::string doorName = from->getName() + "_to_" + to->getName();
    auto door1 = std::make_shared<Door>(doorName, "A heavy locked door.", from, to, requiredItem);
    from->addPassage(direction, door1);
    if (bidirectional) {
        std::string doorName2 = to->getName() + "_to_" + from->getName();
        auto door2 = std::make_shared<Door>(doorName2, "A heavy locked door.", to, from, requiredItem);
        to->addPassage(oppositeDirection(direction), door2);
    }
}

bool Door::canPass(Player* player) {
    if (!locked) {
        return true;
    }

    if (player->getItem(requiredItem)) {
        locked = false;
        std::cout << "You unlock the door with the " << requiredItem << ".\n";
        return true;
    }

    std::cout << "The door is locked. It looks like it needs a " << requiredItem << ".\n";
    return false;
}

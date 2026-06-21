//
// Created by Richard Skarbez on 5/7/23.
//

#include "Character.h"

#include <utility>

Character::Character(const std::string &n, const std::string &d) : GameObject(n, d) {}

void Character::addItem(std::shared_ptr<Item> item) {
    inventory.push_back(std::move(item));
}

std::shared_ptr<Item> Character::removeItem(const std::string &itemName) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if ((*it)->getName() == itemName) {
            std::shared_ptr<Item> found = *it;
            inventory.erase(it);
            return found;
        }
    }
    return nullptr;
}

std::shared_ptr<Item> Character::getItem(const std::string &itemName) {
    for (const auto &item : inventory) {
        if (item->getName() == itemName) {
            return item;
        }
    }
    return nullptr;
}

std::vector<std::shared_ptr<Item>> Character::getInventory() const {
    return inventory;
}

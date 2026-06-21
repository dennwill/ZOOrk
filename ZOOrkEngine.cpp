//
// Created by Richard Skarbez on 5/7/23.
//

#include "ZOOrkEngine.h"

#include <algorithm>
#include <utility>

ZOOrkEngine::ZOOrkEngine(std::shared_ptr<Room> start) {
    player = Player::instance();
    player->setCurrentRoom(start.get());
    player->getCurrentRoom()->enter();
}

void ZOOrkEngine::run() {
    while (!gameOver) {
        std::cout << "> ";

        std::string input;
        std::getline(std::cin, input);

        std::vector<std::string> words = tokenizeString(input);
        std::string command = words[0];
        std::vector<std::string> arguments(words.begin() + 1, words.end());

        if (command == "go") {
            handleGoCommand(arguments);
        } else if ((command == "look") || (command == "inspect")) {
            handleLookCommand(arguments);
        } else if ((command == "take") || (command == "get")) {
            handleTakeCommand(arguments);
        } else if (command == "drop") {
            handleDropCommand(arguments);
        } else if ((command == "inventory") || (command == "i")) {
            handleInventoryCommand(arguments);
        } else if (command == "quit") {
            handleQuitCommand(arguments);
        } else {
            std::cout << "I don't understand that command.\n";
        }

        checkWinCondition();
    }
}

void ZOOrkEngine::checkWinCondition() {
    if (gameOver) {
        return;
    }

    bool atExit = player->getCurrentRoom()->getName() == "forest-clearing";
    bool hasCrown = player->getItem("golden crown") != nullptr;

    if (atExit && hasCrown) {
        std::cout << "\nYou emerge from the gatehouse into the sunlit clearing, the golden\n"
                     "crown of the Sunken Keep clutched tight. The forest seems to exhale\n"
                     "around you. The treasure is yours, and you have lived to carry it home.\n\n"
                     "*** You have won! ***\n";
        gameOver = true;
    }
}

void ZOOrkEngine::handleGoCommand(std::vector<std::string> arguments) {
    std::string direction;
    if (arguments[0] == "n" || arguments[0] == "north") {
        direction = "north";
    } else if (arguments[0] == "s" || arguments[0] == "south") {
        direction = "south";
    } else if (arguments[0] == "e" || arguments[0] == "east") {
        direction = "east";
    } else if (arguments[0] == "w" || arguments[0] == "west") {
        direction = "west";
    } else if (arguments[0] == "u" || arguments[0] == "up") {
        direction = "up";
    } else if (arguments[0] == "d" || arguments[0] == "down") {
        direction = "down";
    } else {
        direction = arguments[0];
    }

    Room* currentRoom = player->getCurrentRoom();
    auto passage = currentRoom->getPassage(direction);
    if (!passage->canPass(player)) {
        return;                       // door blocked; message already printed
    }
    player->setCurrentRoom(passage->getTo());
    passage->enter();
}

void ZOOrkEngine::handleLookCommand(std::vector<std::string> arguments) {
    Room* currentRoom = player->getCurrentRoom();

    if (arguments.empty()) {
        std::cout << currentRoom->getDescription() << "\n";

        auto items = currentRoom->getItems();
        if (!items.empty()) {
            std::cout << "You can see:\n";
            for (const auto &item : items) {
                std::cout << " - " << item->getName() << "\n";
            }
        }
        return;
    }

    std::string target = joinArguments(arguments);

    // check the room first, then fall back to the inventory
    auto item = currentRoom->getItem(target);
    if (!item) {
        item = player->getItem(target);
    }

    if (item) {
        std::cout << item->getDescription() << "\n";
    } else {
        std::cout << "You don't see any " << target << " here.\n";
    }
}

void ZOOrkEngine::handleTakeCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Take what?\n";
        return;
    }

    std::string target = joinArguments(arguments);
    Room* currentRoom = player->getCurrentRoom();

    auto item = currentRoom->removeItem(target);
    if (item) {
        player->addItem(item);
        std::cout << "You take the " << item->getName() << ".\n";
    } else {
        std::cout << "There is no " << target << " here to take.\n";
    }
}

void ZOOrkEngine::handleDropCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Drop what?\n";
        return;
    }

    std::string target = joinArguments(arguments);
    Room* currentRoom = player->getCurrentRoom();

    auto item = player->removeItem(target);
    if (item) {
        currentRoom->addItem(item);
        std::cout << "You drop the " << item->getName() << ".\n";
    } else {
        std::cout << "You aren't carrying a " << target << ".\n";
    }
}

void ZOOrkEngine::handleInventoryCommand(std::vector<std::string> arguments) {
    auto inventory = player->getInventory();
    if (inventory.empty()) {
        std::cout << "You are carrying nothing.\n";
        return;
    }

    std::cout << "You are carrying:\n";
    for (const auto &item : inventory) {
        std::cout << " - " << item->getName() << "\n";
    }
}

void ZOOrkEngine::handleQuitCommand(std::vector<std::string> arguments) {
    std::string input;
    std::cout << "Are you sure you want to QUIT?\n> ";
    std::cin >> input;
    std::string quitStr = makeLowercase(input);

    if (quitStr == "y" || quitStr == "yes") {
        gameOver = true;
    }
}

std::vector<std::string> ZOOrkEngine::tokenizeString(const std::string &input) {
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string token;

    while (std::getline(ss, token, ' ')) {
        tokens.push_back(makeLowercase(token));
    }

    return tokens;
}

std::string ZOOrkEngine::joinArguments(const std::vector<std::string> &arguments) {
    std::string result;
    for (size_t i = 0; i < arguments.size(); ++i) {
        if (i > 0) {
            result += " ";
        }
        result += arguments[i];
    }
    return result;
}

std::string ZOOrkEngine::makeLowercase(std::string input) {
    std::string output = std::move(input);
    std::transform(output.begin(), output.end(), output.begin(), ::tolower);

    return output;
}

//
// A Door is a Passage that stays locked until the player carries the right key.
//

#ifndef ZOORK_DOOR_H
#define ZOORK_DOOR_H

#include "Passage.h"
#include <string>

class Player;

class Door : public Passage {
public:
    Door(const std::string &, const std::string &, Room*, Room*, std::string requiredItem);

    static void createDoor(Room*, Room*, const std::string &direction,
                           const std::string &requiredItem, bool bidirectional);

    bool canPass(Player*) override;

protected:
    bool locked;
    std::string requiredItem;
};

#endif //ZOORK_DOOR_H

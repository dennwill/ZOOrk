#include "RoomDefaultEnterCommand.h"
#include "Passage.h"
#include "Player.h"
#include "Room.h"
#include "Item.h"
#include "Door.h"
#include "ZOOrkEngine.h"


int main() {
    auto forestClearing = std::make_shared<Room>("forest-clearing",
        "You stand in a sunlit clearing ringed by ancient pines. A worn path leads north toward a crumbling gatehouse, and the forest deepens to the east.");

    auto ancientOak = std::make_shared<Room>("ancient-oak",
        "A colossal oak dominates this part of the forest. Something glints among its gnarled roots.");

    auto gatehouse = std::make_shared<Room>("gatehouse",
        "The skeletal arch of a ruined gatehouse looms here. The portcullis is long rusted open. The clearing lies south; a courtyard opens to the north.");

    auto courtyard = std::make_shared<Room>("courtyard",
        "A weed-choked courtyard, open to the grey sky. Doorways lead off in several directions: the great hall north, an armory east, and a kitchen west.");

    auto greatHall = std::make_shared<Room>("great-hall",
        "A vast hall with a collapsed roof. A throne sits at the far end, and a dark stairwell spirals downward. A small chapel adjoins to the east.");

    auto armory = std::make_shared<Room>("armory",
        "Rusted weapon racks line the walls of this cramped armory. Most have rotted away, but a few items remain.");

    auto kitchen = std::make_shared<Room>("kitchen",
        "A soot-blackened kitchen. A great hearth, cold for centuries, yawns in one wall.");

    auto chapel = std::make_shared<Room>("chapel",
        "A quiet stone chapel. Faded murals of forgotten saints watch from the walls.");

    auto spiralStairs = std::make_shared<Room>("spiral-stairs",
        "A tight spiral of slick stone steps. They climb up toward the great hall and descend into darkness below.");

    auto dungeonCell = std::make_shared<Room>("dungeon-cell",
        "A dank dungeon cell. Iron manacles hang from the walls. A heavy locked door bars the way east.");

    auto treasureVault = std::make_shared<Room>("treasure-vault",
        "Ankle-deep water fills this vaulted chamber. Despite the ruin, the glint of old treasure survives here.");

    auto watchtower = std::make_shared<Room>("watchtower",
        "The top of a half-fallen watchtower. From here you can see the whole forest. The stairs lead back down to the courtyard.");

    Passage::createBasicPassage(forestClearing.get(), ancientOak.get(), "east", true);
    Passage::createBasicPassage(forestClearing.get(), gatehouse.get(), "north", true);
    Passage::createBasicPassage(gatehouse.get(), courtyard.get(), "north", true);
    Passage::createBasicPassage(courtyard.get(), greatHall.get(), "north", true);
    Passage::createBasicPassage(courtyard.get(), armory.get(), "east", true);
    Passage::createBasicPassage(courtyard.get(), kitchen.get(), "west", true);
    Passage::createBasicPassage(courtyard.get(), watchtower.get(), "up", true);
    Passage::createBasicPassage(greatHall.get(), chapel.get(), "east", true);
    Passage::createBasicPassage(greatHall.get(), spiralStairs.get(), "down", true);
    Passage::createBasicPassage(spiralStairs.get(), dungeonCell.get(), "down", true);
    Door::createDoor(dungeonCell.get(), treasureVault.get(), "east", "rusty key", true);

    // item names must be lowercase or the parser won't match them
    ancientOak->addItem(std::make_shared<Item>("rusty key",
        "A small iron key, orange with rust but still sound. It might fit an old lock."));
    armory->addItem(std::make_shared<Item>("sword",
        "A surprisingly well-preserved longsword. Its edge still holds a dull gleam."));
    armory->addItem(std::make_shared<Item>("shield",
        "A dented round shield bearing a faded crest of a sunken tower."));
    kitchen->addItem(std::make_shared<Item>("brass lantern",
        "A battered brass lantern. With it, the dark below might be bearable."));
    chapel->addItem(std::make_shared<Item>("silver chalice",
        "A tarnished silver chalice, heavy and cold to the touch."));
    dungeonCell->addItem(std::make_shared<Item>("bone",
        "A long, yellowed bone. Best not to wonder whose it was."));
    treasureVault->addItem(std::make_shared<Item>("golden crown",
        "A magnificent golden crown set with sapphires. The treasure of the Sunken Keep."));

    ZOOrkEngine zoork(forestClearing);

    zoork.run();

    return 0;
}

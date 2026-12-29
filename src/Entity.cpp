#include "Entity.h"

void updatePresence(Entity& e) {
    e.presence = (e.str + e.dex + e.intel) / 6;
}
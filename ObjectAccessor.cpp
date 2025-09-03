#include "ObjectAccessor.h"
#include <stdexcept>

// Singleton instance
ObjectAccessor& ObjectAccessor::instance() {
    static ObjectAccessor instance;
    return instance;
}

void ObjectAccessor::addPlayer(std::shared_ptr<Player> player) {
    if (!player) return;
    int id = player->getId();
    players[id] = player;
}

void ObjectAccessor::removePlayer(int playerId) {
    players.erase(playerId);
}

std::shared_ptr<Player> ObjectAccessor::getPlayer(int playerId) {
    auto it = players.find(playerId);
    if (it != players.end())
        return it->second;
    return nullptr;
}

bool ObjectAccessor::hasPlayer(int playerId) const {
    return players.find(playerId) != players.end();
}

size_t ObjectAccessor::getPlayerCount() const {
    return players.size();
}

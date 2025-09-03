#ifndef OBJECT_ACCESSOR_H
#define OBJECT_ACCESSOR_H

#include <unordered_map>
#include <memory>
#include "Player.h"

class ObjectAccessor {
public:
    // Singleton pattern
    static ObjectAccessor& instance();

    // Player management
    void addPlayer(std::shared_ptr<Player> player);
    void removePlayer(int playerId);
    std::shared_ptr<Player> getPlayer(int playerId);

    // Utility
    bool hasPlayer(int playerId) const;
    size_t getPlayerCount() const;

private:
    // Private ctor for singleton
    ObjectAccessor() = default;
    ObjectAccessor(const ObjectAccessor&) = delete;
    ObjectAccessor& operator=(const ObjectAccessor&) = delete;

    std::unordered_map<int, std::shared_ptr<Player>> players;
};

#endif // OBJECT_ACCESSOR_H

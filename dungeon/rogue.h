#pragma once

#include "dungeon.h"

#include <queue>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

const Room* FindFinalRoom(const Room* starting_room) {
    if (starting_room == nullptr) {
        return nullptr;
    }

    std::unordered_set<const Room*> is_visited;
    std::unordered_set<std::string> keys;
    std::queue<const Room*> procc;
    std::vector<std::pair<const Room*, Door*>> blck;

    is_visited.insert(starting_room);
    procc.push(starting_room);

    while (true) {
        bool flag = false;

        while (!procc.empty()) {
            const Room* room = procc.front();
            procc.pop();

            if (room->IsFinal()) {
                return room;
            }

            for (size_t i = 0; i < room->NumKeys(); ++i) {
                keys.insert(room->GetKey(i));
            }

            for (size_t i = 0; i < room->NumDoors(); ++i) {
                Door* door = room->GetDoor(i);
                if (door->IsOpen()) {
                    const Room* next = door->GoThrough();
                    if (is_visited.insert(next).second) {
                        procc.push(next);
                        flag = true;
                    }
                } else {
                    blck.emplace_back(room, door);
                }
            }
        }

        std::vector<std::pair<const Room*, Door*>> s_blck;
        for (auto& [room, door] : blck) {
            bool opened = false;
            for (const std::string& key : keys) {
                if (door->TryOpen(key)) {
                    opened = true;
                    break;
                }
            }
            if (opened) {
                const Room* next = door->GoThrough();
                if (is_visited.insert(next).second) {
                    procc.push(next);
                }
                flag = true;
            } else {
                s_blck.push_back({room, door});
            }
        }
        blck = std::move(s_blck);

        if (!flag) {
            break;
        }
    }

    return nullptr;
}
#include "Door.h"
#include "Room.h"
#include "Player.h"
#include "KeyLock.h"
#include "Lock.h"
 
 
    Door::Door(Room* first, int firstX, int firstY, Room* second, int secondX, int secondY) {
        this->first = first;
        this->firstX = firstX;
        this->firstY = firstY;
        this->second = second;
        this->secondX = secondX;
        this->secondY = secondY;

        this->lock = nullptr;
        
    }
    
    int Door::getX(const Room* room) const{
        if(room == first){
            return firstX;
        } else if(room == second){
            return secondX;
        } else {
            return -1;
        }
        
    }
    int Door::getY(const Room* room) const{
        if(room == first){
            return firstY;
        } else if(room == second){
            return secondY;
        } else {
            return -1;
        }
    }

    Room* Door::goThrough(Player& player, Room* room, char direction){
        if (room != first && room != second){
            return room;
        }
        int dx = 0;
        int dy = 0;
        if(direction == 'w') {
            dy = -1;
        } else if (direction == 'a') {
                dx = -1;
            } else if (direction == 's') {
                dy = 1;
            } else if (direction == 'd') {
                dx = 1;
            } else {
                return room;
            }
        int nextX = player.getX() + dx;
        int nextY = player.getY() + dy;
        if (nextX != getX(room) || nextY != getY(room)) {
            return room;
        }
        if(getLock() != nullptr && !getLock()->isUnlocked()) {
            if(player.hasItem(getLock()->getKeyId())) {
                getLock()->tryKey(getLock()->getKeyId());
            }
            if(!getLock()->isUnlocked()) {
                    return room;
                }
            }

        Room* otherRoom;
        if(room == first){
            otherRoom = second;
        } else {
            otherRoom = first;
        }
        int otherX = getX(otherRoom) + dx;
        int otherY = getY(otherRoom) + dy;

        player.placeAt(otherX, otherY);
        return otherRoom;
    }

    void Door::setLock(KeyLock* lock){
        this->lock = lock;
    }
    KeyLock* Door::getLock() const {
        return lock;
        }
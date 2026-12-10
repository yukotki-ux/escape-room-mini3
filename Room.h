#ifndef ROOM_H
#define ROOM_H

#include "Item.h"

class Player;
class Door;

class Room {
    private:
        Player * player;
        int width;
        int height;
        char ** map;
        Door* door;

    public:

        Room(int x, int y, Player * player);
        ~Room();
        void draw();
        char tileAt(int x, int y);
        bool canMove(int x, int y);
        void placeItem(Item * i, int x, int y);
        void placeDoor(Door * i, int x, int y);
        Item takeItem(int x, int y);
        void setDoor(Door* door);
        Door* getDoor() const;
};

#endif
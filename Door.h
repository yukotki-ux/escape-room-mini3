class Room;
class Player;

#ifndef DOOR_H
#define DOOR_H

class Door {

    private:
        Room* first;
        int firstX;
        int firstY;
        Room* second;
        int secondX;
        int secondY;

    public:
        Door(Room* first, int firstX, int firstY, Room* second, int secondX, int secondY);
        int getX(const Room* room) const;
        int getY(const Room* room) const;
        Room* goThrough(Player& player, Room* room, char direction);


};
#endif
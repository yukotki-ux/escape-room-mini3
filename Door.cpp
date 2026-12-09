#include "Door.h"
#include "Room.h"
#include "Player.h"
 
 
    Door::Door(Room* first, int firstX, int firstY, Room* second, int secondX, int secondY) {
        this->first = first;
        this->firstX = firstX;
        this->firstY = firstY;
        this->second = second;
        this->secondX = secondX;
        this->secondY = secondY;
        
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
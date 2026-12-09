#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Player.h"
#include "Room.h"
#include "Item.h"
#include "Door.h"

using namespace std;

int main() {

    srand(time(0));

    Player player;
    Room lobby(9, 5, &player);
    Room gallery(7, 5, &player);
    Door door(&lobby, 8, 2, &gallery, 0, 2);

    lobby.setDoor(&door);
    gallery.setDoor(&door);
    Item key('k', "key");
    lobby.placeItem(&key, 6,1);
    Item potion('p', "potion");
    lobby.placeItem(&potion, 7,3);

    KeyLock lock('k');
    door.setLock(&lock);

    Room* currentRoom = &lobby;
    player.placeAt(6, 3);

    bool isRunning = true;

    while(isRunning) {
        currentRoom->draw();
        
        player.printInventory();

        char input;
        cout << endl << endl << "Please use the wasd keys to move or press q to quit: ";
        cin >> input;

        if(input == 'q') {
            isRunning = false;
        } else {
            if (player.move(input, currentRoom) == false){
                Door* currentDoor = currentRoom->getDoor();
                    if(currentDoor != nullptr){
                        Room* nextRoom = currentDoor->goThrough(player, currentRoom, input);
                        if(nextRoom != currentRoom){
                            currentRoom = nextRoom;
                            } else {
                                cout << "You can't go that way." << endl;
                            } 
                        }else {
                                cout << "You can't go that way." << endl;
                        }
                        
                }
        }
    }
    
    return 0;
}
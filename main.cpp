#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Player.h"
#include "Room.h"
#include "Item.h"
#include "Door.h"

using namespace std;

int main() {
    // w moves up, a left, s down, and d right.

    srand(time(0)); // different inside walls each time the game runs

    // When the program starts, it asks the user how big the map should be: a number of rows and a number of columns.
    // int rows = 0;
    // int columns = 0;
    // while(rows < 3 || columns < 3) {
    //     cout << "How many rows? ";
    //     cin >> rows;
    //     cout << "How many columns? ";
    //     cin >> columns;
    //     if(rows < 3 || columns < 3) {
    //         cout << "The map needs at least 3 rows and 3 columns." << endl;
    //     }
    // }
// Use these two rooms while you work. x is the column and y is the row, both counting from 0. The lobby is 9 wide and 5 tall, the gallery is 7 wide and 5 tall, and the door is at (8, 2) in the lobby and (0, 2) in the gallery.

    Player player;
    // Room room(columns, rows, &player);
    Room lobby(9, 5, &player);
    Room gallery(7, 5, &player);

    Door door(&lobby, 8, 2, &gallery, 0, 2);
    lobby.setDoor(&door);
    gallery.setDoor(&door);
    Item key('k', "key");
    room.placeItem(&key, 6,1);
    KeyLock('k');

    Item potion('p', "potion");
    room.placeItem(&potion, 7,2);
    Room* currentRoom = &gallery;
    player.placeAt(6, 3);
    cout << "lobby: " << door.getX(&lobby) << ", " << door.getY(&lobby) << endl;
    cout << "gallery: " << door.getX(&gallery) << ", " << door.getY(&gallery) << endl;

    bool isRunning = true;

    while(isRunning) { // main game loop
        
        // lobby.draw();
        // gallery.draw();
        currentRoom->draw();
        
        // player.printInventory();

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
                        }
                    }
        currentRoom->draw();
        player.printInventory();
    }
}
    
    return 0;
}
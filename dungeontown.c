#include <stdlib.h> 
#include <string.h>

#include "dungeontown-lib.h"

//Creates new player
player* newPlayer(char* name) {
    player* p = malloc(sizeof(player));
    if (!p) return NULL; 
    p->name = strdup(name);  
    p->weapon = NULL;
    p->health = 5;
    p->max_health = 5; 
    p->purse = 0; 
    p->inv = createLList();
    if (!p->inv) {
        free(p->name);
        free(p);
        return NULL;
    }
    return p; 
}

//Deletes player
void deletePlayer(player* p) {
    if (!p) return;
    free(p->name);
    deleteWeapon(p->weapon);         
    free(p);
}
    

int main() {
    char* name = getName();
    player* player = newPlayer(name); 
    startGame(player);
    
    //Create player inv
    weapon* w0 = newWeapon("Stick", NULL, 3, 0);
    player->weapon = w0;
    putLList(w0, player->inv); 
    
    //Create shop
    weapon* w1 = newWeapon("Knife", w0, 5, 30); 
    weapon* w2 = newWeapon("Axe", w1, 10, 60); 
    weapon* w3 = newWeapon("Sword", w2, 20, 120); 
    weapon* w4 = newWeapon("Magic Staff", w3, 30, 180); 
    weapon* w5 = newWeapon("Medusa Head", w4, 40, 240); 
    weapon* w6 = newWeapon("Ben", w5, 100, 600); 
    llist* shop = createLList();
    putLList(w1, shop);
    putLList(w2, shop);
    putLList(w3, shop);
    putLList(w4, shop);
    putLList(w5, shop);
    putLList(w6, shop);
    
    int gameOn = 1; 
    int* alive = &gameOn;
    while(1) {
        int moMaxLevel = player->weapon->level / 1.5;
        int moMaxHealth = player->max_health / 1.25;
        enterTown(alive, shop, player->inv, moMaxLevel, moMaxHealth, player);
        if(!(*alive)) {break;}
    }
    
    int score = player->purse + 10*player->weapon->level; 
    printf("Game over! Your score was: %d\n", score); 
    
    deleteLList(player->inv);
    deleteLList(shop); 
    deletePlayer(player); 
    return 0;    
}
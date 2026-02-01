// dungeontown.h
#ifndef DUNGEONTOWN_H
#define DUNGEONTOWN_H

#include <stdio.h>

// Struct declarations
typedef struct weapon {
    char* name;
    struct weapon* next;
    int level;
    int cost;
} weapon;

typedef struct node {
    weapon* w;
    struct node* next;
} node;

typedef struct llist {
    node* head;
} llist;

typedef struct player {
    char* name;
    weapon* weapon;
    llist* inv;
    int health;
    int max_health;
    int purse;
} player;

typedef struct monster {
    int level;
    int health;
} monster;

// Linked list functions
node* newNode(weapon *w);
void deleteNode(node *n);
llist* createLList();
void deleteLList(llist *ll);
int putLList(weapon *w, llist *ll);
int getLList(weapon **w, llist *ll);

// Player input functions
int getYN(const char *prompt);
char* getInput(const char *prompt);

// Game mechanics functions
int Roll(player *player, monster *monster);
monster* newMonster(int level, int health);
void deleteMonster(monster *m);
weapon* newWeapon(char *name, weapon *next, int level, int cost);
void deleteWeapon(weapon *w);
void buyWeapon(weapon *w, player *p);
void changeWeapon(player *p);
void giveCoins(player *p, int num);
void takeCoins(player *p, int num);
void startGame(player *p);

// Player management
player* newPlayer(char *name);
void deletePlayer(player *p);
char* getName();

// Movement and locations
void enterDungeon(int *alive, int moLevelMax, int moHealthMax, player *p);
void enterTown(int *alive, llist *shop, llist* inv, int moLevelMax, int moHealthMax, player *p);
void enterSmith(llist *shop, player *p);
void enterHealer(player *p);

// Print functions
int printInv(llist const *ll, player* p);
void printStats(player *p);
int printShop(llist const *ll);

// Health functions
void buyHealth(player *p);

#endif // DUNGEONTOWN_H

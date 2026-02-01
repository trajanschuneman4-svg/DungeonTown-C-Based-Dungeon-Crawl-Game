#include <stdio.h> 
#include <string.h> 
#include <stdlib.h> 

#include "dungeontown-lib.h"

//LList functions (for inventory and shop)
node * newNode(weapon* w) {
    node * n  = malloc(sizeof(node));
    if (!n) return NULL;
    n->next = NULL;
    n->w = w;
    return n;
}

void deleteNode(node * n) {
    free(n); 
}

llist* createLList() {
    llist* ll = malloc(sizeof(llist));
    ll->head = NULL;  
    return ll; 
}
        
void deleteLList(llist * ll) {
    if (!ll) return;
    node * n = ll->head;
    while (n) {
        node * next = n->next;
        deleteNode(n);
        n = next;
    }
    free(ll);
}

int putLList(weapon* w, llist* ll) {
    node * n;
    if (!ll) return -1;
    n = newNode(w);
    if (!n) return -1;
    n->next = ll->head;
    ll->head = n;
    return 0; 
}   
        
int getLList(weapon** w, llist* ll) {
    node * n;
    if (!ll || !w) return -1;
    if (ll->head == NULL) { 
        *w = NULL;
        return -2;
    }
    n = ll->head;
    *w = n->w; 
    ll->head = n->next;
    deleteNode(n);
    return 0;
}

//Gets yes or no from player give prompt
int getYN(const char* prompt) {
    printf("%s", prompt);
    char buffer[100]; 
    scanf("%99s", buffer);

    if (strcmp(buffer, "y") == 0) return 1;
    else if (strcmp(buffer, "n") == 0) return 0;
    else return -1; 
}

//Get string input from player 
char* getInput(const char* prompt) {
    printf("%s", prompt);
    char buffer[100]; 
    scanf("%99s", buffer);

    char* input = malloc(strlen(buffer) + 1);
    if (input) {
        strcpy(input, buffer);
    }

    return input;
}

//Rolls dice based on player weapon
int Roll(player* player, monster* monster) {
    int plMax = (player->weapon)->level;
    int plRoll = rand() % (plMax + 1);
    
    int moMax = monster->level;
    int moRoll = rand() % (moMax + 1);
    
    int result = plRoll - moRoll; 
    return result; 
}

//Creates new monster w/ certain power level and health
monster* newMonster(int level, int health) {
    monster* m = malloc(sizeof(monster)); 
    m->level = level;
    m->health = health; 
    return m; 
}

//Deletes monster
void deleteMonster(monster* m) {
    if (!m) return;
    free(m);
}

//Creates new weapon 
weapon* newWeapon(char* name, weapon* next, int level, int cost) {
    weapon* w = malloc(sizeof(weapon));  
    w->name = strdup(name);
    w->next = next;
    w->cost = cost; 
    w->level = level;  
    return w; 
} 

//Deletes weapon
void deleteWeapon(weapon* w) {
    if (!w) return;
    free(w->name); 
    free(w); 
}

//Buys weapon/adds weapon to player inv
void buyWeapon(weapon* w, player* p) {
    if (p->purse < w->cost) {
        printf("\nInsufficient coins.\n");
        return; 
    }
    
    // Make a copy of the weapon
    weapon* newW = newWeapon(w->name, NULL, w->level, w->cost); 
    if (!newW) {
        printf("\nError: could not allocate memory for weapon.\n");
        return;
    }

    printf("\nCongratulations %s! You have purchased the %s. You can equip it in the inventory in Town Square.\n", p->name, newW->name);
    putLList(newW, p->inv);  
    takeCoins(p, newW->cost); 
}

    
//Changes weapon in use
void changeWeapon(player* p) {
    if (!p || !p->inv || !p->inv->head) {
        printf("\nYou have no weapons in your inventory to switch to!\n");
        return;
    }

    int slot = -1;
    char* input = getInput("\nType the number of the slot of the weapon you would like to use, then press enter.\n");

    //Converts input to int, stores in slot
    if (sscanf(input, "%d", &slot) != 1 || slot <= 0) {
        printf("\nInvalid input. Weapon change unsuccessful.\n");
        free(input);
        return;
    }

    free(input);

    node* current = p->inv->head;
    int count = 1;

    //Counts from 1 to slot, assigns player wepaon to this weapon 
    while (current) {
        if (count == slot) {
            p->weapon = current->w;
            printf("\nWeapon changed to: %s (Power Level %d)\n", current->w->name, current->w->level);
            return;
        }
        current = current->next;
        count++;
    }

    printf("\nInvalid slot number. Weapon change unsuccessful.\n");
}

//Gives coins to player based on level of monster defeated
void giveCoins(player* p, int num) {
    p->purse = p->purse + num; 
} 

//Takes coins (for purchases)
void takeCoins(player* p, int num) {
    p->purse = p->purse - num;
}

//Starts game, explains rules
void startGame(player* p) {
    //Ask if player wants to hear rules
    int yn1; 
    while (1) {      
        printf("\nHello! Welcome to DungeonTown, %s.", p->name); 
        yn1 = getYN(" Would you like to hear the rules of the Dungeon? y/n\n");    
        if(yn1 == 1) {
            printf("\nIn DungeonTown, heroes can make their fortune slaying monsters in the Dungeon. I see you have already procured a weapon, albeit a weak one. Nevertheless, the magic that imbues the Dungeon will present you with opposition \nthat matches your strength! Combatting monsters is turn-based, with both players and monsters rolling a random number each turn. The number each party rolls is based on their level (which is indicated by weapon for the \nplayer and is told to you for the monster). The difference in rolls is then deducted from the loser's health. Whoever's health sinks below 0 first, dies! Upon defeating a monster, you will receive coins, which can be spent on weapon and health upgrades. If you die, your weapons and coins will be reset, and your total score will be the coins in your purse plus 10x the power level of your current weapon! Then, you may choose to continue or \nleave the dungeon. If you choose to stay, another monster will appear! Now, let's get to the town square so you can begin your journey!\n"); 
            break; 
        }
        else if(yn1 == -1) {
            printf("\nInvalid input. Try again!\n");
            continue; 
        }
        else {
            printf("\nThen we can proceed to the town square!\n");
            break; 
        }
    
    //End function
    return; 
    }
} 
    
//Gets player name
char* getName() {
    printf("What is your name, hero? Press enter when completed, and know that your input will be cut off at 24 characters or at the first space.\n");
    char temp[25];
    scanf("%24s", temp);
    
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    char* name = malloc(25 * sizeof(char));
    if (name == NULL) {
        printf("\nMemory allocation failed!\n");
        exit(1);
    }
    strcpy(name, temp);
    return name;
}

//Movement functions
void enterDungeon(int* alive, int moLevelMax, int moHealthMax, player* p) {
    int startYN; 
    int fighting; 
    
    while(1) { 
        startYN = getYN("\nWelcome to the Dungeon! Would you like to fight a monster? y/n\n");
        if(startYN == 1) {
            printf("\nGreat! Prepare for battle!\n");
            fighting = 1; 
            break;
        } 
        if(startYN == -1) {
            printf("\nInvalid input. Try again!\n");
        }
        if(startYN == 0) {
            printf("\nReturning to town...\n");
            fighting = 0;
            break; 
        }
    }
    
    //If they don't want to continue
    if(!fighting) return; 
    
    //If they do want to continue
    //Combat
    int moRandLevel;
    int moRandHealth;
    int roll;

    while (1) {
        //Reset player health
        p->health = p->max_health;
        
        // Setting up new monster
        moRandLevel = rand() % (moLevelMax + 1);
        moRandHealth = rand() % (moHealthMax + 1);
        monster* m = newMonster(moRandLevel, moRandHealth);
        printf("\nYou encountered a level %d monster with %d health!\n", moRandLevel, moRandHealth);

        int fighting = 1;
        int fightYN; 

        while (fighting == 1) {
            roll = Roll(p, m);
    
            //Interprets roll
            if (roll > 0) {
                m->health -= roll;
                printf("\nMonster took %d damage and has %d health remaining.\n", roll, m->health);
            } else if (roll < 0) {
                p->health += roll; 
                printf("\nYou took %d damage and have %d health remaining.\n", abs(roll), p->health);
            } else {
                printf("\nYour attacks cancelled! You have %d health and the monster has %d health.\n", p->health, m->health);
            }

            // If player died
            if (p->health <= 0) {
                printf("\nYou died.\n");
                *alive = 0;
                fighting = 0;
                deleteMonster(m);
            }

            // If monster died
            if (m->health <= 0) {
                printf("\nMonster died! You received %d coins.\n", m->level + p->weapon->level/2);
                giveCoins(p, m->level + p->weapon->level/2);
                deleteMonster(m);
                while(1) { //Does player want to continue?
                    fightYN = getYN("\nWell done! Would you like to fight another monster? y/n\n");
                    if(fightYN == 0) {
                        printf("\nReturning to town...\n");
                        fighting = 0;
                        break; 
                    }
                    else if(fightYN == -1) {
                        printf("Invalid input. Try again!"); 
                        continue; 
                    }    
                    else {
                        fighting = 0; 
                        break; 
                    }
                }
            }
        }
        if(fightYN == 0) {break;} //If fight is ended, break
        if(*alive == 0) {break;}  //If player died, break
    }
       
    return;
}
 
//Town/main menu 
void enterTown(int* alive, llist* shop, llist* inv, int moLevelMax, int moHealthMax, player* p) {
    p->health = p->max_health; 
    printf("\nWelcome to town square!\n"); 
    while(1) {
        char* plIn1 = getInput("\nHere you can view your inventory with -i, your stats with -x, enter the Dungeon with -d, enter the Smith with -s, enter the Healer with -h, or exit the game with -e. What would you like to do?\n");
        if(strcmp(plIn1, "-i") == 0) { //Inventory
            printInv(inv, p); 
            free(plIn1); 
        }
        else if(strcmp(plIn1, "-d") == 0) { //Dungeon
            enterDungeon(alive, moLevelMax, moHealthMax, p);
            free(plIn1); 
        }
        else if(strcmp(plIn1, "-s") == 0) { //Smith
            enterSmith(shop, p);  
            free(plIn1); 
        }
        else if(strcmp(plIn1, "-h") == 0) { //Healer
            enterHealer(p);
            free(plIn1); 
        }
        else if(strcmp(plIn1, "-x") == 0) { //Stats
            printStats(p);
            free(plIn1); 
        }
        else if(strcmp(plIn1, "-e") == 0) { //Kill game
            free(plIn1); 
            int sure = getYN("\nAre you sure you want to exit? y/n\n"); 
            if(sure) {*alive = 0;}
        }
        else { //Inv input
            printf("\nInvalid input. Try again!\n");
        }
        
        if(*alive == 0) {break;} //If player dead, break loop 
    }
    
    return; 
} 

//Enter smith 
void enterSmith(llist* shop, player* p) {
    printf("\nWelcome to the Smithery! Listed below are the available weapons for purchase.\n");
    printShop(shop); 
    
    int selecInt; 
    while (1) {
        char *input = getInput("\nWhat would you like to purchase? Type the corresponding number and press enter. If you would like to exit the shop, type -e.\n");
        if (strcmp(input, "-e") == 0) {
            break;
        }
        if (sscanf(input, "%d", &selecInt) != 1) {
            printf("\nInvalid input. Please enter a number. Try again!\n");
            continue;
        }

        node* current = shop->head;
        int i = 1;
        while (current != NULL && i < selecInt) {
            current = current->next;
            i++;
        }

        if (current != NULL && selecInt > 0 && selecInt < 7) {
            buyWeapon(current->w, p);
        } else {
            printf("\nInvalid selection.\n");
            continue; 
        }
    }
    
    printf("\nThank you for visiting the Smithery!\n"); 
    return; 
}
        
//Prints player inventory
int printInv(llist const * ll, player* p) {
    if (!ll) return -1;

    node* current = ll->head;
    if (!current) {
        printf("\nInventory is empty.\n");
        return -2;
    }
    
    printf("\nPlayer Inventory:\n");

    //Sorts through and prints each element as long as current is not NULL
    while (current) {
        printf("- %s (Level %d, Cost %d coins)\n", current->w->name, current->w->level, current->w->cost);
        current = current->next;
    }
    printf("\n");
    int yn;
    while(1) {
        yn = getYN("\nWould you like to change your weapon? y/n\n");
        if(yn == 1) {
            changeWeapon(p);     
        }
        else if(yn == 0) {break;}
        else{
            printf("\nInvalid input. Try again!\n");
            continue;
        }
    }
    
    return 0;
}
        
//Prints player stats
void printStats(player* p) {
    printf("\nName: %s \nWeapon: %s \nMax Health: %d\nPurse: %d coins\n", p->name, p->weapon->name, p->max_health, p->purse); 
    return; 
}
     
//Prints smith shop upon entering
int printShop(llist const * ll) {
    node * n;
    int cnt;
    if (!ll) return -1;

    cnt = 0;
    //Runs through shop llist and prints each element
    for (n = ll->head; n != NULL; n = n->next) {
        cnt++;
        printf("%d: ", cnt);
        printf("%s, Power Level %d, Cost %d", n->w->name, (n->w)->level, (n->w)->cost);
        printf("\n");
    }
    printf("\n");
    return 0;
}

//PLayer wants to add to their health
void buyHealth(player* p) {
    if(p->purse < 25) {
        printf("\nInsufficient coins.\n"); 
    }
    p->max_health = p->max_health + 5; 
    printf("Your max health has increased by 5, and is now %d.\n", p->max_health); 
    takeCoins(p, 25); 
    return;
}

//Enter healer
void enterHealer(player* p) {
    while(1) {
        int buyHeal = getYN("\nI am Benjamin the healer. 25 coins will buy you 5 extra health points. Do you desire a health upgrade? y/n\n"); 
        if(buyHeal) {
            buyHealth(p); 
        } 
        else if(buyHeal == -1) {
            printf("\nInvalid input. Try again!"); 
            continue; 
        }
        else {
            printf("\nThanks for visiting me, Benjamin, the healer, and my lovely wife Penelope!\n");
            break;
        }
    }
    return; 
}



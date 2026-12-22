/*
 * Day 2 practice target: a tiny dungeon game.
 * Don't read past this comment - find everything with Cheat Engine.
 *
 * Build yourself (optional, the .exe is the same program):
 *   x86_64-w64-mingw32-gcc -O1 -o practice_target_day2.exe practice_target_day2.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

typedef struct {
    int   hp;
    int   gold;
    float stamina;
} Player;

static void show(const Player *p) {
    printf("  HP:      %d\n", p->hp);
    printf("  Gold:    %d\n", p->gold);
    printf("  Stamina: %.2f\n", p->stamina);
}

__attribute__((noinline)) static void take_damage(Player *p) { p->hp -= 7; }
__attribute__((noinline)) static void drink_potion(Player *p) { p->hp += 15; }
__attribute__((noinline)) static void buy_torch(Player *p)   { p->gold -= 40; }
__attribute__((noinline)) static void train(Player *p)       { p->stamina -= 2.5f; }

int main(void) {
    Player *player = (Player *)malloc(sizeof(Player));
    player->hp = 100;
    player->gold = 250;
    player->stamina = 50.0f;

    DWORD pid = GetCurrentProcessId();
    printf("=== Day 2 practice target ===\n");
    printf("Process ID: %lu  (hex %lX)\n\n", pid, pid);
    show(player);

    char line[32];
    for (;;) {
        printf("\n[1] take damage  [2] drink potion  [3] buy torch (40 gold)\n");
        printf("[4] train  [5] show stats  [q] quit\n> ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) break;
        switch (line[0]) {
            case '1': take_damage(player);  printf("Ouch! A goblin hits you.\n"); break;
            case '2': drink_potion(player); printf("You drink a potion.\n"); break;
            case '3': buy_torch(player);    printf("You bought a torch.\n"); break;
            case '4': train(player);        printf("You train hard.\n"); break;
            case '5': show(player); break;
            case 'q': free(player); return 0;
            default:  printf("Unknown option.\n");
        }
    }
    free(player);
    return 0;
}

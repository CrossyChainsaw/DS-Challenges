/*
 * Day 3 practice target: the dungeon game, now with a level counter.
 * Don't read past this comment - find everything with Cheat Engine.
 *
 * Build yourself (optional, the .exe is the same program):
 *   x86_64-w64-mingw32-gcc -O1 -s -o practice_target_day3.exe practice_target_day3.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

typedef struct {
    int   level;
    int   hp;
    int   gold;
    float stamina;
} Player;

Player *g_player;

static void show(void) {
    printf("  Level:   %d\n", g_player->level);
    printf("  HP:      %d\n", g_player->hp);
    printf("  Gold:    %d\n", g_player->gold);
    printf("  Stamina: %.2f\n", g_player->stamina);
}

__attribute__((noinline)) static void take_damage(void)  { g_player->hp -= 12; }
__attribute__((noinline)) static void drink_potion(void) { g_player->hp += 30; }
__attribute__((noinline)) static void buy_torch(void)    { g_player->gold -= 40; }
__attribute__((noinline)) static void train(void)        { g_player->stamina -= 2.5f; }

int main(void) {
    g_player = (Player *)malloc(sizeof(Player));
    g_player->level = 1;
    g_player->hp = 120;
    g_player->gold = 500;
    g_player->stamina = 25.0f;

    DWORD pid = GetCurrentProcessId();
    printf("=== Day 3 practice target ===\n");
    printf("Process ID: %lu  (hex %lX)\n\n", pid, pid);
    show();

    char line[32];
    for (;;) {
        printf("\n[1] take damage  [2] drink potion  [3] buy torch (40 gold)\n");
        printf("[4] train  [5] show stats  [q] quit\n> ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) break;
        switch (line[0]) {
            case '1': take_damage();  printf("Ouch! A goblin hits you.\n"); break;
            case '2': drink_potion(); printf("You drink a potion.\n"); break;
            case '3': buy_torch();    printf("You bought a torch.\n"); break;
            case '4': train();        printf("You train hard.\n"); break;
            case '5': show(); break;
            case 'q': free(g_player); return 0;
            default:  printf("Unknown option.\n");
        }
    }
    free(g_player);
    return 0;
}

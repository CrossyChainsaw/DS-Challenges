/*
 * Day 4 practice target: the dungeon game, now with a dungeon around the hero.
 * Don't read past this comment - find everything with Cheat Engine.
 *
 * Build yourself (optional, the .exe is the same program):
 *   x86_64-w64-mingw32-gcc -O1 -s -o practice_target_day4.exe practice_target_day4.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef struct {
    int   level;
    int   hp;
    int   gold;
    float stamina;
} Player;

typedef struct {
    char    name[16];
    Player *hero;
} Dungeon;

Dungeon *g_dungeon;

__attribute__((noinline)) static void create_world(void) {
    g_dungeon = (Dungeon *)calloc(1, sizeof(Dungeon));
    strcpy(g_dungeon->name, "Goblin Caves");
    g_dungeon->hero = (Player *)calloc(1, sizeof(Player));
    g_dungeon->hero->level = 1;
    g_dungeon->hero->hp = 150;
    g_dungeon->hero->gold = 800;
    g_dungeon->hero->stamina = 40.0f;
}

static void show(void) {
    printf("  Dungeon: %s\n", g_dungeon->name);
    printf("  Level:   %d\n", g_dungeon->hero->level);
    printf("  HP:      %d\n", g_dungeon->hero->hp);
    printf("  Gold:    %d\n", g_dungeon->hero->gold);
    printf("  Stamina: %.2f\n", g_dungeon->hero->stamina);
}

__attribute__((noinline)) static void take_damage(void)  { g_dungeon->hero->hp -= 9; }
__attribute__((noinline)) static void drink_potion(void) { g_dungeon->hero->hp += 25; }
__attribute__((noinline)) static void buy_torch(void)    { g_dungeon->hero->gold -= 50; }
__attribute__((noinline)) static void train(void)        { g_dungeon->hero->stamina -= 2.5f; }

int main(void) {
    create_world();

    DWORD pid = GetCurrentProcessId();
    printf("=== Day 4 practice target ===\n");
    printf("Process ID: %lu  (hex %lX)\n\n", pid, pid);
    show();

    char line[32];
    for (;;) {
        printf("\n[1] take damage  [2] drink potion  [3] buy torch (50 gold)\n");
        printf("[4] train  [5] show stats  [q] quit\n> ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) break;
        switch (line[0]) {
            case '1': take_damage();  printf("Ouch! A goblin hits you.\n"); break;
            case '2': drink_potion(); printf("You drink a potion.\n"); break;
            case '3': buy_torch();    printf("You bought a torch.\n"); break;
            case '4': train();        printf("You train hard.\n"); break;
            case '5': show(); break;
            case 'q': return 0;
            default:  printf("Unknown option.\n");
        }
    }
    return 0;
}

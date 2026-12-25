/*
 * Day 5 practice target: the Crystal Mines.
 * Don't read past this comment - find everything with Cheat Engine.
 *
 * Build yourself (optional, the .exe is the same program):
 *   x86_64-w64-mingw32-gcc -O1 -s -o practice_target_day5.exe practice_target_day5.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef struct {
    int   level;
    int   xp;
    int   hp;
    int   gold;
    float stamina;
    int   torches;
} Player;

typedef struct {
    char    name[24];
    Player *hero;
} Dungeon;

Dungeon *g_dungeon;

__attribute__((noinline)) static void create_world(void) {
    g_dungeon = (Dungeon *)calloc(1, sizeof(Dungeon));
    strcpy(g_dungeon->name, "Crystal Mines");
    g_dungeon->hero = (Player *)calloc(1, sizeof(Player));
    g_dungeon->hero->level = 1;
    g_dungeon->hero->hp = 200;
    g_dungeon->hero->gold = 600;
    g_dungeon->hero->stamina = 30.0f;
}

static void show(void) {
    Player *p = g_dungeon->hero;
    printf("  Dungeon: %s\n", g_dungeon->name);
    printf("  Level:   %d\n", p->level);
    printf("  HP:      %d\n", p->hp);
    printf("  Gold:    %d\n", p->gold);
    printf("  Stamina: %.2f\n", p->stamina);
    printf("  Torches: %d\n", p->torches);
}

__attribute__((noinline)) static void take_damage(void)  { g_dungeon->hero->hp -= 11; }
__attribute__((noinline)) static void drink_potion(void) { g_dungeon->hero->hp += 20; }
__attribute__((noinline)) static void buy_torch(void) {
    Player *p = g_dungeon->hero;
    p->gold -= 30;
    p->torches += 1;
}
__attribute__((noinline)) static void train(void) { g_dungeon->hero->stamina -= 2.5f; }

int main(void) {
    create_world();

    DWORD pid = GetCurrentProcessId();
    printf("=== Day 5 practice target ===\n");
    printf("Process ID: %lu  (hex %lX)\n\n", pid, pid);
    show();

    char line[32];
    for (;;) {
        printf("\n[1] take damage  [2] drink potion  [3] buy torch (30 gold)\n");
        printf("[4] train  [5] show stats  [q] quit\n> ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) break;
        switch (line[0]) {
            case '1': take_damage();  printf("Ouch! A cave troll hits you.\n"); break;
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

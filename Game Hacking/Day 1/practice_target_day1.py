"""
Day 1 practice target: a tiny "game" whose values live in fixed spots in memory.

Run it in its OWN terminal (not inside a notebook):
    python practice_target_day1.py

Don't read past this docstring - the challenge is to find things with Cheat Engine.
"""
import base64
import ctypes
import os

# Each ctypes object owns a small block of raw memory that stays in one place
# while the program runs. That is what makes these values findable.
gold = ctypes.c_int32(4660)
health = ctypes.c_float(87.5)

_REWARD = "U0hJTlktQkxBREUtNDI="


def show_stats():
    print(f"  Gold:   {gold.value}")
    print(f"  Health: {health.value}")


def main():
    pid = os.getpid()
    print("=== Day 1 practice target ===")
    print(f"Process ID: {pid}  (hex {pid:X})")
    print("In Cheat Engine, pick the python.exe whose number matches the hex ID.\n")
    show_stats()

    while True:
        print("\n[1] earn 25 gold   [2] take 12.25 damage   [3] show stats")
        print("[4] buy sword (9000 gold)   [q] quit")
        choice = input("> ").strip().lower()

        if choice == "1":
            gold.value += 25
            print("You found 25 gold.")
        elif choice == "2":
            health.value -= 12.25
            print("Ouch! -12.25 health.")
            if health.value <= 0:
                health.value = 87.5
                print("You fainted... health restored to 87.5.")
        elif choice == "3":
            show_stats()
        elif choice == "4":
            if gold.value >= 9000:
                gold.value -= 9000
                code = base64.b64decode(_REWARD).decode()
                print(f"You bought the sword! Code word: {code}")
            else:
                print(f"Not enough gold. You have {gold.value}, you need 9000.")
        elif choice == "q":
            break
        else:
            print("Unknown option.")


if __name__ == "__main__":
    main()

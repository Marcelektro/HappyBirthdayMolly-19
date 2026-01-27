#include <stdio.h>
#include <unistd.h>
#include <signal.h>

// Hello Molly! 
// I'd like to wish you the BEST birthday ever!
// You're the most amazing person I've ever met and I'm so happy to have you in my life.
// Below you can find a little silly gift I made for you :D
// Soon, when I teach you some more C, you'll understand more and more of what's going on here.
// But for now, just enjoy the cake.
// HAPPY 19th BIRTHDAY MOLLY! <3



// Constants:

// Coordinates for drawing

#define HAPPY_BIRTHDAY_X 0
#define HAPPY_BIRTHDAY_Y 1

#define MOLLY_X 15
#define MOLLY_Y 9
#define MOLLY_INITIAL_FLASH 0

// this has to be found by trial and error :D
#define FLASH_X 32
#define FLASH_Y 22
#define EXLC_INITIAL_FLASH 0


volatile int running = 1;

void handle_sigint(int sig) {
    (void)sig;
    running = 0;
}

void draw_block(int x, int y, const char **lines, int count) {
    for (int i = 0; i < count; i++) {
        printf("\033[%d;%dH%s", y + i, x, lines[i]);
    }
}

// figlet -f big "HAPPY BIRTHDAY" -w 19999 | sed 's/\\/\\\\/g' | sed 's/.*/"&",/'
const char *happy_birthday[] = {
" _    _          _____  _______     __  ____ _____ _____ _______ _    _ _____      __     __",
"| |  | |   /\\   |  __ \\|  __ \\ \\   / / |  _ \\_   _|  __ \\__   __| |  | |  __ \\   /\\\\ \\   / /",
"| |__| |  /  \\  | |__) | |__) \\ \\_/ /  | |_) || | | |__) | | |  | |__| | |  | | /  \\\\ \\_/ / ",
"|  __  | / /\\ \\ |  ___/|  ___/ \\   /   |  _ < | | |  _  /  | |  |  __  | |  | |/ /\\ \\\\   /  ",
"| |  | |/ ____ \\| |    | |      | |    | |_) || |_| | \\ \\  | |  | |  | | |__| / ____ \\| |   ",
"|_|  |_/_/    \\_\\_|    |_|      |_|    |____/_____|_|  \\_\\ |_|  |_|  |_|_____/_/    \\_\\_|   ",
};


// figlet -f big "MOLLY          " -w 19999 | sed 's/\\/\\\\/g' | sed 's/.*/"&",/'
const char *molly_plain[] = {
" __  __  ____  _      _  __     __          ",
"|  \\/  |/ __ \\| |    | | \\ \\   / /          ",
"| \\  / | |  | | |    | |  \\ \\_/ /           ",
"| |\\/| | |  | | |    | |   \\   /            ",
"| |  | | |__| | |____| |____| |             ",
"|_|  |_|\\____/|______|______|_|             "
};


// figlet -f big "MOLLY !" -w 19999 | sed 's/\\/\\\\/g' | sed 's/.*/"&",/'
const char *molly_bang[] = {
" __  __  ____  _      _  __     __  _ ",
"|  \\/  |/ __ \\| |    | | \\ \\   / / | |",
"| \\  / | |  | | |    | |  \\ \\_/ /  | |",
"| |\\/| | |  | | |    | |   \\   /   | |",
"| |  | | |__| | |____| |____| |    |_|",
"|_|  |_|\\____/|______|______|_|    (_)"
};

int main() {
    signal(SIGINT, handle_sigint);

    // initial clear screen
    printf("\033[2J\033[H");

    // hide cursor
    printf("\033[?25l");


    // HAPPY BIRTHDAY
    draw_block(HAPPY_BIRTHDAY_X, HAPPY_BIRTHDAY_Y, happy_birthday, 6);

    // MOLLY
    draw_block(MOLLY_X, MOLLY_Y, molly_plain, 6);

    // cake is NOT a lie <3
    printf(
"\n"
"\n"
"                        ____________\n"
"                       /___________/|\n"
"                      /_____X_____/ |       Happy 19th Birthday, Molly! <3\n"
"                     /___________/  |       ~ Marcelektro\n"
"                     |   HAPPY   | /|\n"
"                     |  BIRTHDAY |/ /       Jan 27th 2026, 17:27\n"
"                     |   MOLLY ! | /\n"
"                     |___________|/\n"
    );

    fflush(stdout);

    int show_bang = MOLLY_INITIAL_FLASH;
    int show_excl = EXLC_INITIAL_FLASH;

    while (running) {
        // MOLLY animation
        if (show_bang)
            draw_block(MOLLY_X, MOLLY_Y, molly_bang, 6);
        else
            draw_block(MOLLY_X, MOLLY_Y, molly_plain, 6);

        show_bang = !show_bang;

        // cake animation
        printf("\033[%d;%dH", FLASH_Y, FLASH_X);
        if (show_excl)
            printf("!");
        else
            printf(" ");

        show_excl = !show_excl;

        fflush(stdout);
        usleep(500000); // 500 ms
    }

    // after sigint cleanup
    printf("\033[0m\033[?25h\n"); // reset attributes and show cursor
    printf("\033[2J\033[H"); // clear screen and move cursor home
    return 0;
}


// <333

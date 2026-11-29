#include <ncurses.h>
#include <string>
using namespace std;

// Buat map (array string, '#' = dinding, '.' = jalan, '*' = trap)
const int TINGGI = 21;
const int LEBAR  = 61;

// Posisi map di layar (jarak dari pojok kiri atas)
const int OFFSET_Y = 2;
const int OFFSET_X = 2;

string peta[TINGGI] = {
    "#############################################################",
    "#...#.#.................#...............#.............#.....#",
    "###.#.#.#.#####.#.#.###*#.#####.#.#####.#.###.###.###.###.#.#",
    "#...#.....#*....#.#.#.#...#.....#.#...#.......#...#.#.#.....#",
    "#.######.##.#####...#.###.#.#.#.#.#.###.#.#####.#.#.#.#.#.#.#",
    "#.........#...#.#.#...#.....#.....#...#...#.....#.#.....#...#",
    "#.##.####.###.#.#*###.#.#.#.###.#.#.#.###.#.#####.#.#####.#.#",
    "#.......#*..#.#...#.....#...........#.....#....*#.#...#...*.#",
    "#.#####.###...#.###.###.#####.#*#.######.######.#.#.#.#.#.###",
    "#..*..#.#...#.#.#...........#.#.......#.*.....#.....#.#.#...#",
    "#.#.#.###.###.#.##.###.#.####.##.##.#.#.###.###.#.#.#...###.#",
    "#...#.....#...#.............#*..........*.#.....#.#.#.#.....#",
    "###.###.#.#.#.####.###.##.#...###########.#.###.#.###.##.##.#",
    "#.#.....#...#.#...........#.#.....#.#...#.#.....#....*....#.#",
    "#.###.#.###.....#######.#.#.##.##.#.#.#.#.#.#.#.#.#.##.####.#",
    "#...#.#...#.#.#.......#...#.........#.#...#.#...#*#.#..*..#.#",
    "#.#.#.###.#.#.##.####.#.#.##.##.#.#.#.###.#.###.#...#.###.#.#",
    "#.#.#.#.#...#.........#.........#.....#...#.#.#.#.#...#*#...#",
    "#.###.#.##.##.#.#.#.###.####.##.#####.#.###...#.#.#.###.##.##",
    "#.................#...*......*....*...#.....#.....#.........#",
    "#############################################################"
};

// Lok karakter spawn
const int SPAWN_X = 1;
const int SPAWN_Y = 1;
int posX = SPAWN_X;   // kolom
int posY = SPAWN_Y;   // baris

bool gameOver = false;

// FUNCTION: menggambar map ke layar
void gambarPeta() {
    for (int y = 0; y < TINGGI; y++) {
        for (int x = 0; x < LEBAR; x++) {
            char petak = peta[y][x];
            if (petak == '#') {
                attron(COLOR_PAIR(1));
                mvaddch(y + OFFSET_Y, x + OFFSET_X, '#');
                attroff(COLOR_PAIR(1));
            } else if (petak == '*') {
                attron(COLOR_PAIR(4) | A_BOLD);
                mvaddch(y + OFFSET_Y, x + OFFSET_X, '*');
                attroff(COLOR_PAIR(4) | A_BOLD);
            } else {
                attron(COLOR_PAIR(2));
                mvaddch(y + OFFSET_Y, x + OFFSET_X, '.');
                attroff(COLOR_PAIR(2));
            }
        }
    }
}

// FUNCTION: menggambar karakter
void gambarPemain() {
    attron(COLOR_PAIR(3) | A_BOLD);
    mvaddch(posY + OFFSET_Y, posX + OFFSET_X, '@');
    attroff(COLOR_PAIR(3) | A_BOLD);
}

// ---------- FUNCTION: cek apakah posisi masih di dalam area map ----------
bool dalamBatas(int y, int x) {
    return (y >= 0 && y < TINGGI && x >= 0 && x < LEBAR);
}

// ---------- FUNCTION: collision -> petak bisa diinjak kalau bukan dinding ----------
bool bisaDilewati(int y, int x) {
    return dalamBatas(y, x) && peta[y][x] != '#';
}

// ---------- FUNCTION: gerakkan karakter ----------
void gerak(int dy, int dx) {
    int yBaru = posY + dy;
    int xBaru = posX + dx;

    if (!bisaDilewati(yBaru, xBaru)) {
        return;                       // nabrak dinding -> diam di tempat
    }

    posY = yBaru;
    posX = xBaru;

    if (peta[posY][posX] == '*') {
        gameOver = true;              // kena trap
    }
}

// ---------- FUNCTION: reset posisi untuk main lagi ----------
void resetGame() {
    posX = SPAWN_X;
    posY = SPAWN_Y;
    gameOver = false;
}

// ---------- FUNCTION: layar game over ----------
// return true kalau pemain mau main lagi, false kalau keluar
bool layarGameOver() {
    int tengahY = OFFSET_Y + TINGGI / 2;
    int tengahX = OFFSET_X + LEBAR / 2;

    const char* judul = "  G A M E   O V E R  ";
    const char* info  = "Kamu menginjak trap!";
    const char* pilih = "[R] Main lagi   [Q] Keluar";

    // kotak di tengah map
    for (int y = -2; y <= 2; y++) {
        mvhline(tengahY + y, tengahX - 16, ' ', 33);
    }
    attron(COLOR_PAIR(5) | A_BOLD);
    mvprintw(tengahY - 1, tengahX - (int)string(judul).size() / 2, "%s", judul);
    attroff(COLOR_PAIR(5) | A_BOLD);
    mvprintw(tengahY,     tengahX - (int)string(info).size()  / 2, "%s", info);
    mvprintw(tengahY + 1, tengahX - (int)string(pilih).size() / 2, "%s", pilih);
    refresh();

    while (true) {
        int ch = getch();
        if (ch == 'r' || ch == 'R') return true;
        if (ch == 'q' || ch == 'Q') return false;
    }
}

int main() {
    // --- inisialisasi ncurses ---
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);              // sembunyikan kursor

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE,  COLOR_BLACK);   // dinding
        init_pair(2, COLOR_GREEN,  COLOR_BLACK);   // jalan
        init_pair(3, COLOR_YELLOW, COLOR_BLACK);   // pemain
        init_pair(4, COLOR_RED,    COLOR_BLACK);   // trap
        init_pair(5, COLOR_WHITE,  COLOR_RED);     // tulisan game over
    }

    // --- cek ukuran terminal cukup untuk map ---
    int butuhTinggi = TINGGI + OFFSET_Y + 4;
    int butuhLebar  = LEBAR + OFFSET_X + 2;
    if (LINES < butuhTinggi || COLS < butuhLebar) {
        endwin();
        printf("Terminal terlalu kecil: butuh minimal %dx%d, sekarang %dx%d.\n",
               butuhLebar, butuhTinggi, COLS, LINES);
        return 1;
    }

    int ch;
    bool jalan = true;

    while (jalan) {
        erase();                  // erase() lebih halus dari clear(), tidak kedip
        gambarPeta();
        gambarPemain();
        mvprintw(TINGGI + 3, 2, "Posisi  : x=%d  y=%d", posX, posY);
        mvprintw(TINGGI + 4, 2, "Kontrol : Panah / WASD untuk jalan, Q untuk keluar");
        attron(COLOR_PAIR(4) | A_BOLD);
        mvprintw(TINGGI + 5, 2, "*");
        attroff(COLOR_PAIR(4) | A_BOLD);
        printw(" = trap, jangan diinjak!");
        refresh();

        if (gameOver) {
            if (layarGameOver()) {
                resetGame();
                continue;
            }
            break;
        }

        ch = getch();

        switch (ch) {
            case KEY_UP:
            case 'w':
            case 'W':
                gerak(-1, 0);
                break;
            case KEY_DOWN:
            case 's':
            case 'S':
                gerak(1, 0);
                break;
            case KEY_LEFT:
            case 'a':
            case 'A':
                gerak(0, -1);
                break;
            case KEY_RIGHT:
            case 'd':
            case 'D':
                gerak(0, 1);
                break;
            case 'q':
            case 'Q':
                jalan = false;
                break;
        }
    }

    endwin();
    return 0;
}


    endwin();
    return 0;
}

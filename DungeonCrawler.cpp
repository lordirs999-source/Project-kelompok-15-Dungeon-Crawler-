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

// ---------- Variabel Chest & Shield ----------
const int JUMLAH_CHEST = 11;        // jumlah chest tersebar rata di labirin
bool chest[TINGGI][LEBAR] = {false};
bool punyaShield = false;

// ---------- FUNCTION: menyebar chest secara merata (non-acak) ----------
void sebarChest() {
    for (int y = 0; y < TINGGI; y++) {
        for (int x = 0; x < LEBAR; x++) {
            chest[y][x] = false;
        }
    }

    // Bagi map menjadi 3x4 zona (12 zona, lewati zona spawn kiri atas -> 11 zona)
    const int ZONA_Y = 3;
    const int ZONA_X = 4;
    int tinggiZona = TINGGI / ZONA_Y;
    int lebarZona  = LEBAR / ZONA_X;
    int terpasang  = 0;

    for (int zy = 0; zy < ZONA_Y && terpasang < JUMLAH_CHEST; zy++) {
        for (int zx = 0; zx < ZONA_X && terpasang < JUMLAH_CHEST; zx++) {
            if (zy == 0 && zx == 0) continue; // lewati zona spawn

            int yAwal  = zy * tinggiZona;
            int yAkhir = (zy == ZONA_Y - 1) ? TINGGI : (zy + 1) * tinggiZona;
            int xAwal  = zx * lebarZona;
            int xAkhir = (zx == ZONA_X - 1) ? LEBAR : (zx + 1) * lebarZona;

            int targetY = (yAwal + yAkhir) / 2;
            int targetX = (xAwal + xAkhir) / 2;

            int bestY = -1, bestX = -1;
            int jarakMin = 999999;

            // Pilih petak jalan '.' yang paling dekat dengan titik tengah zona
            for (int y = yAwal; y < yAkhir; y++) {
                for (int x = xAwal; x < xAkhir; x++) {
                    if (peta[y][x] == '.' && !(y == SPAWN_Y && x == SPAWN_X)) {
                        int dy = (y > targetY) ? (y - targetY) : (targetY - y);
                        int dx = (x > targetX) ? (x - targetX) : (targetX - x);
                        int jarak = dy + dx;
                        if (jarak < jarakMin) {
                            jarakMin = jarak;
                            bestY = y;
                            bestX = x;
                        }
                    }
                }
            }

            if (bestY != -1) {
                chest[bestY][bestX] = true;
                terpasang++;
            }
        }
    }
}

// FUNCTION: menggambar map ke layar
void gambarPeta() {
    for (int y = 0; y < TINGGI; y++) {
        for (int x = 0; x < LEBAR; x++) {
            char petak = peta[y][x];
            if (chest[y][x]) { // gambar chest "$"
                attron(COLOR_PAIR(7) | A_BOLD);
                mvaddch(y + OFFSET_Y, x + OFFSET_X, '$');
                attroff(COLOR_PAIR(7) | A_BOLD);
            } else if (petak == '#') {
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
    // Jika punya shield pakai COLOR_PAIR(6) (biru), jika tidak kembali ke COLOR_PAIR(3) (kuning)
    int warnaPemain = punyaShield ? 6 : 3;
    attron(COLOR_PAIR(warnaPemain) | A_BOLD);
    mvaddch(posY + OFFSET_Y, posX + OFFSET_X, '@');
    attroff(COLOR_PAIR(warnaPemain) | A_BOLD);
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

    // Cek jika pemain mengambil chest "$"
    if (chest[posY][posX]) {
        chest[posY][posX] = false;
        punyaShield = true;
    }

    if (peta[posY][posX] == '*') {
        // Jika punya shield, kebal 1x lalu shield hilang
        if (punyaShield) {
            punyaShield = false;
        } else {
            gameOver = true;          // kena trap
        }
    }
}

// ---------- FUNCTION: reset posisi untuk main lagi ----------
void resetGame() {
    posX = SPAWN_X;
    posY = SPAWN_Y;
    gameOver = false;
    punyaShield = false;              // reset status shield
    sebarChest();                     // kembalikan semua chest ke posisi semula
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
        init_pair(6, COLOR_BLUE,   COLOR_BLACK);   // pemain (mode shield)
        init_pair(7, COLOR_CYAN,   COLOR_BLACK);   // chest "$"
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

    sebarChest();             // pasang chest merata saat game mulai

    int ch;
    bool jalan = true;

    while (jalan) {
        erase();                  // erase() lebih halus dari clear(), tidak kedip
        gambarPeta();
        gambarPemain();
        mvprintw(TINGGI + 3, 2, "Posisi  : x=%d  y=%d   | Shield: %s",
                 posX, posY, punyaShield ? "AKTIF (1x)" : "Tidak ada");
        mvprintw(TINGGI + 4, 2, "Kontrol : Panah / WASD untuk jalan, Q untuk keluar");
        attron(COLOR_PAIR(4) | A_BOLD);
        mvprintw(TINGGI + 5, 2, "*");
        attroff(COLOR_PAIR(4) | A_BOLD);
        printw(" = trap, jangan diinjak!   ");
        attron(COLOR_PAIR(7) | A_BOLD);
        printw("$");
        attroff(COLOR_PAIR(7) | A_BOLD);
        printw(" = chest (shield 1x)");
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
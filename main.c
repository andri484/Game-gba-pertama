#include <stdint.h>

// Register Hardware GBA
#define REG_DISPCNT    (*(volatile uint16_t*)0x04000000)
#define REG_VCOUNT     (*(volatile uint16_t*)0x04000006)
#define REG_KEYINPUT   (*(volatile uint16_t*)0x04000130)
#define VRAM           ((volatile uint16_t*)0x06000000)

// Register Suara PSG GBA
#define REG_SOUNDCNT_L (*(volatile uint16_t*)0x04000080)
#define REG_SOUNDCNT_H (*(volatile uint16_t*)0x04000082)
#define REG_SOUNDCNT_X (*(volatile uint16_t*)0x04000084)
#define REG_SOUND1CNT_L (*(volatile uint16_t*)0x04000060)
#define REG_SOUND1CNT_H (*(volatile uint16_t*)0x04000062)
#define REG_SOUND1CNT_X (*(volatile uint16_t*)0x04000064)

#define MODE_3         0x0003
#define BG2_ENABLE     0x0400

#define KEY_A          0x0001
#define KEY_B          0x0002
#define KEY_SELECT     0x0004
#define KEY_START      0x0008
#define KEY_RIGHT      0x0010
#define KEY_LEFT       0x0020
#define KEY_UP         0x0040
#define KEY_DOWN       0x0080
#define KEY_R          0x0100
#define KEY_L          0x0200

#define SCREEN_W       240
#define SCREEN_H       160
#define MAP_W          15
#define MAP_H          9

static inline uint16_t rgb555(uint16_t r, uint16_t g, uint16_t b) {
    return (b << 10) | (g << 5) | r;
}

// Palet Warna Steampunk & Aether
#define COL_BLACK      rgb555(0, 0, 0)
#define COL_WHITE      rgb555(31, 31, 31)
#define COL_GRAY       rgb555(14, 14, 16)
#define COL_UI_BG      rgb555(3, 4, 9)
#define COL_UI_BORDER  rgb555(12, 24, 28)
#define COL_STEEL      rgb555(11, 13, 16)
#define COL_WALL       rgb555(6, 7, 10)
#define COL_VOID       rgb555(1, 1, 3)
#define COL_CRACK      rgb555(22, 11, 5)
#define COL_BRIDGE_HID rgb555(2, 4, 8)
#define COL_BRIDGE_VIS rgb555(8, 28, 31)
#define COL_KAEL       rgb555(28, 12, 6)
#define COL_LYRA       rgb555(10, 24, 30)
#define COL_IGNIS      rgb555(31, 7, 4)
#define COL_VOLT       rgb555(31, 27, 4)
#define COL_TERRA      rgb555(6, 28, 12)
#define COL_HP         rgb555(5, 29, 10)
#define COL_EP         rgb555(8, 22, 31) // Energy Points
#define COL_SHIELD     rgb555(26, 20, 4)
#define COL_CHEST      rgb555(29, 21, 5)
#define COL_PORTAL     rgb555(24, 8, 31)
#define COL_REPAIR     rgb555(6, 30, 22)

// Font 5x7
static const uint8_t font5x7[][5] = {
    {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36}, {0x3E,0x41,0x41,0x41,0x22},
    {0x7F,0x41,0x41,0x22,0x1C}, {0x7F,0x49,0x49,0x49,0x41}, {0x7F,0x09,0x09,0x09,0x01},
    {0x3E,0x41,0x49,0x49,0x7A}, {0x7F,0x08,0x08,0x08,0x7F}, {0x00,0x41,0x7F,0x41,0x00},
    {0x20,0x40,0x41,0x3F,0x01}, {0x7F,0x08,0x14,0x22,0x41}, {0x7F,0x40,0x40,0x40,0x40},
    {0x7F,0x02,0x0C,0x02,0x7F}, {0x7F,0x04,0x08,0x10,0x7F}, {0x3E,0x41,0x41,0x41,0x3E},
    {0x7F,0x09,0x09,0x09,0x06}, {0x3E,0x41,0x51,0x21,0x5E}, {0x7F,0x09,0x19,0x29,0x46},
    {0x46,0x49,0x49,0x49,0x31}, {0x01,0x01,0x7F,0x01,0x01}, {0x3F,0x40,0x40,0x40,0x3F},
    {0x1F,0x20,0x40,0x20,0x1F}, {0x3F,0x40,0x38,0x40,0x3F}, {0x63,0x14,0x08,0x14,0x63},
    {0x07,0x08,0x70,0x08,0x07}, {0x61,0x51,0x49,0x45,0x43}, {0x3E,0x51,0x49,0x45,0x3E},
    {0x00,0x42,0x7F,0x40,0x00}, {0x42,0x61,0x51,0x49,0x46}, {0x21,0x41,0x45,0x4B,0x31},
    {0x18,0x14,0x12,0x7F,0x10}, {0x27,0x45,0x45,0x45,0x39}, {0x3C,0x4A,0x49,0x49,0x30},
    {0x01,0x71,0x09,0x05,0x03}, {0x36,0x49,0x49,0x49,0x36}, {0x06,0x49,0x49,0x29,0x1E},
    {0x00,0x36,0x36,0x00,0x00}, {0x08,0x08,0x3E,0x08,0x08}, {0x08,0x08,0x08,0x08,0x08},
    {0x20,0x10,0x08,0x04,0x02}, {0x00,0x00,0x5F,0x00,0x00}, {0x41,0x22,0x14,0x08,0x00},
    {0x00,0x60,0x60,0x00,0x00}
};

int get_glyph_idx(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= '0' && c <= '9') return 26 + (c - '0');
    if (c == ':') return 36;
    if (c == '+') return 37;
    if (c == '-') return 38;
    if (c == '/') return 39;
    if (c == '!') return 40;
    if (c == '>') return 41;
    if (c == '.') return 42;
    return -1;
}

void draw_char(int x, int y, char c, uint16_t color) {
    int idx = get_glyph_idx(c);
    if (idx < 0) return;
    for (int col = 0; col < 5; col++) {
        uint8_t bits = font5x7[idx][col];
        for (int row = 0; row < 7; row++) {
            if (bits & (1 << row)) {
                int px = x + col, py = y + row;
                if (px >= 0 && px < SCREEN_W && py >= 0 && py < SCREEN_H)
                    VRAM[py * SCREEN_W + px] = color;
            }
        }
    }
}

void draw_text(int x, int y, const char* str, uint16_t color) {
    int cx = x;
    while (*str) {
        if (*str != ' ') draw_char(cx, y, *str, color);
        cx += 6;
        str++;
    }
}

void draw_int(int x, int y, int val, uint16_t color) {
    char buf[12]; int i = 0;
    if (val < 0) { buf[i++] = '-'; val = -val; }
    if (val == 0) { buf[i++] = '0'; }
    else {
        char tmp[10]; int t = 0;
        while (val > 0) { tmp[t++] = '0' + (val % 10); val /= 10; }
        while (t > 0) buf[i++] = tmp[--t];
    }
    buf[i] = '\0';
    draw_text(x, y, buf, color);
}

void draw_rect(int x, int y, int w, int h, uint16_t color) {
    for (int row = 0; row < h; row++) {
        int py = y + row;
        if (py < 0 || py >= SCREEN_H) continue;
        for (int col = 0; col < w; col++) {
            int px = x + col;
            if (px < 0 || px >= SCREEN_W) continue;
            VRAM[py * SCREEN_W + px] = color;
        }
    }
}

void draw_box(int x, int y, int w, int h, uint16_t bg, uint16_t border) {
    draw_rect(x, y, w, h, border);
    draw_rect(x + 1, y + 1, w - 2, h - 2, bg);
}

void init_sound(void) {
    REG_SOUNDCNT_X = 0x0080;
    REG_SOUNDCNT_L = 0x1177;
    REG_SOUNDCNT_H = 0x0002;
}

void play_sfx(uint16_t freq, uint16_t sweep) {
    REG_SOUND1CNT_L = sweep;
    REG_SOUND1CNT_H = 0xF180;
    REG_SOUND1CNT_X = 0x8000 | freq;
}

// Tile IDs:
// 0: Lantai Baja, 1: Dinding Pabrik, 2: Dinding Retak (Pulse Bomb [R])
// 3: Jurang Gelap, 4: Jembatan Hologram (Chrono Lens [L]), 5: Peti Material
// 6: Terminal Repair (Heal), 7: Gerbang Sektor, 8: Boss Core Guardian
uint8_t sectors[2][MAP_H][MAP_W] = {
    { // Sektor 1: Distrik Foundry
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,6,1,5,0,0,0,1,0,0,0,5,1},
        {1,0,0,0,1,1,2,1,0,1,0,1,1,0,1},
        {1,0,0,0,0,0,0,1,0,0,0,0,2,0,1},
        {1,1,2,1,1,1,0,1,1,3,3,1,1,1,1},
        {1,5,0,0,0,1,0,0,0,4,4,0,0,0,1},
        {1,0,1,1,0,1,0,1,1,3,3,1,1,7,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,1,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    { // Sektor 2: Reaktor Inti Aether
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,7,0,0,1,5,0,0,0,1,0,0,0,5,1},
        {1,0,1,0,1,1,2,1,0,1,0,1,1,0,1},
        {1,0,1,0,0,0,0,0,0,0,0,1,8,0,1},
        {1,0,1,1,3,3,1,1,1,1,0,1,1,0,1},
        {1,0,0,0,4,4,0,0,6,1,0,0,0,0,1},
        {1,1,1,1,3,3,1,1,0,1,1,2,1,1,1},
        {1,5,0,0,0,0,0,0,0,0,0,0,0,5,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    }
};

// Elemen Core: 0 = IGNIS (Merah), 1 = VOLT (Kuning), 2 = TERRA (Hijau)
typedef struct {
    const char* name;
    int lv;
    int hp, max_hp;
    int ep, max_ep;
    int base_atk;
    int weapon_tier; // +1 s/d +5
    int core_elem;   // Elemen aktif yang dipasang
    int defending;
} Unit;

typedef struct {
    const char* name;
    int hp, max_hp;
    int shield, max_shield;
    int weak_elem;   // 0:Ignis, 1:Volt, 2:Terra
    int atk;
    int exp_reward;
    int broken_turns;
    uint16_t color;
    int is_boss;
} EnemyUnit;

typedef struct {
    int exp, next_exp;
    int mythril;     // Bahan upgrade senjata
    int shards;      // Bahan meracik Elixir
    int elixirs;     // Item pemulih HP & EP
    int bombs;       // Pulse Bomb untuk dinding retak
    int lens_active; // Chrono Lens toggle
} Inventory;

uint16_t keys_curr = 0x03FF, keys_prev = 0x03FF;
uint32_t rng_state = 773311;

void vsync(void) {
    while (REG_VCOUNT >= 160);
    while (REG_VCOUNT < 160);
}

void update_keys(void) {
    keys_prev = keys_curr;
    keys_curr = REG_KEYINPUT;
}

int key_pressed(uint16_t key) {
    return !(keys_curr & key) && (keys_prev & key);
}

int rand_range(int min, int max) {
    rng_state = rng_state * 1664525 + 1013904223;
    return min + (int)((rng_state >> 16) % (uint32_t)(max - min + 1));
}

uint16_t get_elem_color(int elem) {
    if (elem == 0) return COL_IGNIS;
    if (elem == 1) return COL_VOLT;
    return COL_TERRA;
}

const char* get_elem_name(int elem) {
    if (elem == 0) return "IGNIS";
    if (elem == 1) return "VOLT";
    return "TERRA";
}

int get_unit_atk(Unit* u) {
    return u->base_atk + (u->weapon_tier * 4);
}

EnemyUnit create_sector_enemy(int sec) {
    int r = rand_range(0, 2);
    if (sec == 0) {
        if (r == 0) return (EnemyUnit){"SCRAP DRONE", 34, 34, 2, 2, 1, 7, 18, 0, COL_VOLT, 0};
        if (r == 1) return (EnemyUnit){"FORGE HOUND", 42, 42, 3, 3, 2, 9, 24, 0, COL_IGNIS, 0};
        return (EnemyUnit){"IRON WALKER", 50, 50, 3, 3, 0, 10, 28, 0, COL_TERRA, 0};
    } else {
        if (r == 0) return (EnemyUnit){"AETHER WRAITH", 65, 65, 4, 4, 1, 14, 42, 0, COL_EP, 0};
        if (r == 1) return (EnemyUnit){"MAGMA TURRET", 78, 78, 4, 4, 2, 16, 50, 0, COL_IGNIS, 0};
        return (EnemyUnit){"CHRONO KNIGHT", 88, 88, 5, 5, 0, 18, 60, 0, COL_VOLT, 0};
    }
}

void draw_world(int sec, int px, int py, Unit party[2], Inventory* inv, const char* msg) {
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            uint8_t t = sectors[sec][y][x];
            uint16_t col = COL_STEEL;
            if (t == 1) col = COL_WALL;
            else if (t == 3) col = COL_VOID;
            else if (t == 4) col = inv->lens_active ? COL_BRIDGE_VIS : COL_BRIDGE_HID;

            draw_rect(x * 16, y * 16, 16, 16, col);

            if (t == 2) { // Dinding Retak
                draw_rect(x * 16 + 1, y * 16 + 1, 14, 14, COL_CRACK);
                draw_rect(x * 16 + 5, y * 16 + 3, 2, 10, COL_BLACK);
            } else if (t == 5) { // Peti Material
                draw_rect(x * 16 + 3, y * 16 + 4, 10, 8, COL_CHEST);

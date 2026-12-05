/*
 * LUNAR FRONTIER - a MESSA colony simulation for the Apple IIe
 * Shared definitions.
 *
 * Built twice with cc65:
 *   -t apple2     original Apple IIe  (6502, 40 columns)
 *   -t apple2enh  enhanced Apple IIe  (65C02, 80 columns, MouseText)
 */
#ifndef GAME_H
#define GAME_H

#include <conio.h>

typedef unsigned char u8;
typedef signed char   s8;
typedef unsigned int  u16;
typedef int           s16;

/* ---- screen layout ------------------------------------------------ */
#ifdef __APPLE2ENH__
#define SCR_W    80
#define VIEW_W   54
#define PANEL_X  56
#define PANEL_W  24
#define XO       20      /* centres the 40-column cutscene art */
#else
#define SCR_W    40
#define VIEW_W   24
#define PANEL_X  25
#define PANEL_W  15
#define XO       0
#endif

#define SCR_H     24
#define VIEW_Y    1
#define VIEW_H    16
#define ROW_SEP   17
#define ROW_INFO  18
#define ROW_MSG   19
#define MSG_LINES 3
#define ROW_KEYS  22

#ifndef CH_ESC
#define CH_ESC 0x1B
#endif
#define K_LEFT  0x08
#define K_RIGHT 0x15
#define K_UP    0x0B
#define K_DOWN  0x0A
#define K_RET   0x0D

/* ---- world -------------------------------------------------------- */
#define MAP_W 64
#define MAP_H 40
#define EXPLORED 0x80
#define TMASK    0x0F

enum {
    T_PLAIN, T_HIGH, T_CRATER, T_RIDGE, T_ICE,
    T_HE3, T_ORE, T_TUBE, T_SITE, T_COUNT
};

enum {
    B_NONE, B_LANDER, B_HAB, B_SOLAR, B_BATT, B_ICE, B_ELEC,
    B_GREEN, B_MINE, B_LAB, B_PAD, B_HE3, B_FISS, B_COUNT
};

enum {
    TECH_SINTER, TECH_HYDRO, TECH_RECYCLE, TECH_ROVER, TECH_HE3,
    TECH_TUBE, TECH_FISSION, TECH_DRIVER, TECH_CHARTER, TECH_COUNT
};
#define NT 0xFF                 /* "no tech" / "none" marker */
#define STAFF_N 7

#define SUP_COUNT 6
#define MAX_B   96
#define MAX_R   4
#define MAX_ORD 8

#define WIN_CREW    25
#define WIN_MORALE  50
#define DAY_TURNS   4           /* 4 turns of lunar day, 4 of night */

/* ---- tables (data.c) ---------------------------------------------- */
extern const char        t_ch[];
extern const char* const t_name[];
extern const char* const b_name[];
extern const char        b_char[];
extern const u8          b_metal[];
extern const u8          b_funds[];
extern const u8          b_crew[];
extern const u8          b_puse[];
extern const u8          b_tech[];
extern const u8          staff_prio[];
extern const char* const tech_name[];
extern const char* const tech_desc[];
extern const u8          tech_cost[];
extern const u8          tech_pre1[];
extern const u8          tech_pre2[];
extern const char* const sup_name[];
extern const u8          sup_amt[];
extern const u8          sup_cost[];

/* ---- game state (state.c) ----------------------------------------- */
extern u8  map[MAP_H][MAP_W];   /* terrain | EXPLORED            */
extern u8  bmap[MAP_H][MAP_W];  /* building index + 1, 0 = empty */

extern u8  nb;
extern u8  bx[MAX_B], by[MAX_B], bt[MAX_B], bon[MAX_B];

extern u8  nrov;
extern u8  rx[MAX_R], ry[MAX_R], rmov[MAX_R];

extern u8  nord;
extern u8  ord_type[MAX_ORD];
extern u16 ord_turn[MAX_ORD];

extern s16 o2, water, food, metal, he3, funds, battery, morale, support;
extern u8  crew, grow;
extern u16 turn;
extern u16 techs;
extern u8  cur_tech;
extern s16 rprog;
extern u8  flare;
extern u8  lander_x, lander_y;
extern u8  game_over;           /* 0 playing, 1 won, 2 lost */
extern const char* end_reason;

/* projected per-turn economy, filled by compute_economy() */
extern s16 d_o2, d_water, d_food, d_metal, d_he3, d_sci;
extern s16 p_gen, p_use, bat_cap;
extern u8  housing, idle, pwr_pct;

/* view */
extern u8  vx, vy, cx, cy;
extern u16 seed;

/* scratch string builder */
extern char sbuf[96];
void sb_clear(void);
void sb_str(const char* s);
void sb_num(s16 n);
void sb_signed(s16 n);

#define HAS_TECH(t) (techs & (1u << (t)))

/* ---- map.c -------------------------------------------------------- */
void gen_map(void);
void reveal(u8 x, u8 y, u8 r);
u8   near_colony(u8 x, u8 y);
void draw_map(void);
void draw_cell(u8 x, u8 y);
u8   scroll_to_cursor(void);
s8   rover_at(u8 x, u8 y);

/* ---- sim.c -------------------------------------------------------- */
void new_game(void);
void compute_economy(void);
void end_turn(void);
u8   is_day(void);
u8   can_build(u8 t, u8 x, u8 y);
void build(u8 t, u8 x, u8 y);
void demolish(u8 x, u8 y);
u8   building_metal(u8 t);
u8   rover_move(u8 r, s8 dx, s8 dy);
void order_supply(u8 item);
void sell_he3(void);
u8   tech_available(u8 t);

/* ---- ui.c --------------------------------------------------------- */
void ui_init(void);
void msg(const char* s);
void msg_clear(void);
void draw_msgs(void);
void draw_status(void);
void draw_panel(void);
void draw_info(void);
void draw_keys(void);
void draw_frame(void);
void redraw_all(void);
void put_num(s16 n);
void put_signed(s16 n);
void clear_area(void);
u8   wait_key(void);
void menu_build(void);
void menu_research(void);
void menu_supply(void);
void show_help(void);
u8   confirm(const char* q);
void end_screen(void);

/* ---- intro.c ------------------------------------------------------ */
void intro(void);

#endif

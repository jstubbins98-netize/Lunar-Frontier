/* Global game state and the scratch string builder. */
#include <string.h>
#include <stdlib.h>
#include "game.h"

u8  map[MAP_H][MAP_W];
u8  bmap[MAP_H][MAP_W];

u8  nb;
u8  bx[MAX_B], by[MAX_B], bt[MAX_B], bon[MAX_B];

u8  nrov;
u8  rx[MAX_R], ry[MAX_R], rmov[MAX_R];

u8  nord;
u8  ord_type[MAX_ORD];
u16 ord_turn[MAX_ORD];

s16 o2, water, food, metal, he3, funds, battery, morale, support;
u8  crew, grow;
u16 turn;
u16 techs;
u8  cur_tech;
s16 rprog;
u8  flare;
u8  lander_x, lander_y;
u8  game_over;
const char* end_reason;

s16 d_o2, d_water, d_food, d_metal, d_he3, d_sci;
s16 p_gen, p_use, bat_cap;
u8  housing, idle, pwr_pct;

u8  vx, vy, cx, cy;
u16 seed;

char sbuf[96];
static u8 sblen;
static char numbuf[8];

void sb_clear(void)
{
    sblen = 0;
    sbuf[0] = 0;
}

void sb_str(const char* s)
{
    while (*s && sblen < sizeof(sbuf) - 1) {
        sbuf[sblen++] = *s++;
    }
    sbuf[sblen] = 0;
}

void sb_num(s16 n)
{
    itoa(n, numbuf, 10);
    sb_str(numbuf);
}

void sb_signed(s16 n)
{
    if (n >= 0) sb_str("+");
    sb_num(n);
}

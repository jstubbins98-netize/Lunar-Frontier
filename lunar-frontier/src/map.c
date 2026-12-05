/* Lunar map generation, fog of war and map rendering. */
#include <stdlib.h>
#include <string.h>
#include "game.h"

static u8 rnd(u8 n)
{
    return (u8)(rand() % n);
}

static void setc(s16 x, s16 y, u8 t)
{
    if (x >= 0 && x < MAP_W && y >= 0 && y < MAP_H) {
        map[y][x] = t;
    }
}

static void blob(u8 x0, u8 y0, u8 r, u8 t)
{
    s8 dx, dy;
    s16 rr = (s16)r * r;
    for (dy = -(s8)r; dy <= (s8)r; ++dy) {
        for (dx = -(s8)r; dx <= (s8)r; ++dx) {
            if ((s16)dx * dx + (s16)dy * dy <= rr + rnd(2)) {
                setc((s16)x0 + dx, (s16)y0 + dy, t);
            }
        }
    }
}

/* make sure terrain t exists within radius r of the lander */
static void ensure_near(u8 t, u8 r, s8 ox, s8 oy)
{
    s16 x, y;
    for (y = (s16)lander_y - r; y <= (s16)lander_y + r; ++y) {
        if (y < 0 || y >= MAP_H) continue;
        for (x = (s16)lander_x - r; x <= (s16)lander_x + r; ++x) {
            if (x < 0 || x >= MAP_W) continue;
            if (map[y][x] == t) return;
        }
    }
    setc((s16)lander_x + ox, (s16)lander_y + oy, t);
}

void gen_map(void)
{
    u8 i, j, x, y, len;
    s8 dx, dy;

    memset(map, T_PLAIN, sizeof(map));
    memset(bmap, 0, sizeof(bmap));

    for (i = 0; i < 14; ++i) blob(rnd(MAP_W), rnd(MAP_H), 2 + rnd(3), T_HIGH);
    for (i = 0; i < 10; ++i) blob(rnd(MAP_W), rnd(MAP_H), rnd(2), T_ORE);
    for (i = 0; i < 8; ++i)  blob(rnd(MAP_W), rnd(MAP_H), 1 + rnd(2), T_HE3);

    /* ridges: short random walks */
    for (i = 0; i < 10; ++i) {
        x = rnd(MAP_W); y = rnd(MAP_H);
        dx = (s8)rnd(3) - 1; dy = (s8)rnd(3) - 1;
        if (dx == 0 && dy == 0) dx = 1;
        len = 5 + rnd(8);
        for (j = 0; j < len; ++j) {
            setc(x, y, T_RIDGE);
            x += dx; y += dy;
            if (x >= MAP_W || y >= MAP_H) break;
            if (rnd(4) == 0) {
                dx = (s8)rnd(3) - 1;
                if (dx == 0 && dy == 0) dy = 1;
            }
        }
    }

    /* craters, some with ice hiding in permanent shadow */
    for (i = 0; i < 28; ++i) {
        x = rnd(MAP_W); y = rnd(MAP_H);
        setc(x, y, T_CRATER);
        len = rnd(4);
        for (j = 0; j < len; ++j) {
            setc((s16)x + rnd(3) - 1, (s16)y + rnd(3) - 1, T_CRATER);
        }
        if (rnd(3) == 0) {
            setc((s16)x + rnd(3) - 1, (s16)y + 1, T_ICE);
        }
    }

    /* lava tubes */
    for (i = 0; i < 6; ++i) {
        x = rnd(MAP_W); y = rnd(MAP_H);
        len = 3 + rnd(3);
        j = rnd(2);
        for (dx = 0; dx < (s8)len; ++dx) {
            if (j) setc((s16)x + dx, y, T_TUBE);
            else   setc(x, (s16)y + dx, T_TUBE);
        }
    }

    /* anomalies for rovers to investigate */
    for (i = 0; i < 14; ++i) setc(rnd(MAP_W), rnd(MAP_H), T_SITE);

    /* landing site near the middle */
    lander_x = 28 + rnd(8);
    lander_y = 16 + rnd(8);
    for (dy = -1; dy <= 1; ++dy) {
        for (dx = -1; dx <= 1; ++dx) {
            setc((s16)lander_x + dx, (s16)lander_y + dy, T_PLAIN);
        }
    }
    ensure_near(T_ICE,  5,  3, -2);
    ensure_near(T_ORE,  6, -4,  2);
    ensure_near(T_HE3,  8,  5,  4);
    ensure_near(T_TUBE, 8, -3, -4);

    reveal(lander_x, lander_y, 4);
}

void reveal(u8 x, u8 y, u8 r)
{
    s16 xx, yy;
    for (yy = (s16)y - r; yy <= (s16)y + r; ++yy) {
        if (yy < 0 || yy >= MAP_H) continue;
        for (xx = (s16)x - r; xx <= (s16)x + r; ++xx) {
            if (xx < 0 || xx >= MAP_W) continue;
            map[yy][xx] |= EXPLORED;
        }
    }
}

/* is (x,y) within two tiles of any colony building? */
u8 near_colony(u8 x, u8 y)
{
    s16 xx, yy;
    for (yy = (s16)y - 2; yy <= (s16)y + 2; ++yy) {
        if (yy < 0 || yy >= MAP_H) continue;
        for (xx = (s16)x - 2; xx <= (s16)x + 2; ++xx) {
            if (xx < 0 || xx >= MAP_W) continue;
            if (bmap[yy][xx]) return 1;
        }
    }
    return 0;
}

s8 rover_at(u8 x, u8 y)
{
    u8 i;
    for (i = 0; i < nrov; ++i) {
        if (rx[i] == x && ry[i] == y) return (s8)i;
    }
    return -1;
}

/* glyph for a world cell; bit 7 set means draw in inverse */
static u8 glyph(u8 x, u8 y)
{
    u8 m = map[y][x];
    u8 b;
    if (!(m & EXPLORED)) return ' ';
    if (rover_at(x, y) >= 0) return '@';
    b = bmap[y][x];
    if (b) {
        --b;
        return (u8)b_char[bt[b]] | (bon[b] ? 0x80 : 0);
    }
    return (u8)t_ch[m & TMASK];
}

static void put_glyph(u8 g)
{
    revers(g >> 7);
    cputc(g & 0x7F);
}

void draw_cell(u8 x, u8 y)
{
    u8 g;
    if (x < vx || y < vy || x >= vx + VIEW_W || y >= vy + VIEW_H) return;
    g = glyph(x, y);
    if (x == cx && y == cy) g ^= 0x80;
    gotoxy(x - vx, y - vy + VIEW_Y);
    put_glyph(g);
    revers(0);
}

void draw_map(void)
{
    u8 sx, sy, x, y, g;
    for (sy = 0; sy < VIEW_H; ++sy) {
        y = vy + sy;
        gotoxy(0, VIEW_Y + sy);
        for (sx = 0; sx < VIEW_W; ++sx) {
            x = vx + sx;
            g = glyph(x, y);
            if (x == cx && y == cy) g ^= 0x80;
            put_glyph(g);
        }
    }
    revers(0);
}

/* keep the cursor away from the viewport edge; returns 1 if view moved */
u8 scroll_to_cursor(void)
{
    u8 ox = vx, oy = vy;
    s16 n;
    if (cx < vx + 2 || cx >= vx + VIEW_W - 2) {
        n = (s16)cx - VIEW_W / 2;
        if (n < 0) n = 0;
        if (n > MAP_W - VIEW_W) n = MAP_W - VIEW_W;
        vx = (u8)n;
    }
    if (cy < vy + 2 || cy >= vy + VIEW_H - 2) {
        n = (s16)cy - VIEW_H / 2;
        if (n < 0) n = 0;
        if (n > MAP_H - VIEW_H) n = MAP_H - VIEW_H;
        vy = (u8)n;
    }
    return (u8)(ox != vx || oy != vy);
}

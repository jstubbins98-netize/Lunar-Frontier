/*
 * Opening cutscene: MESSA logo, the Administrator's memo, launch,
 * the trip out, the landing, and the mission briefing.
 * Any key hurries a scene along; ESC skips the whole intro.
 */
#include <stdlib.h>
#include <string.h>
#include "game.h"

#define TYPE_DELAY 6

static u8 skip_all;
static u8 fast;
static s8 clip_top = 1;         /* art above this row is not drawn */

/* roughly 3 ms per tick on a 1 MHz Apple IIe */
static void tick(u16 n)
{
    u16 i;
    u8 j, k;
    if (skip_all || fast) return;
    for (i = 0; i < n; ++i) {
        if (kbhit()) {
            k = cgetc();
            if (k == CH_ESC) skip_all = 1;
            else fast = 1;
            return;
        }
        for (j = 0; j < 150; ++j) ++seed;
    }
}

static void type_at(u8 x, u8 y, const char* s)
{
    if (skip_all) return;
    gotoxy(XO + x, y);
    while (*s) {
        cputc(*s++);
        tick(TYPE_DELAY);
    }
}

/* the original IIe build upper-cases $60-$7F, which turns '|' into '\' */
static void put_at(s8 x, s8 y, const char* s)
{
    char c;
    if (y < clip_top || y > 21) return;
    gotoxy(XO + x, y);
    while ((c = *s++) != 0) {
#ifndef __APPLE2ENH__
        if (c == '|') c = '!';
#endif
        cputc(c);
    }
}

static u8 begin_scene(void)
{
    if (skip_all) return 0;
    clrscr();
    fast = 0;
    return 1;
}

static void scene_end(void)
{
    u8 k;
    if (skip_all) return;
    revers(1);
    cputsxy(XO + 3, 23, " ANY KEY: NEXT     ESC: SKIP ");
    revers(0);
    while (!kbhit()) ++seed;
    k = cgetc();
    if (k == CH_ESC) skip_all = 1;
}

/* ---- scene 1: logo ------------------------------------------------ */
static const u8 font[4][5] = {
    { 0x11, 0x1B, 0x15, 0x11, 0x11 },   /* M */
    { 0x1F, 0x10, 0x1E, 0x10, 0x1F },   /* E */
    { 0x0F, 0x10, 0x0E, 0x01, 0x1E },   /* S */
    { 0x0E, 0x11, 0x1F, 0x11, 0x11 }    /* A */
};
static const u8 logo_word[5] = { 0, 1, 2, 2, 3 };

static void big_letter(u8 l, u8 x, u8 y)
{
    u8 r, c, bits;
    for (r = 0; r < 5; ++r) {
        bits = font[l][r];
        for (c = 0; c < 5; ++c) {
            if (bits & (0x10 >> c)) {
                revers(1);
                cputcxy(XO + x + c, y + r, ' ');
                revers(0);
            }
        }
    }
}

static void scene_logo(void)
{
    u8 i;
    if (!begin_scene()) return;
    for (i = 0; i < 5; ++i) {
        big_letter(logo_word[i], 6 + i * 6, 3);
        tick(60);
    }
    tick(80);
    type_at(5, 10, "MOON EXPLORATION, SETTLEMENT");
    type_at(8, 11, "AND SNACKS ADMINISTRATION");
    tick(120);
    type_at(16, 14, "PRESENTS");
    tick(120);
    if (!skip_all) {
        revers(1);
        cputsxy(XO + 12, 17, " LUNAR FRONTIER ");
        revers(0);
    }
    type_at(10, 19, "A COLONY SIMULATION");
    scene_end();
}

/* ---- scene 2: the memo -------------------------------------------- */
static const char* const memo[] = {
    "MESSA HEADQUARTERS, EARTH",
    "OFFICE OF THE ADMINISTRATOR",
    "",
    "COMMANDER,",
    "",
    "CONGRATULATIONS! YOU HAVE BEEN",
    "SELECTED FROM A HIGHLY COMPETITIVE",
    "FIELD OF ONE (1) APPLICANT TO LEAD",
    "HUMANITY'S FIRST COLONY ON THE MOON.",
    "",
    "YOU GET A CREW OF SIX, A LANDER FULL",
    "OF SUPPLIES, AND ABOUT 14.6 MILLION",
    "SQUARE MILES OF VERY EMPTY REAL ESTATE.",
    "",
    "PLEASE DO NOT LOSE THE CREW. THEY",
    "ARE NOT IN THE BUDGET TWICE.",
    "",
    "        - THE ADMINISTRATOR, MESSA",
    0
};

static void scene_memo(void)
{
    u8 i;
    if (!begin_scene()) return;
    for (i = 0; memo[i]; ++i) {
        type_at(1, 2 + i, memo[i]);
        tick(20);
    }
    scene_end();
}

/* ---- scene 3: launch ---------------------------------------------- */
static const char* const rocket[7] = {
    "   /\\   ",
    "  |  |  ",
    "  |ME|  ",
    "  |SS|  ",
    "  |A |  ",
    " /|  |\\ ",
    "/_|__|_\\"
};
static const char* const flame[2] = { "  *##*  ", "  #**#  " };
static const char* const flame2[2] = { "   **   ", "   ##   " };
static const char blank8[] = "        ";

static void draw_rocket(s8 y, u8 f)
{
    u8 i;
    for (i = 0; i < 7; ++i) put_at(16, y + i, rocket[i]);
    put_at(16, y + 7, flame[f]);
    put_at(16, y + 8, flame2[f]);
    if (y + 9 <= 20) put_at(16, y + 9, blank8);
}

static void scene_launch(void)
{
    s8 y;
    u8 i, f = 0;
    char cd[2];
    if (!begin_scene()) return;

    for (i = 0; i < 40; ++i) cputcxy(XO + i, 22, '=');
    for (i = 13; i < 22; ++i) cputcxy(XO + 12, i, 'H');
    type_at(6, 1, "MESSA SPACEPORT, FLORIDA-ISH");
    draw_rocket(13, 0);
    put_at(16, 20, blank8);
    put_at(16, 21, blank8);

    cd[1] = 0;
    for (i = 5; i > 0; --i) {
        cputsxy(XO + 15, 4, "T-MINUS ");
        cd[0] = '0' + i;
        cputs(cd);
        tick(200);
    }
    cputsxy(XO + 15, 4, "IGNITION!");
    for (i = 0; i < 6; ++i) {
        put_at(16, 20, flame[i & 1]);
        put_at(10, 21, (i & 1) ? "( (  )        (  ) )" : " (  ( )      ( )  ) ");
        tick(40);
    }
    cputsxy(XO + 15, 4, "LIFTOFF! ");
    clip_top = 6;
    for (y = 13; y > -4; --y) {
        draw_rocket(y, f);
        f ^= 1;
        tick(y > 8 ? 40 : 18);
    }
    clip_top = 1;
    put_at(10, 21, "                    ");
    put_at(16, 20, blank8);
    type_at(4, 8, "MISSION CONTROL CHEERS. SOMEONE");
    type_at(4, 9, "SPILLS COFFEE ON THE MAIN CONSOLE.");
    type_at(4, 11, "IT IS FINE. IT WAS DECAF.");
    scene_end();
}

/* ---- scene 4: the trip out ---------------------------------------- */
static const char* const moon_s[1] = { "()" };
static const char* const moon_m[3] = { " .--. ", "(  o )", " '--' " };
static const char* const moon_l[7] = {
    "   .-----.   ",
    " .'  o    '. ",
    "/  .   O    \\",
    "|     .   o |",
    "\\  O     .  /",
    " '.   .   .' ",
    "   '-----'   "
};

static void scene_transit(void)
{
    u8 i;
    if (!begin_scene()) return;
    for (i = 0; i < 45; ++i) {
        cputcxy(XO + rand() % 40, 1 + rand() % 14, (i & 3) ? '.' : '*');
    }
    put_at(2, 6, " .-. ");
    put_at(2, 7, "( E )");
    put_at(2, 8, " '-' ");

    put_at(30, 7, moon_s[0]);
    type_at(1, 17, "FLIGHT LOG, DAY 1: LAUNCH NOMINAL.");
    tick(150);
    put_at(30, 7, "  ");
    for (i = 0; i < 3; ++i) put_at(28, 6 + i, moon_m[i]);
    type_at(1, 18, "DAY 2: SOMEONE MICROWAVED FISH.");
    tick(150);
    for (i = 0; i < 3; ++i) put_at(28, 6 + i, "      ");
    for (i = 0; i < 7; ++i) put_at(26, 4 + i, moon_l[i]);
    type_at(1, 19, "DAY 3: THE MOON KEEPS GETTING BIGGER.");
    type_at(1, 20, "       PILOT SAYS THAT IS GOOD.");
    scene_end();
}

/* ---- scene 5: landing --------------------------------------------- */
static const char* const lander[3] = { "  _[]_  ", " |____| ", " /    \\ " };

static void scene_landing(void)
{
    s8 y;
    u8 i;
    if (!begin_scene()) return;

    put_at(0, 19, "   _/\\_        .      ___/\\__     .   ");
    put_at(0, 20, " .   :   .  :    .  :    .   :  .   : ");
    put_at(0, 21, "   :   .   .   :   .   .  :    .   .  ");

    for (y = 1; y <= 15; ++y) {
        if (y > 1) put_at(16, y - 1, blank8);
        for (i = 0; i < 3; ++i) put_at(16, y + i, lander[i]);
        put_at(16, y + 3, (y & 1) ? "   VV   " : "   **   ");
        tick(45);
    }
    put_at(12, 18, ". :''..:  :..'': .");
    tick(60);
    put_at(12, 18, "                  ");
    put_at(16, 18, "_/    \\_");

    type_at(1, 2,  "MESSA: TURKEY, REPORT YOUR STATUS.");
    tick(60);
    type_at(1, 4,  "COMMANDER: THE TURKEY HAS LANDED.");
    tick(90);
    type_at(1, 6,  "MESSA: ...WE REALLY NEED TO RENAME");
    type_at(1, 7,  "       THAT LANDER.");
    scene_end();
}

/* ---- scene 6: briefing -------------------------------------------- */
static const char* const brief[] = {
    " MISSION BRIEFING ",
    "",
    "YOUR CREW OF 6 LIVES IN THE LANDER.",
    "EACH TURN, EVERY CREWMEMBER USES",
    "1 OXYGEN, 1 WATER AND 1 FOOD.",
    "",
    "* MINE ICE, SPLIT IT INTO OXYGEN,",
    "  AND GROW FOOD IN GREENHOUSES.",
    "* SOLAR ONLY WORKS BY DAY. NIGHT",
    "  LASTS 4 TURNS: STORE POWER.",
    "* SEND ROVERS TO EXPLORE ANOMALIES.",
    "* ORDER SUPPLIES FROM MESSA. SELL",
    "  HELIUM-3 BACK TO PAY FOR THEM.",
    "",
    "TO WIN: RESEARCH THE LUNAR CHARTER,",
    "GROW TO 25 CREW, KEEP MORALE 50%+.",
    "AND KEEP MESSA'S SUPPORT ABOVE 0%.",
    0
};

static void scene_brief(void)
{
    u8 i;
    if (!begin_scene()) return;
    revers(1);
    put_at(10, 2, brief[0]);
    revers(0);
    for (i = 1; brief[i]; ++i) {
        type_at(2, 2 + i, brief[i]);
    }
    scene_end();
}

void intro(void)
{
    skip_all = 0;
    scene_logo();
    scene_memo();
    scene_launch();
    scene_transit();
    scene_landing();
    scene_brief();
    clrscr();
}

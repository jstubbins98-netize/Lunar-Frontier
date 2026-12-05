/* Screen layout, panels, message log and menus. */
#include <stdlib.h>
#include <string.h>
#include "game.h"

static char logbuf[MSG_LINES][SCR_W];
static char nbuf[8];

/* ---- small helpers ------------------------------------------------ */
void put_num(s16 n)
{
    itoa(n, nbuf, 10);
    cputs(nbuf);
}

void put_signed(s16 n)
{
    if (n >= 0) cputc('+');
    put_num(n);
}

/* clear from the cursor to the end of the current line.  Text that
 * ended exactly at the right edge has already wrapped the cursor to
 * column 0 of the next row, which must be left alone. */
static void clear_eol(void)
{
    u8 x = wherex();
    if (x) cclear(SCR_W - x);
}

/* clear from the cursor to the end of the side panel */
static void clear_panel_eol(void)
{
    clear_eol();
}

u8 wait_key(void)
{
    u8 k;
    while (!kbhit()) ++seed;
    k = cgetc();
    if (k >= 'a' && k <= 'z') k -= 32;
    return k;
}

void ui_init(void)
{
    clrscr();
    revers(0);
}

/* ---- message log -------------------------------------------------- */
void msg_clear(void)
{
    memset(logbuf, 0, sizeof(logbuf));
}

void msg(const char* s)
{
    u8 i;
    for (i = 0; i < MSG_LINES - 1; ++i) {
        strcpy(logbuf[i], logbuf[i + 1]);
    }
    strncpy(logbuf[MSG_LINES - 1], s, SCR_W - 2);
    logbuf[MSG_LINES - 1][SCR_W - 2] = 0;
    draw_msgs();
}

void draw_msgs(void)
{
    u8 i;
    for (i = 0; i < MSG_LINES; ++i) {
        gotoxy(0, ROW_MSG + i);
        if (i == MSG_LINES - 1 && logbuf[i][0]) cputc('>');
        else cputc(' ');
        cputs(logbuf[i]);
        clear_eol();
    }
}

/* ---- status bar --------------------------------------------------- */
void draw_status(void)
{
    u8 ph = (u8)((turn - 1) % (DAY_TURNS * 2));
    sb_clear();
    sb_str(" LUNAR FRONTIER  TURN ");
    sb_num(turn);
    if (ph < DAY_TURNS) {
        sb_str("  DAY ");
        sb_num(ph + 1);
    } else {
        sb_str("  NIGHT ");
        sb_num(ph - DAY_TURNS + 1);
    }
    sb_str("/4");
#ifdef __APPLE2ENH__
    sb_str("      MESSA LUNAR COLONY COMMAND");
#endif
    revers(1);
    cputsxy(0, 0, sbuf);
    clear_eol();
    revers(0);
}

/* ---- side panel --------------------------------------------------- */
static void plabel(u8 row, const char* label)
{
    gotoxy(PANEL_X, row);
    cputs(label);
}

/* resource line: value goes inverse when it will run out within 3 turns */
static void pres(u8 row, const char* label, s16 val, s16 delta)
{
    plabel(row, label);
    if (delta < 0 && val + delta * 3 < 0) revers(1);
    put_num(val);
    revers(0);
    cputc(' ');
    put_signed(delta);
    clear_panel_eol();
}

void draw_panel(void)
{
    u8 i, eta = 0;

    revers(1);
    gotoxy(PANEL_X, VIEW_Y);
    cputs("COLONY STATUS");
    clear_panel_eol();
    revers(0);

    plabel(2, "CREW  ");
    if (crew > housing) revers(1);
    put_num(crew);
    cputc('/');
    put_num(housing);
    revers(0);
    clear_panel_eol();

    plabel(3, "IDLE  ");
    put_num(idle);
    clear_panel_eol();

    pres(4, "O2    ", o2, d_o2);
    pres(5, "H2O   ", water, d_water);
    pres(6, "FOOD  ", food, d_food);
    pres(7, "METAL ", metal, d_metal);
    pres(8, "HE-3  ", he3, d_he3);

    plabel(9, "POWER ");
    if (pwr_pct < 100) revers(1);
    put_num(p_gen);
    cputc('/');
    put_num(p_use);
    revers(0);
    clear_panel_eol();

    plabel(10, "BATT  ");
    put_num(battery);
    cputc('/');
    put_num(bat_cap);
    clear_panel_eol();

    plabel(11, "FUNDS $");
    put_num(funds);
    clear_panel_eol();

    plabel(12, "MORALE ");
    if (morale < 30) revers(1);
    put_num(morale);
    cputc('%');
    revers(0);
    clear_panel_eol();

    plabel(13, "SUPPORT ");
    if (support < 20) revers(1);
    put_num(support);
    cputc('%');
    revers(0);
    clear_panel_eol();

    plabel(14, "SCI   ");
    put_num(rprog);
    cputc(' ');
    put_signed(d_sci);
    clear_panel_eol();

    gotoxy(PANEL_X, 15);
    if (cur_tech == NT) {
        cputs(HAS_TECH(TECH_CHARTER) ? "CHARTER SIGNED" : "NO RESEARCH");
    } else {
        strncpy(sbuf, tech_name[cur_tech], PANEL_W);
        sbuf[PANEL_W] = 0;
        cputs(sbuf);
    }
    clear_panel_eol();

    for (i = 0; i < nord; ++i) {
        if (eta == 0 || ord_turn[i] - turn < eta) eta = (u8)(ord_turn[i] - turn);
    }
    plabel(16, "ROVERS ");
    put_num(nrov);
    if (nord) {
        cputs(" SHIP ");
        put_num(eta);
    }
    clear_panel_eol();
}

/* ---- info line ---------------------------------------------------- */
void draw_info(void)
{
    u8 m = map[cy][cx];
    u8 b = bmap[cy][cx];
    s8 r = rover_at(cx, cy);

    sb_clear();
    if (!(m & EXPLORED)) {
        sb_str("UNEXPLORED TERRITORY");
    } else {
        sb_str(t_name[m & TMASK]);
        if (b) {
            --b;
            sb_str(": ");
            sb_str(b_name[bt[b]]);
            if (!bon[b]) sb_str(" (NO CREW)");
        }
        if (r >= 0) {
            sb_str(" ROVER ");
            sb_num(r + 1);
        }
    }
    sbuf[SCR_W - 1] = 0;
    cputsxy(0, ROW_INFO, sbuf);
    clear_eol();
}

void draw_keys(void)
{
    cputsxy(0, ROW_KEYS,     "IJKM/ARROWS MOVE  B BUILD  D DEMOLISH");
    clear_eol();
    cputsxy(0, ROW_KEYS + 1, "R RESEARCH S SUPPLY V ROVER E END ? HELP");
}

void draw_frame(void)
{
    chlinexy(0, ROW_SEP, SCR_W);
    cvlinexy(VIEW_W, VIEW_Y, VIEW_H);
}

void redraw_all(void)
{
    clrscr();
    draw_status();
    draw_map();
    draw_frame();
    draw_panel();
    draw_info();
    draw_msgs();
    draw_keys();
}

void clear_area(void)
{
    u8 y;
    for (y = VIEW_Y; y < ROW_SEP; ++y) cclearxy(0, y, SCR_W);
}

static void title(const char* s)
{
    revers(1);
    cputsxy(0, VIEW_Y, s);
    clear_eol();
    revers(0);
}

static void line_at(u8 y, const char* s)
{
    cclearxy(0, y, SCR_W);
    cputsxy(0, y, s);
}

u8 confirm(const char* q)
{
    u8 k;
    revers(1);
    cputsxy(0, ROW_INFO, q);
    revers(0);
    clear_eol();
    k = wait_key();
    draw_info();
    return (u8)(k == 'Y');
}

/* ---- build menu --------------------------------------------------- */
static const char* const why_not[5] = {
    "OK", "LOCKED", "NO SITE", "NO METAL", "NO FUNDS"
};

static void build_list(void)
{
    u8 t, row;
    for (t = B_HAB; t < B_COUNT; ++t) {
        row = 3 + (t - B_HAB);
        gotoxy(1, row);
        cputc(b_char[t]);
        cputc(' ');
        cputs(b_name[t]);
        gotoxy(19, row);
        put_num(building_metal(t));
        cputs("M $");
        put_num(b_funds[t]);
        gotoxy(29, row);
        cputs(why_not[can_build(t, cx, cy)]);
        clear_eol();
    }
    sb_clear();
    sb_str("METAL ");
    sb_num(metal);
    sb_str("   FUNDS $");
    sb_num(funds);
    line_at(15, sbuf);
}

void menu_build(void)
{
    u8 m = map[cy][cx];
    u8 ter = m & TMASK;
    u8 t, k, r;
    const char* why = 0;

    if (!(m & EXPLORED))            why = "UNEXPLORED. SEND A ROVER FIRST.";
    else if (bmap[cy][cx])          why = "SOMETHING IS ALREADY BUILT HERE.";
    else if (ter == T_CRATER || ter == T_RIDGE) why = "TOO STEEP TO BUILD ON.";
    else if (ter == T_SITE)         why = "SEND A ROVER TO STUDY THIS FIRST.";
    else if (!near_colony(cx, cy))  why = "TOO FAR: STAY WITHIN 2 OF COLONY.";
    if (why) { msg(why); return; }

    clear_area();
    sb_clear();
    sb_str(" BUILD ON ");
    sb_str(t_name[ter]);
    title(sbuf);
    build_list();
    line_at(16, "LETTER TO BUILD, ? INFO, ESC CANCEL");

    for (;;) {
        k = wait_key();
        if (k == CH_ESC) break;
        if (k == '?') { show_help(); break; }
        for (t = B_HAB; t < B_COUNT; ++t) {
            if (b_char[t] == k) break;
        }
        if (t >= B_COUNT) continue;
        r = can_build(t, cx, cy);
        if (r == 0) { build(t, cx, cy); break; }
        sb_clear();
        sb_str(b_name[t]);
        sb_str(": ");
        if (r == 1) sb_str("NEEDS RESEARCH");
        else if (r == 2) sb_str(t == B_ICE ? "MUST GO ON ICE *" :
                                t == B_HE3 ? "MUST GO ON HE-3 %" : "NOT ON ICE");
        else sb_str(why_not[r]);
        line_at(16, sbuf);
    }
    redraw_all();
}

/* ---- research menu ------------------------------------------------ */
static void research_list(void)
{
    u8 t, row;
    for (t = 0; t < TECH_COUNT; ++t) {
        row = 3 + t;
        gotoxy(1, row);
        cputc('1' + t);
        cputc(' ');
        if (t == cur_tech) revers(1);
        cputs(tech_name[t]);
        revers(0);
        gotoxy(22, row);
        put_num(tech_cost[t]);
        gotoxy(27, row);
        if (HAS_TECH(t)) cputs("DONE");
        else if (t == cur_tech) cputs("<< GOAL");
        else if (!tech_available(t)) cputs("LOCKED");
        clear_eol();
    }
    sb_clear();
    sb_str("SCIENCE BANKED ");
    sb_num(rprog);
    sb_str("  (");
    sb_signed(d_sci);
    sb_str(" PER TURN)");
    line_at(13, sbuf);
}

void menu_research(void)
{
    u8 k, t;
    clear_area();
    title(" MESSA RESEARCH DIVISION");
    research_list();
    line_at(16, "1-9 SET GOAL, ESC DONE");

    for (;;) {
        k = wait_key();
        if (k == CH_ESC || k == K_RET) break;
        if (k < '1' || k > '9') continue;
        t = k - '1';
        line_at(14, tech_desc[t]);
        if (HAS_TECH(t)) {
            line_at(15, "ALREADY RESEARCHED.");
        } else if (!tech_available(t)) {
            sb_clear();
            sb_str("NEEDS ");
            sb_str(tech_name[tech_pre1[t]]);
            if (tech_pre2[t] != NT) {
                sb_str(" + ");
                sb_str(tech_name[tech_pre2[t]]);
            }
            sbuf[SCR_W - 1] = 0;
            line_at(15, sbuf);
        } else {
            cur_tech = t;
            line_at(15, "RESEARCH GOAL SET.");
            research_list();
        }
    }
    redraw_all();
}

/* ---- supply menu -------------------------------------------------- */
static void supply_list(void)
{
    u8 i;
    for (i = 0; i < SUP_COUNT; ++i) {
        gotoxy(1, 4 + i);
        cputc('1' + i);
        cputc(' ');
        cputs(sup_name[i]);
        gotoxy(17, 4 + i);
        cputc('+');
        put_num(sup_amt[i]);
        gotoxy(23, 4 + i);
        cputc('$');
        put_num(sup_cost[i]);
        clear_eol();
    }
    gotoxy(1, 11);
    cputs("7 SELL HE-3: ");
    put_num(he3);
    cputs(HAS_TECH(TECH_DRIVER) ? " AT $30" : " AT $15");
    clear_eol();

    sb_clear();
    sb_str("FUNDS $");
    sb_num(funds);
    sb_str("   IN TRANSIT: ");
    sb_num(nord);
    line_at(13, sbuf);
}

void menu_supply(void)
{
    u8 k;
    clear_area();
    title(" MESSA SUPPLY OFFICE, EARTH");
    line_at(2, "ROCKETS TAKE 3 TURNS (2 WITH A PAD)");
    supply_list();
    line_at(16, "1-7 CHOOSE, ESC DONE");

    for (;;) {
        k = wait_key();
        if (k == CH_ESC || k == K_RET) break;
        if (k >= '1' && k <= '6') order_supply(k - '1');
        else if (k == '7') sell_he3();
        else continue;
        compute_economy();
        supply_list();
    }
    redraw_all();
}

/* ---- help --------------------------------------------------------- */
static const char* const help1[] = {
    " COMMANDER'S HANDBOOK  (1 OF 2)",
    "",
    "IJKM / ARROWS  MOVE THE CURSOR",
    "B  BUILD AT THE CURSOR",
    "D  DEMOLISH (REFUNDS HALF THE METAL)",
    "V  DRIVE ROVERS (V AGAIN = NEXT ROVER)",
    "R  RESEARCH     S  MESSA SUPPLIES",
    "C  CENTER ON THE LANDER",
    "E  END THE TURN",
    "",
    "MAP: . PLAIN  : HIGHLAND  # ORE",
    "     * ICE    % HE-3      = LAVA TUBE",
    "     O CRATER ^ RIDGE     ? ANOMALY",
    "     @ ROVER  INVERSE LETTER = BUILDING",
    "     PLAIN LETTER = UNSTAFFED BUILDING",
    0
};

static const char* const help2[] = {
    " COMMANDER'S HANDBOOK  (2 OF 2)",
    "H HABITAT       HOUSES 4 CREW",
    "S SOLAR ARRAY   +4 POWER, DAY ONLY",
    "B BATTERY BANK  STORES 30 POWER",
    "I ICE MINE      +8 WATER, ON ICE *",
    "E ELECTROLYZER  2 WATER INTO 6 O2",
    "G GREENHOUSE    2 WATER INTO 6 FOOD",
    "M REGOLITH MINE +2 METAL, MORE ON : #",
    "L SCIENCE LAB   +3 RESEARCH",
    "P LAUNCH PAD    FAST ROCKETS, EXPORTS",
    "X HE-3 EXTRACT  +2 HE-3, ON %",
    "F FISSION       +12 POWER DAY+NIGHT",
    "I E G M L X F EACH NEED 1 CREW.",
    "EACH CREW USES 1 O2 1 WATER 1 FOOD.",
    "SELL HE-3 TO MESSA TO RAISE FUNDS.",
    0
};

static void help_page(const char* const* p)
{
    u8 y = VIEW_Y;
    clear_area();
    title(p[0]);
    ++p;
    while (*p && y < ROW_SEP - 1) {
        ++y;
        line_at(y, *p);
        ++p;
    }
}

void show_help(void)
{
    help_page(help1);
    msg("PRESS A KEY FOR PAGE 2.");
    if (wait_key() != CH_ESC) {
        help_page(help2);
        msg("PRESS A KEY TO RETURN.");
        wait_key();
    }
    redraw_all();
}

/* ---- end of game -------------------------------------------------- */
static void center(u8 y, const char* s)
{
    cputsxy((SCR_W - (u8)strlen(s)) / 2, y, s);
}

void end_screen(void)
{
    clrscr();
    if (game_over == 1) {
        revers(1);
        center(3, " THE LUNAR CHARTER IS SIGNED! ");
        revers(0);
        center(6, "MESSA DECLARES YOUR SETTLEMENT");
        center(7, "THE FIRST PERMANENT HUMAN COLONY");
        center(8, "ON THE MOON.");
        center(10, "THE ADMINISTRATOR TAKES ALL THE");
        center(11, "CREDIT AT THE PRESS CONFERENCE.");
    } else {
        revers(1);
        center(3, " MISSION FAILED ");
        revers(0);
        center(6, end_reason);
        center(8, "MESSA WILL FORM A COMMITTEE TO");
        center(9, "STUDY WHAT WENT WRONG.");
    }
    sb_clear();
    sb_str("TURNS: ");
    sb_num(turn);
    sb_str("  CREW: ");
    sb_num(crew);
    sb_str("  BUILDINGS: ");
    sb_num(nb);
    center(14, sbuf);
    center(20, "PRESS RETURN FOR A NEW COLONY");
    while (wait_key() != K_RET) { }
}

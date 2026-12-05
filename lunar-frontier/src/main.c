/*
 * LUNAR FRONTIER
 * A MESSA colony simulation for the Apple IIe (original and enhanced).
 */
#include <stdlib.h>
#include "game.h"

static void move_cursor(s8 dx, s8 dy)
{
    u8 ox = cx, oy = cy;
    s16 nx = (s16)cx + dx;
    s16 ny = (s16)cy + dy;
    if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H) return;
    cx = (u8)nx;
    cy = (u8)ny;
    if (scroll_to_cursor()) {
        draw_map();
    } else {
        draw_cell(ox, oy);
        draw_cell(cx, cy);
    }
    draw_info();
}

static void jump_cursor(u8 x, u8 y)
{
    u8 ox = cx, oy = cy;
    cx = x;
    cy = y;
    if (scroll_to_cursor()) {
        draw_map();
    } else {
        draw_cell(ox, oy);
        draw_cell(cx, cy);
    }
}

/* translate a key into a direction; returns 0 if it is not one */
static u8 key_dir(u8 k, s8* dx, s8* dy)
{
    *dx = 0;
    *dy = 0;
    switch (k) {
    case K_LEFT:  case 'J': *dx = -1; break;
    case K_RIGHT: case 'K': *dx = 1;  break;
    case K_UP:    case 'I': *dy = -1; break;
    case K_DOWN:  case 'M': *dy = 1;  break;
    default: return 0;
    }
    return 1;
}

static void rover_info(u8 r)
{
    sb_clear();
    sb_str("ROVER ");
    sb_num(r + 1);
    sb_str(": ");
    sb_num(rmov[r]);
    sb_str(" MOVES. V NEXT, ESC DONE");
    revers(1);
    cputsxy(0, ROW_INFO, sbuf);
    revers(0);
    cclear(SCR_W - 1 - wherex());
}

static void rover_mode(void)
{
    u8 r, k, res;
    s8 dx, dy;

    if (nrov == 0) {
        msg("NO ROVERS. ORDER ONE FROM MESSA (S).");
        return;
    }
    for (r = 0; r < nrov && rmov[r] == 0; ++r) { }
    if (r >= nrov) r = 0;

    for (;;) {
        jump_cursor(rx[r], ry[r]);
        rover_info(r);
        k = wait_key();
        if (key_dir(k, &dx, &dy)) {
            res = rover_move(r, dx, dy);
            if (res == 1) msg("ROVER BATTERY FLAT UNTIL NEXT TURN.");
            else if (res == 2) msg("THAT'S THE EDGE OF THE SURVEY ZONE.");
            else if (res == 3) msg("A RIDGE BLOCKS THE ROVER.");
            else {
                cx = rx[r];
                cy = ry[r];
                scroll_to_cursor();
                draw_map();
                draw_panel();
            }
        } else if (k == 'V') {
            r = (r + 1) % nrov;
        } else if (k == CH_ESC || k == K_RET || k == ' ') {
            break;
        }
    }
    draw_info();
}

static void do_demolish(void)
{
    u8 b = bmap[cy][cx];
    if (!b) { msg("NOTHING TO DEMOLISH HERE."); return; }
    if (bt[b - 1] == B_LANDER) { msg("THE LANDER STAYS. YOU LIVE THERE."); return; }
    sb_clear();
    sb_str("SCRAP THE ");
    sb_str(b_name[bt[b - 1]]);
    sb_str("? (Y/N)");
    if (confirm(sbuf)) {
        demolish(cx, cy);
        draw_map();
        draw_panel();
        draw_info();
    }
}

static void do_end_turn(void)
{
    sb_clear();
    sb_str("-- TURN ");
    sb_num(turn);
    sb_str(" ENDS --");
    msg(sbuf);
    end_turn();
    draw_status();
    draw_map();
    draw_panel();
    draw_info();
}

static void play(void)
{
    u8 k;
    s8 dx, dy;
    while (!game_over) {
        k = wait_key();
        if (key_dir(k, &dx, &dy)) {
            move_cursor(dx, dy);
            continue;
        }
        switch (k) {
        case 'B': menu_build(); break;
        case 'D': do_demolish(); break;
        case 'R': menu_research(); break;
        case 'S': menu_supply(); break;
        case 'V': rover_mode(); break;
        case 'E': do_end_turn(); break;
        case 'C': jump_cursor(lander_x, lander_y); draw_info(); break;
        case '?': case '/': show_help(); break;
        }
    }
}

void main(void)
{
#ifdef __APPLE2ENH__
    videomode(VIDEOMODE_80COL);
#endif
    ui_init();
    intro();
    for (;;) {
        new_game();
        msg_clear();
        msg("WELCOME, COMMANDER. PRESS ? FOR HELP.");
        msg("TIP: PUT AN ICE MINE (I) ON ICE (*).");
        redraw_all();
        play();
        end_screen();
    }
}

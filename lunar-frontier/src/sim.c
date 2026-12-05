/* Colony simulation: economy, turns, building, rovers, supplies, events. */
#include <stdlib.h>
#include <string.h>
#include "game.h"

static u8 rnd(u8 n)
{
    return (u8)(rand() % n);
}

u8 is_day(void)
{
    return (u8)(((turn - 1) % (DAY_TURNS * 2)) < DAY_TURNS);
}

static u8 rover_moves(void)
{
    return HAS_TECH(TECH_ROVER) ? 3 : 2;
}

static u8 has_pad(void)
{
    u8 i;
    for (i = 0; i < nb; ++i) {
        if (bt[i] == B_PAD) return 1;
    }
    return 0;
}

static void add_building(u8 t, u8 x, u8 y)
{
    if (nb >= MAX_B) return;
    bx[nb] = x;
    by[nb] = y;
    bt[nb] = t;
    bon[nb] = 0;
    ++nb;
    bmap[y][x] = nb;
}

static void remove_building(u8 i)
{
    u8 last = nb - 1;
    bmap[by[i]][bx[i]] = 0;
    if (i != last) {
        bx[i] = bx[last];
        by[i] = by[last];
        bt[i] = bt[last];
        bon[i] = bon[last];
        bmap[by[i]][bx[i]] = i + 1;
    }
    --nb;
}

void new_game(void)
{
    srand(seed);
    gen_map();

    nb = 0;
    nord = 0;
    add_building(B_LANDER, lander_x, lander_y);

    nrov = 1;
    rx[0] = lander_x + 1;
    ry[0] = lander_y;
    rmov[0] = 2;

    o2 = 50; water = 40; food = 50; metal = 60; he3 = 0;
    funds = 400; battery = 10; morale = 70; support = 50;
    crew = 6; grow = 0; turn = 1;
    techs = 0; cur_tech = NT; rprog = 0; flare = 0;
    game_over = 0; end_reason = "";

    cx = lander_x; cy = lander_y;
    vx = 0; vy = 0;
    scroll_to_cursor();
    compute_economy();
}

static s16 scale(s16 x, s16 factor)
{
    /* x * factor / 100 without overflowing 16 bits */
    return (x * (factor >> 2)) / 25;
}

void compute_economy(void)
{
    u8 i, p, t, avail, day, ter;
    s16 wp = 0, wu = 0, op = 0, fp = 0, mp = 0, hp = 0, sp = 0;
    s16 factor, cw, avail_p;

    day = is_day();

    /* assign crew to jobs, life support first */
    avail = crew;
    for (i = 0; i < nb; ++i) bon[i] = (u8)(b_crew[bt[i]] == 0);
    for (p = 0; p < STAFF_N; ++p) {
        t = staff_prio[p];
        for (i = 0; i < nb && avail; ++i) {
            if (bt[i] == t) { bon[i] = 1; --avail; }
        }
    }
    idle = avail;

    housing = 0; p_gen = 0; p_use = 0; bat_cap = 10;
    for (i = 0; i < nb; ++i) {
        if (!bon[i]) continue;
        t = bt[i];
        ter = map[by[i]][bx[i]] & TMASK;
        p_use += b_puse[t];
        switch (t) {
        case B_LANDER: p_gen += 3; housing += 6; break;
        case B_HAB:
            housing += (ter == T_TUBE && HAS_TECH(TECH_TUBE)) ? 10 : 4;
            break;
        case B_SOLAR:  if (day) p_gen += 4; break;
        case B_BATT:   bat_cap += 30; break;
        case B_FISS:   p_gen += 12; break;
        case B_ICE:    wp += 8; break;
        case B_ELEC:   wu += 2; op += 6; break;
        case B_GREEN:
            wu += 2; op += 1;
            fp += HAS_TECH(TECH_HYDRO) ? 9 : 6;
            break;
        case B_MINE:
            mp += (ter == T_ORE) ? 5 : (ter == T_HIGH) ? 3 : 2;
            break;
        case B_LAB:    sp += 3; break;
        case B_HE3:    hp += 2; break;
        }
    }

    avail_p = p_gen + battery;
    if (p_use == 0 || avail_p >= p_use) pwr_pct = 100;
    else pwr_pct = (u8)((avail_p * 100) / p_use);

    factor = pwr_pct;
    if (morale < 30) factor = factor * 3 / 4;
    if (flare) factor /= 2;
    if (factor < 100) {
        wp = scale(wp, factor); wu = scale(wu, factor);
        op = scale(op, factor); fp = scale(fp, factor);
        mp = scale(mp, factor); hp = scale(hp, factor);
        sp = scale(sp, factor);
    }

    /* the lander's own recycler and computer always run */
    wp += 2; op += 1; sp += 1;

    cw = HAS_TECH(TECH_RECYCLE) ? (crew + 1) / 2 : crew;
    d_water = wp - wu - cw;
    d_o2    = op - crew;
    d_food  = fp - crew;
    d_metal = mp;
    d_he3   = hp;
    d_sci   = sp;
}

u8 building_metal(u8 t)
{
    u8 m = b_metal[t];
    if (HAS_TECH(TECH_SINTER)) m -= m / 4;
    return m;
}

/* 0 ok, 1 locked, 2 wrong terrain, 3 no metal, 4 no funds */
u8 can_build(u8 t, u8 x, u8 y)
{
    u8 ter = map[y][x] & TMASK;
    if (b_tech[t] != NT && !HAS_TECH(b_tech[t])) return 1;
    if (t == B_ICE) { if (ter != T_ICE) return 2; }
    else if (t == B_HE3) { if (ter != T_HE3) return 2; }
    else if (ter == T_ICE) return 2;
    if (metal < building_metal(t)) return 3;
    if (funds < b_funds[t]) return 4;
    return 0;
}

void build(u8 t, u8 x, u8 y)
{
    metal -= building_metal(t);
    funds -= b_funds[t];
    add_building(t, x, y);
    reveal(x, y, 2);
    compute_economy();
    sb_clear();
    sb_str("BUILT ");
    sb_str(b_name[t]);
    sb_str(".");
    msg(sbuf);
}

void demolish(u8 x, u8 y)
{
    u8 i = bmap[y][x];
    u8 t;
    if (!i) return;
    --i;
    t = bt[i];
    metal += building_metal(t) / 2;
    remove_building(i);
    compute_economy();
    sb_clear();
    sb_str("SCRAPPED ");
    sb_str(b_name[t]);
    sb_str(". +");
    sb_num(building_metal(t) / 2);
    sb_str(" METAL");
    msg(sbuf);
}

/* ---- rovers ------------------------------------------------------- */
static void discovery(void)
{
    switch (rnd(6)) {
    case 0: metal += 20;   msg("SALVAGED A 1970S PROBE. +20 METAL"); break;
    case 1: water += 20;   msg("BURIED ICE POCKET! +20 WATER"); break;
    case 2: rprog += 25;   msg("STRANGE CRYSTALS! +25 RESEARCH"); break;
    case 3: support += 5;  msg("FOUND A 1971 GOLF BALL. SUPPORT +5"); break;
    case 4: morale += 10;  msg("PLANTED A MESSA FLAG. MORALE +10"); break;
    default: funds += 120; msg("METEORITE SAMPLE SOLD FOR $120"); break;
    }
    if (morale > 100) morale = 100;
    if (support > 100) support = 100;
}

/* 0 moved, 1 no moves left, 2 edge of map, 3 blocked by ridge */
u8 rover_move(u8 r, s8 dx, s8 dy)
{
    s16 nx = (s16)rx[r] + dx;
    s16 ny = (s16)ry[r] + dy;
    u8 ter;
    if (rmov[r] == 0) return 1;
    if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H) return 2;
    ter = map[ny][nx] & TMASK;
    if (ter == T_RIDGE) return 3;
    rx[r] = (u8)nx;
    ry[r] = (u8)ny;
    --rmov[r];
    reveal((u8)nx, (u8)ny, HAS_TECH(TECH_ROVER) ? 3 : 2);
    if (ter == T_SITE) {
        map[ny][nx] = T_PLAIN | EXPLORED;
        discovery();
    }
    return 0;
}

/* ---- MESSA supply office ------------------------------------------ */
void order_supply(u8 item)
{
    u8 i, pending = 0, eta;
    if (nord >= MAX_ORD) { msg("MESSA: OUR ROCKETS ARE ALL BOOKED."); return; }
    if (funds < sup_cost[item]) { msg("MESSA: INSUFFICIENT FUNDS."); return; }
    if (item == 5) {
        for (i = 0; i < nord; ++i) if (ord_type[i] == 5) ++pending;
        if (nrov + pending >= MAX_R) { msg("MESSA: 4 ROVERS IS PLENTY."); return; }
    }
    eta = has_pad() ? 2 : 3;
    funds -= sup_cost[item];
    ord_type[nord] = item;
    ord_turn[nord] = turn + eta;
    ++nord;
    sb_clear();
    sb_str("ORDERED ");
    sb_str(sup_name[item]);
    sb_str(". ETA ");
    sb_num(eta);
    sb_str(" TURNS.");
    msg(sbuf);
}

static void deliver(u8 item)
{
    switch (item) {
    case 0: o2 += sup_amt[0]; break;
    case 1: water += sup_amt[1]; break;
    case 2: food += sup_amt[2]; break;
    case 3: metal += sup_amt[3]; break;
    case 4: crew += sup_amt[4]; break;
    case 5:
        if (nrov < MAX_R) {
            rx[nrov] = lander_x;
            ry[nrov] = lander_y;
            rmov[nrov] = rover_moves();
            ++nrov;
        }
        break;
    }
    sb_clear();
    sb_str("MESSA ROCKET LANDED: ");
    sb_str(sup_name[item]);
    msg(sbuf);
}

void sell_he3(void)
{
    s16 amt, price;
    if (!HAS_TECH(TECH_DRIVER) && !has_pad()) {
        msg("BUILD A LAUNCH PAD TO EXPORT HE-3.");
        return;
    }
    if (he3 <= 0) { msg("NO HE-3 IN STORAGE."); return; }
    amt = he3 > 500 ? 500 : he3;
    price = HAS_TECH(TECH_DRIVER) ? 30 : 15;
    he3 -= amt;
    funds += amt * price;
    support += 1 + amt / 10;
    if (support > 100) support = 100;
    sb_clear();
    sb_str("SOLD ");
    sb_num(amt);
    sb_str(" HE-3 FOR $");
    sb_num(amt * price);
    msg(sbuf);
}

u8 tech_available(u8 t)
{
    if (HAS_TECH(t)) return 0;
    if (tech_pre1[t] != NT && !HAS_TECH(tech_pre1[t])) return 0;
    if (tech_pre2[t] != NT && !HAS_TECH(tech_pre2[t])) return 0;
    return 1;
}

/* ---- turn processing ---------------------------------------------- */
static void lose_crew(u8 n)
{
    crew = (crew > n) ? crew - n : 0;
    morale -= 15;
    support -= 8;
}

static void random_event(void)
{
    u8 i;
    if (turn < 4 || rnd(100) >= 22) return;
    switch (rnd(10)) {
    case 0:
        if (nb > 1) {
            i = 1 + rnd(nb - 1);       /* never the lander (index 0) */
            sb_clear();
            sb_str("METEORITES HIT THE ");
            sb_str(b_name[bt[i]]);
            sb_str("!");
            remove_building(i);
            msg(sbuf);
        }
        break;
    case 1: flare = 1; msg("SOLAR FLARE! OUTPUT HALVED NEXT TURN."); break;
    case 2:
        metal -= 10; if (metal < 0) metal = 0;
        msg("MOONQUAKE! REPAIRS COST 10 METAL.");
        break;
    case 3: support += 6; msg("MESSA MOON SELFIE GOES VIRAL. +6%"); break;
    case 4:
        funds -= 80; if (funds < 0) funds = 0;
        msg("CONGRESS ASKS 'WHY MOON?' -$80");
        break;
    case 5:
        o2 -= 8; if (o2 < 0) o2 = 0;
        msg("AIRLOCK SEAL LEAK! LOST 8 O2.");
        break;
    case 6: funds += 100; msg("MESSA FOUND $100 IN THE COUCH."); break;
    case 7: morale += 8; msg("CREW BIRTHDAY PARTY! MORALE +8"); break;
    case 8: morale += 5; msg("SCHOOLKIDS SENT DRAWINGS. MORALE +5"); break;
    default:
        if (nord) { ++ord_turn[0]; msg("SUPPLY ROCKET DELAYED BY 1 TURN."); }
        else { water += 10; msg("ROVER FOUND AN ICE POCKET. +10 H2O"); }
        break;
    }
}

void end_turn(void)
{
    s16 net;
    u8 i, shortage = 0;

    compute_economy();

    water += d_water;
    o2    += d_o2;
    food  += d_food;
    metal += d_metal;
    he3   += d_he3;
    rprog += d_sci;

    net = p_gen - p_use;
    battery += net;
    if (battery > bat_cap) battery = bat_cap;
    if (battery < 0) battery = 0;
    if (pwr_pct < 100) msg("BROWNOUT! COLONY IS SHORT ON POWER.");
    flare = 0;

    if (o2 < 0)    { o2 = 0;    lose_crew(2); shortage = 1; msg("OXYGEN RAN OUT! 2 CREW LOST."); }
    if (water < 0) { water = 0; lose_crew(1); shortage = 1; msg("WATER RAN OUT! 1 CREW LOST."); }
    if (food < 0)  { food = 0;  lose_crew(1); shortage = 1; msg("FOOD RAN OUT! 1 CREW LOST."); }

    if (!shortage) {
        if (crew > housing) { morale -= 4; msg("HABITATS ARE OVERCROWDED."); }
        else morale += 2;
    }
    if (morale > 100) morale = 100;
    if (morale < 0) morale = 0;
    if (morale < 20 && crew > 0) {
        --crew;
        msg("A HOMESICK CREWMEMBER WENT HOME.");
    }

    /* natural growth */
    if (!shortage && crew < housing && food > 20 && d_food > 0 && morale >= 60) {
        if (++grow >= 8) {
            grow = 0;
            ++crew;
            support += 3;
            msg("A BABY IS BORN ON THE MOON!");
        }
    }

    /* research */
    if (cur_tech != NT && rprog >= tech_cost[cur_tech]) {
        rprog -= tech_cost[cur_tech];
        techs |= (1u << cur_tech);
        support += 5;
        sb_clear();
        sb_str("RESEARCH DONE: ");
        sb_str(tech_name[cur_tech]);
        msg(sbuf);
        cur_tech = NT;
    }

    /* MESSA budget */
    funds += 10 + support / 2;

    random_event();

    for (i = 0; i < nrov; ++i) rmov[i] = rover_moves();

    ++turn;

    /* deliveries */
    for (i = 0; i < nord; ) {
        if (ord_turn[i] <= turn) {
            deliver(ord_type[i]);
            --nord;
            ord_type[i] = ord_type[nord];
            ord_turn[i] = ord_turn[nord];
        } else {
            ++i;
        }
    }

    i = (u8)((turn - 1) % (DAY_TURNS * 2));
    if (i == 0) msg("SUNRISE. SOLAR ARRAYS ARE ONLINE.");
    else if (i == DAY_TURNS) msg("LUNAR NIGHT FALLS: 4 TURNS OF DARK.");
    else if (i == DAY_TURNS - 1) msg("NIGHT IS COMING. STORE UP POWER.");

    if (cur_tech == NT && (turn & 3) == 0 && !HAS_TECH(TECH_CHARTER)) {
        msg("TIP: PICK A RESEARCH GOAL WITH R.");
    }

    if (support > 100) support = 100;
    if (morale > 100) morale = 100;

    if (crew == 0) {
        game_over = 2;
        end_reason = "THE LAST OF THE CREW IS GONE.";
    } else if (support <= 0) {
        game_over = 2;
        end_reason = "MESSA HAS CANCELLED THE PROGRAM.";
    } else if (HAS_TECH(TECH_CHARTER)) {
        if (crew >= WIN_CREW && morale >= WIN_MORALE) game_over = 1;
        else if ((turn & 3) == 0) msg("CHARTER NEEDS 25 CREW, 50% MORALE.");
    }

    compute_economy();
}

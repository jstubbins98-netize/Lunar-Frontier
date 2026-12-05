/* Static game tables. */
#include "game.h"

/* ---- terrain ------------------------------------------------------ */
const char t_ch[T_COUNT] = { '.', ':', 'O', '^', '*', '%', '#', '=', '?' };

const char* const t_name[T_COUNT] = {
    "MARE PLAIN", "HIGHLANDS", "CRATER", "RIDGE", "ICE DEPOSIT",
    "HE-3 REGOLITH", "ORE VEIN", "LAVA TUBE", "ANOMALY"
};

/* ---- buildings ---------------------------------------------------- */
const char* const b_name[B_COUNT] = {
    "", "COMMAND LANDER", "HABITAT", "SOLAR ARRAY", "BATTERY BANK",
    "ICE MINE", "ELECTROLYZER", "GREENHOUSE", "REGOLITH MINE",
    "SCIENCE LAB", "LAUNCH PAD", "HE-3 EXTRACTOR", "FISSION REACTOR"
};
/* map letter == build-menu hotkey */
const char b_char[B_COUNT]  = { ' ','C','H','S','B','I','E','G','M','L','P','X','F' };
const u8   b_metal[B_COUNT] = {  0,  0, 10,  6,  6,  8, 10, 12,  4, 15, 25, 15, 30 };
const u8   b_funds[B_COUNT] = {  0,  0, 40, 40, 30, 40, 60, 50, 30, 80,150, 80,200 };
const u8   b_crew[B_COUNT]  = {  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  0,  1,  1 };
const u8   b_puse[B_COUNT]  = {  0,  0,  1,  0,  0,  1,  2,  2,  1,  1,  1,  2,  0 };
const u8   b_tech[B_COUNT]  = { NT, NT, NT, NT, NT, NT, NT, NT, NT, NT, NT,
                                TECH_HE3, TECH_FISSION };

/* crew are assigned to jobs in this order: life support first */
const u8 staff_prio[7] = { B_ICE, B_ELEC, B_GREEN, B_FISS, B_MINE, B_HE3, B_LAB };

/* ---- research ----------------------------------------------------- */
const char* const tech_name[TECH_COUNT] = {
    "REGOLITH SINTERING", "HYDROPONICS II", "WATER RECYCLING",
    "ROVER AUTONOMY", "HE-3 EXTRACTION", "LAVA TUBE HABITATS",
    "FISSION POWER", "MASS DRIVER", "LUNAR CHARTER"
};
const char* const tech_desc[TECH_COUNT] = {
    "BUILDINGS COST 25% LESS METAL",
    "GREENHOUSES GROW +3 FOOD",
    "CREW DRINKS HALF AS MUCH WATER",
    "ROVERS MOVE 3 AND SEE FARTHER",
    "UNLOCKS THE HE-3 EXTRACTOR",
    "HABITATS ON LAVA TUBES HOUSE 10",
    "UNLOCKS THE FISSION REACTOR",
    "SELL HE-3 WITH NO PAD, AT 2X",
    "DECLARE THE FIRST LUNAR COLONY"
};
const u8 tech_cost[TECH_COUNT] = { 25, 30, 30, 20, 40, 40, 60, 80, 150 };
const u8 tech_pre1[TECH_COUNT] = { NT, NT, NT, NT, TECH_SINTER, TECH_SINTER,
                                   TECH_SINTER, TECH_HE3, TECH_FISSION };
const u8 tech_pre2[TECH_COUNT] = { NT, NT, NT, NT, NT, NT,
                                   TECH_RECYCLE, NT, TECH_DRIVER };

/* ---- MESSA supply catalogue --------------------------------------- */
const char* const sup_name[SUP_COUNT] = {
    "OXYGEN TANKS", "WATER", "FOOD PACKS", "METAL STOCK",
    "COLONISTS", "ROVER"
};
const u8 sup_amt[SUP_COUNT]  = { 30, 30, 30, 20,   2,  1 };
const u8 sup_cost[SUP_COUNT] = { 60, 60, 50, 80, 150, 90 };

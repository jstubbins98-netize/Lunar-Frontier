```
        __  __ _____ ____ ____    _
       |  \/  | ____/ ___/ ___|  / \
       | |\/| |  _| \___ \___ \ / _ \
       | |  | | |___ ___) |__) / ___ \
       |_|  |_|_____|____/____/_/   \_\

         M O O N   E X P L O R A T I O N ,
      S E T T L E M E N T   &   S N A C K S
           A D M I N I S T R A T I O N

                    presents

          L U N A R   F R O N T I E R

        A Simulation of Lunar Colonization
                for the Apple //e
```

---

# COMMANDER'S OPERATIONS MANUAL

### MESSA Document LF-84-001, Revision A
### Distribution: One (1) Commander

---

## TABLE OF CONTENTS

1. A Message From the Administrator
2. What's In The Box
3. System Requirements
4. Loading Instructions
5. Your Mission
6. The Command Display
7. Commanding the Colony
8. The Lunar Surface
9. Structures of the Colony
10. Keeping Everyone Alive
11. Day and Night on the Moon
12. Rovers and Exploration
13. The MESSA Research Division
14. The MESSA Supply Office
15. Morale and MESSA Support
16. Acts of Nature (and Congress)
17. Victory and Defeat
18. Strategy Tips From the Pros
19. Quick Reference Card
20. Limited Warranty

---

## 1. A MESSAGE FROM THE ADMINISTRATOR

Commander,

Congratulations! You were selected from a highly competitive field of one
(1) applicant to lead humanity's first permanent colony on the Moon.

MESSA is giving you a crew of six, a Command Lander full of supplies, a
rover, and about 14.6 million square miles of very empty real estate. In
return, MESSA asks only that you build a thriving lunar settlement, keep
the crew alive, and make the agency look good on the evening news.

Please do not lose the crew. They are not in the budget twice.

Sincerely,

*The Administrator*
*Moon Exploration, Settlement & Snacks Administration*

---

## 2. WHAT'S IN THE BOX

Your LUNAR FRONTIER package should contain:

- One (1) 5 1/4" program diskette
- This Commander's Operations Manual
- One (1) Quick Reference Card (Section 19; cut along the dotted line)
- One (1) commemorative MESSA freeze-dried snack (may not be included)

If anything is missing, MESSA regrets the error and has formed a committee
to study it.

---

## 3. SYSTEM REQUIREMENTS

LUNAR FRONTIER is supplied in two editions. Use the diskette that matches
your computer.

**APPLE //e EDITION (40 COLUMN)**
- Apple //e computer with 64K
- One Disk II drive, or compatible, in slot 6
- Monitor or television

**ENHANCED APPLE //e EDITION (80 COLUMN)**
- Enhanced Apple //e (65C02 processor)
- 80-Column Text Card or Extended 80-Column Text Card
- One Disk II drive, or compatible, in slot 6
- Monochrome monitor recommended for the 80-column display

*Not sure which you have? An Enhanced //e displays "Apple //e" at the top
of the screen when you turn it on. The original //e displays "Apple ][".*

DOS 3.3 and ProDOS are not required. LUNAR FRONTIER boots straight from the
disk.

---

## 4. LOADING INSTRUCTIONS

1. Turn off your Apple.
2. Insert the LUNAR FRONTIER diskette in drive 1, label side up. Close the
   drive door.
3. Turn on your Apple.
4. The drive will whir and the screen will read:

   ```
   LUNAR FRONTIER  LOADING...
   ```

5. A few seconds later, MESSA will present its compliments.

**THE OPENING FILM.** Before the mission begins, MESSA will show you a short
film covering your selection, the launch, the voyage, and the landing.

- Press **any key** to continue to the next scene.
- Press **ESC** to skip the film and go straight to the Moon.

*Do not remove the diskette while the drive's IN USE light is on. MESSA
cannot be held responsible for diskettes damaged by impatience.*

---

## 5. YOUR MISSION

Your crew has landed on the Mare plain in the Command Lander. Everything
you need to survive must be mined, grown, built, or ordered from Earth at
great expense.

**TO WIN**, you must achieve all three of the following:

1. Complete research on the **LUNAR CHARTER**
2. Grow the colony to **25 crew members**
3. Keep crew **morale at 50% or higher**

**YOU WILL LOSE** if:

- The last member of the crew is lost, **or**
- MESSA's **support** for the program falls to 0%, and the program is
  cancelled.

---

## 6. THE COMMAND DISPLAY

```
+-----------------------------------------+
| LUNAR FRONTIER  TURN 1  DAY 1/4         |  <- STATUS BAR
+------------------------+----------------+
|                        ! COLONY STATUS  |
|   . . : : . O O        ! CREW  6/6      |
|   . ? . : # . *        ! IDLE  6        |
|   . . . C @ . .        ! O2    50 -5    |
|   . = = . . : .        ! H2O   40 -4    |  <- SIDE PANEL
|                        ! FOOD  50 -6    |
|      THE MAP VIEW      ! ...            |
+------------------------+----------------+
| MARE PLAIN: COMMAND LANDER              |  <- INFORMATION LINE
|  BUILT SOLAR ARRAY.                     |
| >NIGHT IS COMING. STORE UP POWER.       |  <- MESSAGE LOG
| IJKM/ARROWS MOVE  B BUILD  D DEMOLISH   |
| R RESEARCH S SUPPLY V ROVER E END ? HELP|  <- COMMAND KEYS
+-----------------------------------------+
```

**THE STATUS BAR** shows the turn number and the lunar time of day.

**THE MAP VIEW** shows the part of the surface around your cursor. Your
cursor is the character shown in reverse video. The view scrolls when the
cursor nears an edge. Unexplored territory is blank.

**THE SIDE PANEL** is your colony report:

| Line | Meaning |
|---|---|
| CREW | Crew members / housing available |
| IDLE | Crew not assigned to a job |
| O2, H2O, FOOD | Stockpile, then change expected next turn |
| METAL, HE-3 | Stockpile, then change expected next turn |
| POWER | Power generated / power used |
| BATT | Energy stored in batteries / storage capacity |
| FUNDS | MESSA dollars available |
| MORALE | How happy the crew is |
| SUPPORT | How much MESSA (and the public) still believes in you |
| SCI | Research points banked, then points earned per turn |
| (Research) | Your current research goal |
| ROVERS | Rovers on hand, and turns until the next supply rocket |

**A WARNING IN REVERSE VIDEO** means trouble. A stockpile in reverse video
will run out within three turns at the current rate. CREW in reverse video
means the habitats are overcrowded. POWER in reverse video means a
brownout.

**THE INFORMATION LINE** describes the terrain and structure under your
cursor.

**THE MESSAGE LOG** shows the three most recent reports from your colony.
The newest is marked with a `>`.

---

## 7. COMMANDING THE COLONY

LUNAR FRONTIER is played in turns. Give as many orders as you like, then
press **E** to end the turn. Your colony then produces, consumes, grows, and
occasionally suffers.

| Key | Command |
|---|---|
| **ARROW KEYS** or **I J K M** | Move the cursor (I=up, M=down, J=left, K=right) |
| **B** | Build a structure at the cursor |
| **D** | Demolish the structure at the cursor |
| **R** | Visit the MESSA Research Division |
| **S** | Visit the MESSA Supply Office |
| **V** | Drive your rovers |
| **C** | Center the cursor on the Command Lander |
| **E** | End the turn |
| **?** | Commander's Handbook (on-screen help) |

*The I-J-K-M keys form a diamond under your right hand. Original //e
owners without arrow keys handy will find them most convenient.*

---

## 8. THE LUNAR SURFACE

The survey zone measures 64 by 40 sectors. Only the area around your
landing site has been mapped. Send rovers to map the rest.

| Symbol | Terrain | Notes |
|---|---|---|
| `.` | MARE PLAIN | Flat, dusty, ideal for building |
| `:` | HIGHLANDS | Mines here yield +3 metal |
| `#` | ORE VEIN | Mines here yield +5 metal |
| `*` | ICE DEPOSIT | Water ice in permanent shadow. Ice Mines only |
| `%` | HE-3 REGOLITH | Helium-3 rich soil. Needed for He-3 Extractors |
| `=` | LAVA TUBE | Ancient lava cave. Excellent shelter, with the right research |
| `O` | CRATER | Too steep to build on |
| `^` | RIDGE | Too steep to build on. Rovers can't cross |
| `?` | ANOMALY | Something unusual. Send a rover to investigate |
| `@` | ROVER | One of your rovers |

**STRUCTURES** are shown by their letter. A letter in **reverse video** is
a structure in operation. A letter in **normal video** has no crew assigned
and is not working.

---

## 9. STRUCTURES OF THE COLONY

Move the cursor to an empty, explored site and press **B**. The
construction menu lists every structure, its cost in metal (M) and MESSA
dollars ($), and whether it can be built there. Press the structure's
letter to build it. Press **ESC** to cancel.

**BUILDING RULES**

- New structures must be within **2 sectors** of an existing structure.
- Nothing may be built on craters, ridges, or uninvestigated anomalies.
- Ice deposits may hold **only** Ice Mines.
- He-3 Extractors may be built **only** on He-3 regolith.

| Key | Structure | Metal | $ | Crew | Power | Function |
|---|---|---|---|---|---|---|
| C | COMMAND LANDER | - | - | - | +3 | Houses 6. Makes +2 water, +1 O2, +1 research |
| H | HABITAT | 10 | 40 | - | -1 | Houses 4 crew |
| S | SOLAR ARRAY | 6 | 40 | - | +4 | Daytime only |
| B | BATTERY BANK | 6 | 30 | - | - | Stores 30 power |
| I | ICE MINE | 8 | 40 | 1 | -1 | +8 water. Ice only |
| E | ELECTROLYZER | 10 | 60 | 1 | -2 | Turns 2 water into 6 O2 |
| G | GREENHOUSE | 12 | 50 | 1 | -2 | Turns 2 water into 6 food, +1 O2 |
| M | REGOLITH MINE | 4 | 30 | 1 | -1 | +2 metal (+3 highlands, +5 ore) |
| L | SCIENCE LAB | 15 | 80 | 1 | -1 | +3 research |
| P | LAUNCH PAD | 25 | 150 | - | -1 | Faster rockets; allows He-3 export |
| X | HE-3 EXTRACTOR | 15 | 80 | 1 | -2 | +2 He-3. He-3 regolith only |
| F | FISSION REACTOR | 30 | 200 | 1 | +12 | Day and night |

*The He-3 Extractor and Fission Reactor must be researched before they can
be built.*

**CREW ASSIGNMENTS** are automatic. Crew are assigned to jobs in this
order:

1. Ice Mines
2. Electrolyzers
3. Greenhouses
4. Fission Reactors
5. Regolith Mines
6. He-3 Extractors
7. Science Labs

If you have more jobs than crew, the structures at the bottom of the list
stand idle.

**DEMOLITION.** Press **D** to scrap the structure under the cursor. You
get back half its metal. The Command Lander cannot be scrapped. You live
there.

---

## 10. KEEPING EVERYONE ALIVE

Every turn, **each crew member consumes**:

- 1 unit of OXYGEN
- 1 unit of WATER (half that with WATER RECYCLING research)
- 1 unit of FOOD

The side panel shows how each stockpile will change next turn. Keep those
numbers positive.

**IF A STOCKPILE RUNS DRY:**

| Shortage | Result |
|---|---|
| OXYGEN | 2 crew lost |
| WATER | 1 crew lost |
| FOOD | 1 crew lost |

Each loss also costs 15% morale and 8% MESSA support.

**HOUSING.** Each crew member needs a bed. If CREW exceeds housing, morale
falls 4% each turn.

**NEW ARRIVALS.** A healthy colony grows on its own. If there is spare
housing, food stores above 20 and rising, no shortages, and morale of 60% or
better, a baby will eventually be born on the Moon. MESSA support rises 3%
each time. You may also order colonists from Earth (Section 14).

---

## 11. DAY AND NIGHT ON THE MOON

A lunar day lasts about two Earth weeks. In LUNAR FRONTIER:

- **4 turns of DAY**, then
- **4 turns of NIGHT**, repeating.

Solar Arrays produce nothing at night. Surplus power charges your Battery
Banks, and the batteries cover a shortfall. The colony starts with 10 units
of storage, and each Battery Bank adds 30.

**BROWNOUTS.** If power generated plus stored power can't meet demand, the
colony browns out. Every structure's output is cut in proportion to the
shortfall. A colony at 50% power makes half its water, oxygen, food, metal,
He-3, and research.

*You will be warned the turn before night falls. Heed the warning.*

---

## 12. ROVERS AND EXPLORATION

Press **V** to take control of your rovers. The cursor jumps to the rover.

| Key | Action |
|---|---|
| ARROWS / I J K M | Drive one sector |
| V | Switch to the next rover |
| ESC, RETURN, or SPACE | Return to command mode |

Each rover may move **2 sectors per turn** (3 with ROVER AUTONOMY). As it
drives, it maps the surrounding area. Rovers cannot cross ridges.

**ANOMALIES (`?`).** Drive a rover onto an anomaly to investigate it.
Reported findings have included:

- Salvage from an old unmanned probe (metal)
- Buried ice pockets (water)
- Strange crystals (research)
- A golf ball from 1971 (public support)
- A good spot for a MESSA flag (morale)
- Meteorite samples that sell on Earth (funds)

An investigated anomaly becomes ordinary Mare plain and can be built on.

You may own up to 4 rovers.

---

## 13. THE MESSA RESEARCH DIVISION

Press **R** to visit the Research Division. Press **1** through **9** to
see a project's description and set it as your research goal. Press
**ESC** to leave.

Your colony earns research points each turn: +1 from the Command Lander
and +3 from each staffed Science Lab. Points are saved up. When the banked
points reach the goal's cost, the project is complete, the points are
spent, and MESSA support rises 5%.

| # | Project | Cost | Requires | Benefit |
|---|---|---|---|---|
| 1 | REGOLITH SINTERING | 25 | - | Structures cost 25% less metal |
| 2 | HYDROPONICS II | 30 | - | Greenhouses grow +3 food |
| 3 | WATER RECYCLING | 30 | - | Crew drink half as much water |
| 4 | ROVER AUTONOMY | 20 | - | Rovers move 3 and see farther |
| 5 | HE-3 EXTRACTION | 40 | 1 | Unlocks the He-3 Extractor |
| 6 | LAVA TUBE HABITATS | 40 | 1 | Habitats on lava tubes house 10 |
| 7 | FISSION POWER | 60 | 1 + 3 | Unlocks the Fission Reactor |
| 8 | MASS DRIVER | 80 | 5 | Sell He-3 without a pad, at double the price |
| 9 | LUNAR CHARTER | 150 | 7 + 8 | Declares the first lunar colony |

*If you have no research goal, your points keep piling up for later.*

---

## 14. THE MESSA SUPPLY OFFICE

Press **S** to place orders with the Supply Office on Earth. Press **1**
through **6** to order. Press **ESC** to leave.

| # | Shipment | Contents | Price |
|---|---|---|---|
| 1 | OXYGEN TANKS | +30 O2 | $60 |
| 2 | WATER | +30 water | $60 |
| 3 | FOOD PACKS | +30 food | $50 |
| 4 | METAL STOCK | +20 metal | $80 |
| 5 | COLONISTS | +2 crew | $150 |
| 6 | ROVER | +1 rover | $90 |

Rockets arrive in **3 turns**, or **2 turns** if the colony has a Launch
Pad. MESSA can have no more than 8 rockets in flight at once. Delays have
been known to occur.

**FUNDING.** MESSA sends $10 plus half your support rating every turn. A
popular colony is a well-funded colony.

**SELLING HELIUM-3.** Press **7** to sell your Helium-3 to Earth. You need
either a Launch Pad or the MASS DRIVER. Each unit sells for **$15**, or
**$30** with the Mass Driver. Up to 500 units ship at a time. Every sale
also raises MESSA support.

---

## 15. MORALE AND MESSA SUPPORT

**MORALE** rises 2% each comfortable turn and falls with overcrowding,
deaths, and disasters.

- Below **30%**: the crew works slowly, and all production drops by a
  quarter.
- Below **20%**: homesick crew members start going home, one per turn.

**SUPPORT** is MESSA's and the public's faith in your mission. It rises when
you complete research, welcome new births, make finds, and sell Helium-3.
It falls when crew are lost. It also sets your funding. **If support
reaches 0%, the program is cancelled.**

---

## 16. ACTS OF NATURE (AND CONGRESS)

From the fourth turn on, the unexpected may happen. Commanders have
reported:

- **METEORITE STRIKES** that destroy a structure
- **SOLAR FLARES** that halve all production for a turn
- **MOONQUAKES** that cost metal to repair
- **AIRLOCK SEAL LEAKS** that vent oxygen
- **SUPPLY ROCKET DELAYS**
- **CONGRESSIONAL HEARINGS** on the question "Why Moon?"
- Viral moon selfies, crew birthday parties, schoolchildren's drawings, and
  money found in MESSA's couch cushions

Keep reserves. The Moon doesn't care about your plans.

---

## 17. VICTORY AND DEFEAT

When the LUNAR CHARTER is complete, the colony has 25 crew, and morale is
50% or better, MESSA declares your settlement the first permanent human
colony on the Moon. The Administrator then takes all the credit at the
press conference.

If the crew is lost or the program is cancelled, MESSA will form a
committee to study what went wrong.

Either way, press **RETURN** to found a new colony on a freshly surveyed
landing site. No two maps are alike.

*LUNAR FRONTIER does not save games in progress. Plan your missions
accordingly.*

---

## 18. STRATEGY TIPS FROM THE PROS

> *"Your first move should be an Ice Mine. Water becomes oxygen, and water
> becomes food. Water is everything."*
> -- Commander R.T., Huntsville, AL

> *"Build Battery Banks BEFORE the sun goes down. Not during. Before."*
> -- Commander J.S., Cupertino, CA

> *"Regolith Sintering pays for itself almost immediately. Research it
> first."*
> -- Commander P.K., Boca Raton, FL

> *"Find the lava tube near your landing site. Once you have Lava Tube
> Habitats, one structure houses ten people."*
> -- Commander D.M., Dallas, TX

> *"The Fission Reactor runs all night and makes the lunar night just
> another turn."*
> -- Commander M.W., Bellevue, WA

> *"I sent my rover to every anomaly on the map. Found a golf ball. Worth
> it."*
> -- Commander A.S., Houston, TX

---

## 19. QUICK REFERENCE CARD

```
- - - - - - - - - - - - - - - cut here - - - - - - - - - - - - - - -
 LUNAR FRONTIER                                  QUICK REFERENCE

 MOVE CURSOR  ARROWS or I J K M        B  BUILD       D  DEMOLISH
 R  RESEARCH  S  SUPPLY OFFICE         V  ROVERS      C  CENTER
 E  END TURN  ?  HELP                  ESC  CANCEL / SKIP FILM

 . PLAIN   : HIGHLAND  # ORE    * ICE      % HE-3   = LAVA TUBE
 O CRATER  ^ RIDGE     ? ANOMALY  @ ROVER

 H HABITAT    S SOLAR     B BATTERY   I ICE MINE   E ELECTROLYZER
 G GREENHOUSE M MINE      L LAB       P PAD        X HE-3 EXTR.
 F FISSION    C COMMAND LANDER

 EACH CREW EATS 1 O2, 1 WATER, 1 FOOD PER TURN.
 4 TURNS DAY / 4 TURNS NIGHT.  SOLAR = DAY ONLY.
 WIN: LUNAR CHARTER + 25 CREW + 50% MORALE
- - - - - - - - - - - - - - - cut here - - - - - - - - - - - - - - -
```

---

## 20. LIMITED WARRANTY

MESSA warrants the diskette on which this program is recorded to be free
from defects in materials and workmanship for a period of ninety (90) days
from the date of purchase, or one (1) lunar night, whichever comes first.

MESSA makes no warranty, express or implied, regarding the habitability of
the Moon, the edibility of the commemorative snack, or the outcome of any
congressional hearing.

Apple and Apple //e are trademarks of Apple Computer, Inc. MESSA is not
affiliated with any real space agency, living or dead.

```
           MESSA SOFTWARE DIVISION
     "We Put The 'Snacks' In Space Exploration"
                  Printed on Earth
```

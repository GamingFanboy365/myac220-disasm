# In-menu game list

This list was obtained by driving the in-house emulator (`build/myac220emu`)
with the user's own dump of the ROM: navigating the menus with scripted button
presses, reading entry names from the screen, and launching every entry once.
No ROM data or images are included here.

How the numbers were measured:

- **catalog** is the value written to RAM word `0x214F` when the entry is
  launched (the menu writes a screen/game number there; it does *not* track the
  list cursor, it only changes on screen changes).
- **program ID** is RAM word `0x215C` at the moment the RAM launcher at
  `0x0500` is entered for the launch (high nibble = flash bank). Entries marked
  † launched without passing through the launcher; `0x215C` stayed at `0x01`
  (the menu program's value), i.e. the game appears to run inside the menu
  program in bank 0.
- Carousel sports games with a settings screen write `100 + catalog` to
  `0x214F` while the settings screen is shown, then `catalog` on launch.
  Entries marked ‡ have no settings screen and launch straight from the
  carousel.

Counts: 19 carousel games + PUZZLE 36 + ACTION 32 + VENTURE 21 + TABLE 27 +
SPORT 19 + RELAX 25 + EDUCATION 41 = **220**. The carousel's other two entries
(Education, Mini Game) are sub-menus. No name appears twice, and all 220
catalog numbers are distinct. Mini Game lists wrap around (Down from the last
entry returns to 01).

## Main menu carousel

| # | Name as displayed | Catalog | Program ID | Bank |
|---|---|---|---|---|
| 1 | Tennis | 10 | 0x02 | 0 |
| 2 | Golf | 12 | 0x02 | 0 |
| 3 | Baseball | 11 | 0x03 | 0 |
| 4 | Table Tennis | 22 | 0x03 | 0 |
| 5 | Bowling | 21 | 0x03 | 0 |
| 6 | Darts | 27 | 0x03 | 0 |
| 7 | Basketball ‡ | 28 | 0x03 | 0 |
| 8 | Boxing † | 45 | 0x01 | 0 |
| 9 | Trampoline | 253 | 0x23 | 2 |
| 10 | Fishing | 254 | 0x23 | 2 |
| 11 | Ice Hockey | 29 | 0x32 | 3 |
| 12 | Curling | 30 | 0x32 | 3 |
| 13 | City Battle ‡ | 292 | 0x32 | 3 |
| 14 | Crazy Moto ‡ | 252 | 0x61 | 6 |
| 15 | Run | 23 | 0x43 | 4 |
| 16 | Fencing | 20 | 0x43 | 4 |
| 17 | Swim | 24 | 0x42 | 4 |
| 18 | Racing ‡ | 25 | 0x43 | 4 |
| 19 | Mini Fighter ‡ | 256 | 0x33 | 3 |

## Mini Game / PUZZLE

| # | Name as displayed | Catalog | Program ID | Bank |
|---|---|---|---|---|
| 1 | SHUDU | 13 | 0x02 | 0 |
| 2 | MOVE BOX | 14 | 0x02 | 0 |
| 3 | COLOR STONE | 26 | 0x03 | 0 |
| 4 | GOBANG | 35 | 0x03 | 0 |
| 5 | MINE † | 40 | 0x01 | 0 |
| 6 | PARKING LOT | 46 | 0x21 | 2 |
| 7 | DOGS | 47 | 0x21 | 2 |
| 8 | ROLLING BOX | 54 | 0x21 | 2 |
| 9 | BIG SHOT CHECKER | 64 | 0x12 | 1 |
| 10 | SEA FIGHT | 67 | 0x12 | 1 |
| 11 | BUILD ROAD | 72 | 0x42 | 4 |
| 12 | PUZZLE CONNECTION | 77 | 0x42 | 4 |
| 13 | TRANSMOVER | 79 | 0x42 | 4 |
| 14 | POCKET CHANGE | 80 | 0x12 | 1 |
| 15 | BRAIN CHALLENGE | 82 | 0x12 | 1 |
| 16 | SHAPE SWITCHER | 90 | 0x13 | 1 |
| 17 | MAZE OF DOORS | 92 | 0x13 | 1 |
| 18 | SUPER BRICK | 223 | 0x41 | 4 |
| 19 | PANDA LABYRINTH | 230 | 0x41 | 4 |
| 20 | CHESS | 233 | 0x22 | 2 |
| 21 | LINK WATER PIPE | 237 | 0x23 | 2 |
| 22 | CLASSIC TANGRAM | 238 | 0x23 | 2 |
| 23 | SILVERSPHERE | 272 | 0x31 | 3 |
| 24 | BOMB CHAIN UNLIMITED | 277 | 0x31 | 3 |
| 25 | SEVEN | 280 | 0x31 | 3 |
| 26 | MOVE SQUARES | 281 | 0x31 | 3 |
| 27 | PUZZLE BALL | 287 | 0x31 | 3 |
| 28 | BUTTON JUMPER | 424 | 0x51 | 5 |
| 29 | EARN STARS | 427 | 0x51 | 5 |
| 30 | CYLINDERS | 429 | 0x51 | 5 |
| 31 | FUNNY FACE | 433 | 0x52 | 5 |
| 32 | HAPPY SMILE | 434 | 0x52 | 5 |
| 33 | PASS MAZE ROAD | 437 | 0x52 | 5 |
| 34 | RETURN CAPSULE | 440 | 0x52 | 5 |
| 35 | TELESCOPE POLE | 441 | 0x52 | 5 |
| 36 | MEMORY TEST | 467 | 0x73 | 7 |

## Mini Game / ACTION

| # | Name as displayed | Catalog | Program ID | Bank |
|---|---|---|---|---|
| 1 | HARE FIGHTER | 33 | 0x21 | 2 |
| 2 | JUMPING MARY | 44 | 0x11 | 1 |
| 3 | ROBOT WAR | 56 | 0x12 | 1 |
| 4 | WEST COWBOY | 61 | 0x12 | 1 |
| 5 | BALLOON BOY | 70 | 0x42 | 4 |
| 6 | CRAZY FIGHTER | 71 | 0x42 | 4 |
| 7 | JUMPING BOY | 75 | 0x42 | 4 |
| 8 | RESCUE PETS | 78 | 0x42 | 4 |
| 9 | CROSSING | 84 | 0x13 | 1 |
| 10 | CLIMBING EXPERT | 94 | 0x13 | 1 |
| 11 | JACK ADVENTURE | 97 | 0x13 | 1 |
| 12 | SEIZE JEWELRY | 222 | 0x41 | 4 |
| 13 | GREEDY GIRL | 229 | 0x41 | 4 |
| 14 | SPRING MICE | 235 | 0x23 | 2 |
| 15 | ROPE SKIPPING | 236 | 0x23 | 2 |
| 16 | POOL PARTY | 243 | 0x21 | 2 |
| 17 | ELVISH BOY | 250 | 0x11 | 1 |
| 18 | SPACE SWORD | 265 | 0x22 | 2 |
| 19 | SAVE THE FALLEN | 267 | 0x22 | 2 |
| 20 | HELL MARKSMAN | 269 | 0x31 | 3 |
| 21 | ANTI GRAVITY ROBO | 274 | 0x31 | 3 |
| 22 | AIRBORNE ALIEN | 283 | 0x31 | 3 |
| 23 | GLIDING APPLE GIRL | 284 | 0x31 | 3 |
| 24 | JUMPING BALL | 288 | 0x32 | 3 |
| 25 | MAD BALL | 289 | 0x32 | 3 |
| 26 | GLIDE OBJECT | 291 | 0x32 | 3 |
| 27 | SUBMARINE | 294 | 0x32 | 3 |
| 28 | DUDU RUSH | 426 | 0x51 | 5 |
| 29 | EARTH SHAKER | 428 | 0x51 | 5 |
| 30 | FLY THROUGH FLOWERS | 431 | 0x52 | 5 |
| 31 | FULL MOON NIGHT | 432 | 0x52 | 5 |
| 32 | MONKEY BROTHERS | 436 | 0x52 | 5 |

## Mini Game / VENTURE

| # | Name as displayed | Catalog | Program ID | Bank |
|---|---|---|---|---|
| 1 | SUPER MEMORY | 16 | 0x03 | 0 |
| 2 | BLACK JACK † | 39 | 0x01 | 0 |
| 3 | GATHER EGGS | 52 | 0x11 | 1 |
| 4 | CUPS CHANGING | 58 | 0x12 | 1 |
| 5 | POLAR SLOT MACHINE | 81 | 0x12 | 1 |
| 6 | SODA POP | 88 | 0x13 | 1 |
| 7 | FOLLOW ME | 95 | 0x13 | 1 |
| 8 | ON FIRE | 96 | 0x13 | 1 |
| 9 | GOOD FISHERMAN | 218 | 0x41 | 4 |
| 10 | OPEN GOLD BOX | 221 | 0x41 | 4 |
| 11 | GAS STATION | 226 | 0x41 | 4 |
| 12 | CAKE STORE | 232 | 0x41 | 4 |
| 13 | BRAIN AGE TEST | 239 | 0x23 | 2 |
| 14 | FOREST ADVENTURE | 251 | 0x11 | 1 |
| 15 | PIRATE LANDING | 255 | 0x21 | 2 |
| 16 | CAFETERIA | 270 | 0x31 | 3 |
| 17 | WATER RESCUE | 273 | 0x31 | 3 |
| 18 | HEROBOY | 276 | 0x31 | 3 |
| 19 | TOWER DEFENSE | 293 | 0x32 | 3 |
| 20 | ICECREAM | 435 | 0x52 | 5 |
| 21 | GIGI COOKING | 443 | 0x53 | 5 |

## Mini Game / TABLE

| # | Name as displayed | Catalog | Program ID | Bank |
|---|---|---|---|---|
| 1 | 100 FLOOR | 15 | 0x02 | 0 |
| 2 | SUB WARFARE | 19 | 0x03 | 0 |
| 3 | BUBBLE DESTROYER | 32 | 0x21 | 2 |
| 4 | BALLOON SHOOTING | 36 | 0x21 | 2 |
| 5 | UP STAIRS | 37 | 0x03 | 0 |
| 6 | MAZE COMBINATION | 48 | 0x21 | 2 |
| 7 | PRECIPICE | 49 | 0x21 | 2 |
| 8 | MONKEYS | 51 | 0x21 | 2 |
| 9 | HAPPY NIGHT | 65 | 0x12 | 1 |
| 10 | BUMPER BALLS | 66 | 0x12 | 1 |
| 11 | CASTLE SMASHER | 73 | 0x42 | 4 |
| 12 | ESCAPE THE TRAP | 74 | 0x42 | 4 |
| 13 | SPIN MATCH | 93 | 0x13 | 1 |
| 14 | HERCULEAN GUY | 98 | 0x11 | 1 |
| 15 | CARTOON PUZZLE | 216 | 0x41 | 4 |
| 16 | JUMPING EGGS | 219 | 0x41 | 4 |
| 17 | X TRAINING | 224 | 0x41 | 4 |
| 18 | SUPER PIZZA | 227 | 0x41 | 4 |
| 19 | EAT BEAN | 234 | 0x22 | 2 |
| 20 | BLOCK CONSTRUCTION | 240 | 0x23 | 2 |
| 21 | FRUIT FAMILY | 241 | 0x23 | 2 |
| 22 | WONDERFUL POMPON | 244 | 0x23 | 2 |
| 23 | NIMBLE STONE | 264 | 0x22 | 2 |
| 24 | BOMBMAN | 266 | 0x22 | 2 |
| 25 | BLOCK SQUAD | 278 | 0x31 | 3 |
| 26 | OVERMAZE | 279 | 0x31 | 3 |
| 27 | FOUR BOXES | 282 | 0x31 | 3 |

## Mini Game / SPORT

| # | Name as displayed | Catalog | Program ID | Bank |
|---|---|---|---|---|
| 1 | RALLY | 41 | 0x11 | 1 |
| 2 | GT RACING | 42 | 0x11 | 1 |
| 3 | HIGHWAY RACING | 68 | 0x12 | 1 |
| 4 | TRACK RACING | 69 | 0x12 | 1 |
| 5 | MOTORBOAT | 76 | 0x42 | 4 |
| 6 | MINI SOCCER | 83 | 0x12 | 1 |
| 7 | TABLE FOOTBALL | 85 | 0x13 | 1 |
| 8 | ARCHERY | 86 | 0x13 | 1 |
| 9 | CRAZY PUSH | 91 | 0x13 | 1 |
| 10 | MOTOCROSS | 220 | 0x41 | 4 |
| 11 | DODGEBALL | 228 | 0x41 | 4 |
| 12 | BEACH VOLLEYBALL | 231 | 0x41 | 4 |
| 13 | FLAG MATCH | 242 | 0x23 | 2 |
| 14 | JAPANESE SUMO | 260 | 0x11 | 1 |
| 15 | TANKS PK | 262 | 0x22 | 2 |
| 16 | PIGGY GOLF | 275 | 0x31 | 3 |
| 17 | HORSE RACING | 286 | 0x31 | 3 |
| 18 | BALANCE BALL | 421 | 0x51 | 5 |
| 19 | BALLOON ARCHER | 422 | 0x51 | 5 |

## Mini Game / RELAX

| # | Name as displayed | Catalog | Program ID | Bank |
|---|---|---|---|---|
| 1 | BENTHAL JEWEL | 17 | 0x02 | 0 |
| 2 | LINKING PET | 18 | 0x02 | 0 |
| 3 | HOMEWARD JOURNEY | 31 | 0x21 | 2 |
| 4 | FIND FAULT † | 38 | 0x01 | 0 |
| 5 | PAIR MATCH | 43 | 0x11 | 1 |
| 6 | BRICK BLASTER | 50 | 0x11 | 1 |
| 7 | MINIBEE | 53 | 0x21 | 2 |
| 8 | CARTOON MATCH | 55 | 0x21 | 2 |
| 9 | 30 DEGREE | 57 | 0x12 | 1 |
| 10 | PAOPAO | 59 | 0x12 | 1 |
| 11 | COLOR BEAD LOOPS | 87 | 0x13 | 1 |
| 12 | MAGNET BOY | 99 | 0x13 | 1 |
| 13 | CAKE PARTY | 215 | 0x41 | 4 |
| 14 | SUPER PORTER | 225 | 0x41 | 4 |
| 15 | PAPER PLANES | 261 | 0x11 | 1 |
| 16 | PALACE GUARDIAN | 263 | 0x22 | 2 |
| 17 | IQ COW | 271 | 0x31 | 3 |
| 18 | THROW THE COINS | 285 | 0x31 | 3 |
| 19 | AIR DEFENSE | 420 | 0x51 | 5 |
| 20 | BUBBLE SHOOTER | 423 | 0x51 | 5 |
| 21 | COLORFUL BOX | 425 | 0x51 | 5 |
| 22 | FISH KILLER | 430 | 0x52 | 5 |
| 23 | PINBALL | 438 | 0x52 | 5 |
| 24 | POLAR BEAR | 439 | 0x52 | 5 |
| 25 | COLOR STONE LOOPS | 442 | 0x52 | 5 |

## Education

| # | Name as displayed | Catalog | Program ID | Bank |
|---|---|---|---|---|
| 1 | UPPERCASE LETTERS | 451 | 0x71 | 7 |
| 2 | LOWERCASE LETTERS | 453 | 0x71 | 7 |
| 3 | NUMBERS | 454 | 0x71 | 7 |
| 4 | FIND THE LARGEST NUMBE | 450 | 0x71 | 7 |
| 5 | NUMBER SEQUENCE | 452 | 0x71 | 7 |
| 6 | MISSING LETTERS | 455 | 0x71 | 7 |
| 7 | FIND THE PICTURE | 456 | 0x71 | 7 |
| 8 | FIND THE SHAPE | 457 | 0x71 | 7 |
| 9 | COLORS | 458 | 0x72 | 7 |
| 10 | FIND THE DIFFERENCES | 459 | 0x72 | 7 |
| 11 | SOUND | 460 | 0x63 | 6 |
| 12 | WHAT GOES TOGETHER | 461 | 0x63 | 6 |
| 13 | LEARNING RHYTHM | 462 | 0x72 | 7 |
| 14 | LEARNING TIME | 463 | 0x72 | 7 |
| 15 | MATCHING | 464 | 0x72 | 7 |
| 16 | FIND THE WORD | 465 | 0x72 | 7 |
| 17 | FIND THE LAW | 466 | 0x72 | 7 |
| 18 | HIDE AND SEEK | 468 | 0x73 | 7 |
| 19 | WHICH ONE IS REDUNDANT | 469 | 0x73 | 7 |
| 20 | FIND THE OTHER PART | 470 | 0x73 | 7 |
| 21 | FIND THE FIGURE | 471 | 0x73 | 7 |
| 22 | TANGRAM | 472 | 0x73 | 7 |
| 23 | DIVIDE COOKIES EVENLY | 473 | 0x73 | 7 |
| 24 | FIND THE MOST HEAVY | 474 | 0x73 | 7 |
| 25 | PERCUSSION | 475 | 0x73 | 7 |
| 26 | WHAT IS THE MOST | 476 | 0x73 | 7 |
| 27 | LEARNING FRUITS | 481 | 0x62 | 6 |
| 28 | LEARNING FOOD | 482 | 0x62 | 6 |
| 29 | LEARNING ANIMALS | 483 | 0x62 | 6 |
| 30 | LEARNING CLOTHES | 484 | 0x62 | 6 |
| 31 | LEARNING SPORTS | 485 | 0x62 | 6 |
| 32 | LEARNING VEGETABLES | 486 | 0x62 | 6 |
| 33 | LEARNING BODY | 487 | 0x62 | 6 |
| 34 | LEARNING TOYS | 488 | 0x62 | 6 |
| 35 | LEARNING FAMILY | 489 | 0x62 | 6 |
| 36 | LEARNING OCCUPATION | 490 | 0x62 | 6 |
| 37 | LEARNING TRANSPORTATION | 491 | 0x62 | 6 |
| 38 | LEARNING SCHOOL | 492 | 0x63 | 6 |
| 39 | LEARNING STATIONERY | 493 | 0x63 | 6 |
| 40 | LEARNING COLORS | 494 | 0x63 | 6 |
| 41 | LEARNING SHAPE | 495 | 0x63 | 6 |

Display notes: TABLE 17 is shown as "X TRAINING" (the name string is
`TRAINING`). EDUCATION 04 is shown truncated as "FIND THE LARGEST NUMBE"
(the name string is `FINDTHELARGESTNUMBER`). MEMORY TEST is listed under
PUZZLE, although its catalog number (467) lies inside the Education range
(450-495). The Table Tennis settings screen says "CHOOSE INNINGS" (an
innings count is a baseball setting). This is in the game, not an emulator
error: the label is a sprite, and the Table Tennis settings draw routine
(0x083264) asks the metasprite routine 0x0895A5 for group 0x3B frame 0x0A,
the same INNINGS label Baseball uses, although the sheet also holds SETS and
GAMES. See [wiki/games/022-table-tennis.md](../wiki/games/022-table-tennis.md).

## Name strings not in any menu list

Of the 236 menu name strings, 203 match a displayed entry (201 list entries
plus the carousel games Trampoline and City Battle). These 33 do not appear in
any menu list or on the carousel:

FREECELL, DIAMONDFOREST, MIGUITAR, MIFIIT, ALIENSHUNTER, ASSAULT, POP,
FREEDOM, GEMPHALANX, HEADBLOCK, JETGIRL, LEAFLIFE, MICEWAYHOME, MOLEHUNTING,
PIRATECENTURY, STARRESTAURANT, STONEAGE, DOUDOU, ZEROHUNT, GOLDMINER,
HEROICPRINCE, CRAZYTANK, BOBRALLY, BOBGATHEREGGS, BOBBALLOONSHOOTING,
BOBINJUNGLE, CLIMBINGBOB, BOBADVENTURE, AELITASPACEWAR, ULRICHADVENTURES,
YUMIMOVEBOX, FIGHTERODD, CODELYOKOMEMORY.

The 203 matched strings occur in strictly increasing catalog order, so the string table
appears to be ordered by catalog number. Checked against the catalog table (see
[menu.md](menu.md#what-the-slots-hold)):

- **FREECELL 34, DIAMONDFOREST 60, GOLDMINER 217, HEROICPRINCE 257, CRAZYTANK 290** have table
  slots that point at a program, and each runs a complete game when launched with
  `myac220emu -c N` (*confirmed*). They are hidden games; see
  [the menu's unused content](../wiki/menu/unused-content.md#five-hidden-games).
- The other 28 have **no slot**. By position they would be MIGUITAR and MIFIIT at 62–63,
  ALIENSHUNTER … ZEROHUNT at 200–214, and the Bob and Code Lyoko titles in 295–299 and 400–419. All
  of those slots are empty (0xFFFF). This position is inferred from the string order, not measured.

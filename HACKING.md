# HACKING — the game-function surface

This file is the map of the proprietary Super Hexagon code: every function the
original `superhexagon.x86_64` binary ships (the **220-function game surface**,
from `../decomp/manifest/functions.csv`), plus the functions **this tree adds**
on top of that surface, and the **Playdate shim layer**. Everything else in the
original binary is statically-linked open-source middleware (openFrameworks,
Poco, freetype, …) and is re-sourced from upstream, not decompiled.

Regenerate the tables below from the manifest if statuses move; the manifest is
the source of truth (`decomp/tools/match.py stats`).

## The original 220 functions

Column legend:

- **Size** — bytes in the original binary (symbol-table ground truth).
- **Byte status** — the byte-matching corpus (`decomp/tools/match.py`):
  - `match` — our C++ recompiles **byte-identical** under GCC 4.7.2 (88 fns).
  - `nonmatch` — real, compiling C that is behaviorally correct but differs in
    register allocation / scheduling (105 fns). Byte-matching these is frozen
    by decision (2026-07-10): the residual is TU-context codegen, unreachable
    without whole-TU source-order reconstruction.
  - `stub` — exact original bytes as an asm stub in the byte-matching build
    (1 fn: `drawgui_text`; this tree carries its real-C hand-port instead).
  - `todo` — never entered the byte-matching corpus (the 26 `superhex` app
    functions are port-only approx C, proven by the port lockstep).
- **Behavior** — how behavioral equivalence was proven, when byte-identity
  wasn't the proof:
  - `TU-flip` — the recompiled translation unit was relinked **into the
    original binary** (`decomp/tools/hybrid2.py`) and traced bit-identical to
    the untouched original over the 4-input corpus (2026-07-12).
  - `lockstep` — proven by the port itself tracing in lockstep with the
    original (`diffbehavior.py`, MATCH through frame 899 ×3 inputs + events).

Totals: 88 match + 1 byte-exact stub + 122 behavior-verified ⇒
**proven (byte ∪ behavior): 211/220 functions, 95.4% of instructions**.
The 9 unproven are the leaderboard-HTTP cluster, deliberately never exercised:
`scoreclass` ctor/dtor/`init`/`newResponse`/`getleaderboardname`/
`processleaderboards`/`getleaderboard`/`reportScore` and
`highscoreclass::~highscoreclass()` (network is permanently out of scope; the
port stubs these paths).

Notes on odd rows: `superhex::~superhex()` appears twice (complete/base object
dtors, both emitted) plus two non-virtual thunks — GCC artifacts of the
`ofBaseApp`+`ofBaseSoundInput` multiple inheritance, counted as the binary
counts them. `generatewave` (100,549 bytes) is a single function in the
original; see the next section for how this tree restructures it.

### gameclass — 85 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x415b20` | 203 | match |  | `gameclass::switchtoarcademode()` |
| `0x415bf0` | 1533 | nonmatch | TU-flip | `gameclass::process_customjoypad(int)` |
| `0x4161f0` | 237 | nonmatch | TU-flip | `gameclass::assigncontrol(int, std::string)` |
| `0x4162e0` | 209 | nonmatch | TU-flip | `gameclass::writegamescores()` |
| `0x4163c0` | 215 | nonmatch | TU-flip | `gameclass::readgamescores()` |
| `0x4164a0` | 1410 | match |  | `gameclass::loadgamescores()` |
| `0x416a30` | 209 | nonmatch | TU-flip | `gameclass::writearcadescores()` |
| `0x416b10` | 215 | nonmatch | TU-flip | `gameclass::readarcadescores()` |
| `0x416bf0` | 283 | nonmatch | TU-flip | `gameclass::initfov()` |
| `0x416d10` | 98 | match |  | `gameclass::gotourl(std::string)` |
| `0x416d80` | 64 | nonmatch | TU-flip | `gameclass::converttohundreth(int)` |
| `0x416dc0` | 40 | nonmatch | TU-flip | `gameclass::doscorereport()` |
| `0x416df0` | 37 | match |  | `gameclass::completedstages()` |
| `0x416e20` | 70 | nonmatch | TU-flip | `gameclass::lastunlocked()` |
| `0x416e70` | 45 | nonmatch | TU-flip | `gameclass::sec(int)` |
| `0x416ea0` | 38 | match |  | `gameclass::setpoint(int, double, double, double, int)` |
| `0x416ed0` | 813 | nonmatch | TU-flip | `gameclass::drawgui3dquad(graphicsclass&, double, double, double, double, double, double, double, double, int)` |
| `0x417200` | 51 | match |  | `gameclass::drawrealline(graphicsclass&, int, int, int, int, int, int, int, int, int)` |
| `0x417240` | 1258 | nonmatch | TU-flip | `gameclass::drawlevel(graphicsclass&, int, int, int, int, int)` |
| `0x417730` | 61 | nonmatch | TU-flip | `gameclass::translatepoint(int, double, double, double)` |
| `0x417770` | 176 | nonmatch | TU-flip | `gameclass::rotatepointx(int, int)` |
| `0x417820` | 176 | nonmatch | TU-flip | `gameclass::rotatepointy(int, int)` |
| `0x4178d0` | 178 | nonmatch | TU-flip | `gameclass::rotatepointz(int, int)` |
| `0x417990` | 36 | nonmatch | TU-flip | `gameclass::seekangle(int)` |
| `0x4179c0` | 141 | nonmatch | TU-flip | `gameclass::otisrotate()` |
| `0x417a50` | 36 | nonmatch | TU-flip | `gameclass::nullotisrotate()` |
| `0x417a80` | 793 | nonmatch | TU-flip | `gameclass::transformscene(graphicsclass&)` |
| `0x417da0` | 221 | nonmatch | TU-flip | `gameclass::readsettings()` |
| `0x417e80` | 215 | nonmatch | TU-flip | `gameclass::writesettings()` |
| `0x417f60` | 1666 | nonmatch | TU-flip | `gameclass::savesettings()` |
| `0x4185f0` | 159 | nonmatch | TU-flip | `gameclass::addenemy(int, int, int, int)` |
| `0x418690` | 66 | nonmatch | TU-flip | `gameclass::cleanup()` |
| `0x4186e0` | 30 | match |  | `gameclass::setbesttime(int)` |
| `0x418700` | 30 | match |  | `gameclass::getbesttime_stage()` |
| `0x418720` | 17 | nonmatch | TU-flip | `gameclass::updatestate(musicclass&)` |
| `0x418740` | 59 | match |  | `gameclass::start(musicclass&)` |
| `0x418780` | 100549 | nonmatch | TU-flip | `gameclass::generatewave(int)` |
| `0x431050` | 357 | nonmatch | TU-flip | `gameclass::secretending(graphicsclass&, musicclass&)` |
| `0x4311c0` | 53 | nonmatch | TU-flip | `gameclass::clearenemies()` |
| `0x431200` | 103 | nonmatch | TU-flip | `gameclass::resetwaves()` |
| `0x431270` | 184 | nonmatch | TU-flip | `gameclass::restart()` |
| `0x431330` | 163 | nonmatch | TU-flip | `gameclass::restarthyper()` |
| `0x4313e0` | 826 | nonmatch | TU-flip | `gameclass::changetostage(int, graphicsclass&, musicclass&)` |
| `0x431720` | 212 | nonmatch | TU-flip | `gameclass::getlevel(int)` |
| `0x431800` | 212 | nonmatch | TU-flip | `gameclass::rankuptime(int)` |
| `0x4318e0` | 121 | nonmatch | TU-flip | `gameclass::getnextlevelatrank(int)` |
| `0x431960` | 116 | nonmatch | TU-flip | `gameclass::getnextlevelnum()` |
| `0x4319e0` | 41 | nonmatch | TU-flip | `gameclass::getnextlevel_split()` |
| `0x431a10` | 76 | nonmatch | TU-flip | `gameclass::getnextlevel_seconds()` |
| `0x431a60` | 196 | match |  | `gameclass::setrank(int)` |
| `0x431b30` | 51 | match |  | `gameclass::levelup(int)` |
| `0x431b70` | 41 | match |  | `gameclass::barprogress()` |
| `0x431ba0` | 241 | nonmatch | TU-flip | `gameclass::stageselect()` |
| `0x431ca0` | 2277 | nonmatch | TU-flip | `gameclass::updatevisualeffects(helpclass&)` |
| `0x432590` | 66 | match |  | `gameclass::drawline(graphicsclass&, int, int, int, int, int)` |
| `0x4325e0` | 891 | nonmatch | TU-flip | `gameclass::drawleftbutton(graphicsclass&, int, int, bool)` |
| `0x432960` | 875 | nonmatch | TU-flip | `gameclass::drawrightbutton(graphicsclass&, int, int, bool)` |
| `0x432cd0` | 301 | nonmatch | TU-flip | `gameclass::drawskewpoly_center_button(graphicsclass&, int, int, int, int, int)` |
| `0x432e00` | 270 | nonmatch | TU-flip | `gameclass::drawskewpoly_left_border(graphicsclass&, int, int, int, int)` |
| `0x432f10` | 434 | match |  | `gameclass::drawbox(graphicsclass&, int, int, int, int, int, int)` |
| `0x4330d0` | 101 | match |  | `gameclass::drawskewpoly_left(graphicsclass&, int, int, int, int)` |
| `0x433140` | 272 | nonmatch | TU-flip | `gameclass::drawskewpoly_right_border(graphicsclass&, int, int, int, int)` |
| `0x433250` | 101 | match |  | `gameclass::drawskewpoly_right(graphicsclass&, int, int, int, int)` |
| `0x4332c0` | 301 | nonmatch | TU-flip | `gameclass::drawskewpoly_center_border(graphicsclass&, int, int, int, int, int)` |
| `0x4333f0` | 117 | match |  | `gameclass::drawskewpoly_center(graphicsclass&, int, int, int, int, int)` |
| `0x433470` | 52 | match |  | `gameclass::drawguipoly(graphicsclass&, int, int, int, int, int, int, int, int)` |
| `0x4334b0` | 654 | nonmatch | TU-flip | `gameclass::checkhighscore()` |
| `0x433740` | 212 | nonmatch | TU-flip | `gameclass::stagename(int)` |
| `0x433820` | 733 | nonmatch | TU-flip | `gameclass::getcontrolname(std::string)` |
| `0x433b00` | 2773 | nonmatch | TU-flip | `gameclass::savearcadescores()` |
| `0x4345e0` | 1462 | match |  | `gameclass::savescore()` |
| `0x434ba0` | 166 | nonmatch | TU-flip | `gameclass::winlevel()` |
| `0x434c50` | 158 | match |  | `gameclass::switchtonormalmode()` |
| `0x434cf0` | 654 | nonmatch | TU-flip | `gameclass::clearscore()` |
| `0x434f80` | 3813 | nonmatch | TU-flip | `gameclass::loadarcadescores()` |
| `0x435e70` | 706 | nonmatch | TU-flip | `gameclass::getnextlevel(helpclass&)` |
| `0x436140` | 540 | nonmatch | TU-flip | `gameclass::converttotimer(int, helpclass&)` |
| `0x436360` | 572 | nonmatch | TU-flip | `gameclass::getcurrent(helpclass&)` |
| `0x4365a0` | 610 | nonmatch | TU-flip | `gameclass::getbest(helpclass&)` |
| `0x436810` | 10388 | nonmatch | TU-flip | `gameclass::drawgui_shapes(graphicsclass&, helpclass&)` |
| `0x4390b0` | 590 | nonmatch | TU-flip | `gameclass::getbestmenu(int, helpclass&)` |
| `0x439300` | 53497 | stub |  | `gameclass::drawgui_text(graphicsclass&, helpclass&)` |
| `0x446400` | 4149 | nonmatch | TU-flip | `gameclass::initcredits()` |
| `0x447440` | 16157 | nonmatch | TU-flip | `gameclass::gameclass()` |
| `0x45f9a0` | 2444 | nonmatch | TU-flip | `gameclass::~gameclass()` |

### graphicsclass — 57 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x44cb90` | 285 | match |  | `graphicsclass::setwindowsize(deviceclass&, int, int, int)` |
| `0x44ccb0` | 1113 | nonmatch | TU-flip | `graphicsclass::graphicsclass()` |
| `0x44d110` | 135 | match |  | `graphicsclass::clearcache()` |
| `0x44d1a0` | 129 | match |  | `graphicsclass::updatebigtopleft(int, int)` |
| `0x44d230` | 129 | match |  | `graphicsclass::updatetopleft(int, int)` |
| `0x44d2c0` | 255 | match |  | `graphicsclass::updatetopright(int, int)` |
| `0x44d3c0` | 48 | match |  | `graphicsclass::nthdigit(int, int)` |
| `0x44d3f0` | 65 | match |  | `graphicsclass::setindex(int, int, int, int)` |
| `0x44d440` | 95 | match |  | `graphicsclass::setvertex(int, int, int, int, int, int, int)` |
| `0x44d4a0` | 257 | match |  | `graphicsclass::clearbuffers()` |
| `0x44d5b0` | 5 | match |  | `graphicsclass::getcoorx(int)` |
| `0x44d5c0` | 5 | match |  | `graphicsclass::getcoory(int)` |
| `0x44d5d0` | 111 | match |  | `graphicsclass::addvertex(int, int, int, int, int, int)` |
| `0x44d640` | 83 | match |  | `graphicsclass::addindex(int, int, int)` |
| `0x44d6a0` | 5168 | nonmatch | TU-flip | `graphicsclass::compose3dframe(gameclass&, helpclass&)` |
| `0x44ead0` | 3117 | nonmatch | TU-flip | `graphicsclass::compose3dframe_ending(gameclass&, helpclass&)` |
| `0x44f700` | 2 | match |  | `graphicsclass::compose3dframe_descend(gameclass&)` |
| `0x44f710` | 26 | match |  | `graphicsclass::setstartpal(int, int, int, int)` |
| `0x44f730` | 26 | match |  | `graphicsclass::setendpal(int, int, int, int)` |
| `0x44f750` | 78 | match |  | `graphicsclass::setendpal_checklimit(int, int, int, int)` |
| `0x44f7a0` | 155 | match |  | `graphicsclass::setcurrentpal(int, int)` |
| `0x44f840` | 138 | match |  | `graphicsclass::updatepal(int)` |
| `0x44f8d0` | 1487 | nonmatch | TU-flip | `graphicsclass::autopal(bool)` |
| `0x44fea0` | 147 | match |  | `graphicsclass::setcompletepal_start(int, int, int, int, int, int, int, int, int)` |
| `0x44ff40` | 147 | match |  | `graphicsclass::setcompletepal_end(int, int, int, int, int, int, int, int, int)` |
| `0x44ffe0` | 263 | match |  | `graphicsclass::setgbpal(int, int, int, int, int, int, int, int, int, int, int, int)` |
| `0x4500f0` | 207 | match |  | `graphicsclass::setgbendpal(int, int, int, int, int, int, int, int, int, int, int, int)` |
| `0x4501c0` | 125 | match |  | `graphicsclass::brightendpal()` |
| `0x450240` | 6974 | nonmatch | TU-flip | `graphicsclass::setpal(int, bool)` |
| `0x451d80` | 17 | match |  | `graphicsclass::changepal(int)` |
| `0x451da0` | 585 | nonmatch | TU-flip | `graphicsclass::draw3dtriangle(gameclass&, int, int, int, int)` |
| `0x451ff0` | 122 | match |  | `graphicsclass::draw3dquad(gameclass&, int, int, int, int, int, int)` |
| `0x452070` | 1330 | nonmatch | TU-flip | `graphicsclass::draw3dscene_ending(gameclass&)` |
| `0x4525b0` | 1653 | nonmatch | TU-flip | `graphicsclass::draw3dscene(gameclass&)` |
| `0x452c30` | 6317 | nonmatch | TU-flip | `graphicsclass::initgfx(deviceclass&)` |
| `0x4544e0` | 1350 | nonmatch | TU-flip | `graphicsclass::initfont()` |
| `0x454a30` | 58 | match |  | `graphicsclass::init(deviceclass&)` |
| `0x454a70` | 314 | match |  | `graphicsclass::updategraphicsmode(gameclass&, bool)` |
| `0x454bb0` | 24 | match |  | `graphicsclass::toN(int)` |
| `0x454bd0` | 340 | nonmatch | TU-flip | `graphicsclass::len_texture(std::string, int)` |
| `0x454d30` | 642 | nonmatch | TU-flip | `graphicsclass::len(std::string, int)` |
| `0x454fc0` | 340 | nonmatch | TU-flip | `graphicsclass::hig(std::string, int)` |
| `0x455120` | 624 | nonmatch | TU-flip | `graphicsclass::print(int, int, std::string, int, int, int, bool)` |
| `0x455390` | 309 | match |  | `graphicsclass::rprint(int, int, std::string, int, int, int)` |
| `0x4554d0` | 742 | nonmatch | TU-flip | `graphicsclass::setgametext(int, std::string)` |
| `0x4557c0` | 1618 | nonmatch | TU-flip | `graphicsclass::bigprint(int, int, std::string, int, int, int, bool, int)` |
| `0x455e20` | 339 | match |  | `graphicsclass::rbigprint(int, int, std::string, int, int, int, bool, int)` |
| `0x455f80` | 39 | match |  | `graphicsclass::attach()` |
| `0x455fb0` | 8 | match |  | `graphicsclass::detach()` |
| `0x455fc0` | 8 | match |  | `graphicsclass::fulldetach()` |
| `0x455fd0` | 8 | match |  | `graphicsclass::fullattach()` |
| `0x455fe0` | 2 | match |  | `graphicsclass::addimage()` |
| `0x455ff0` | 2 | match |  | `graphicsclass::drawimage(int, int, int, bool)` |
| `0x456000` | 49 | match |  | `graphicsclass::flashlight()` |
| `0x456040` | 891 | nonmatch | TU-flip | `graphicsclass::updatetimer(int)` |
| `0x4563c0` | 5756 | nonmatch | TU-flip | `graphicsclass::precache(helpclass&)` |
| `0x45f730` | 618 | match |  | `graphicsclass::~graphicsclass()` |

### superhex — 20 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x458710` | 3218 | todo | lockstep | `superhex::generickeypoll()` |
| `0x4593b0` | 11861 | todo | lockstep | `superhex::gameinput()` |
| `0x45c210` | 12 | todo | lockstep | `superhex::keyPressed(int)` |
| `0x45c220` | 12 | todo | lockstep | `superhex::keyReleased(int)` |
| `0x45c230` | 2 | todo | lockstep | `superhex::mouseMoved(int, int)` |
| `0x45c240` | 2 | todo | lockstep | `superhex::mouseDragged(int, int, int)` |
| `0x45c250` | 24 | todo | lockstep | `superhex::mousePressed(int, int, int)` |
| `0x45c270` | 36 | todo | lockstep | `superhex::mouseReleased(int, int, int)` |
| `0x45c2a0` | 12944 | todo | lockstep | `superhex::gamelogic()` |
| `0x463210` | 734 | todo | lockstep | `superhex::gamerender()` |
| `0x4677d0` | 2 | todo | lockstep | `superhex::gotMessage(ofMessage)` |
| `0x4677e0` | 2 | todo | lockstep | `superhex::dragEvent(ofDragInfo)` |
| `0x4677f0` | 9 | todo | lockstep | `superhex::exit()` |
| `0x467800` | 24 | todo | lockstep | `superhex::draw()` |
| `0x467820` | 59 | todo | lockstep | `superhex::update()` |
| `0x467860` | 74 | todo | lockstep | `superhex::windowResized(int, int)` |
| `0x4678d0` | 373 | todo | lockstep | `superhex::prepareGame()` |
| `0x467a50` | 513 | todo | lockstep | `superhex::setup()` |
| `0x467c60` | 1052 | todo | lockstep | `superhex::~superhex()` |
| `0x468090` | 1061 | todo | lockstep | `superhex::~superhex()` |

### scoreclass — 18 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x44c1d0` | 1075 | nonmatch |  | `scoreclass::~scoreclass()` |
| `0x463530` | 416 | nonmatch |  | `scoreclass::newResponse(ofxHttpResponse&)` |
| `0x4636d0` | 23 | nonmatch |  | `scoreclass::getleaderboardname(int)` |
| `0x4636f0` | 2 | match |  | `scoreclass::uploadscore(int)` |
| `0x463700` | 2 | match |  | `scoreclass::downloadscore()` |
| `0x463710` | 2 | match |  | `scoreclass::updatescoreapi()` |
| `0x463720` | 227 | match |  | `scoreclass::reportAchievement(int)` |
| `0x463810` | 236 | match |  | `scoreclass::resetleaderboards()` |
| `0x463900` | 2006 | nonmatch |  | `scoreclass::processleaderboards()` |
| `0x4640e0` | 2 | match |  | `scoreclass::resetAchievements()` |
| `0x4640f0` | 2 | match |  | `scoreclass::opengamecenter(int)` |
| `0x464100` | 2 | match |  | `scoreclass::showAchievements()` |
| `0x464110` | 2 | match |  | `scoreclass::callonwake()` |
| `0x464120` | 2 | match |  | `scoreclass::callonsleep()` |
| `0x464130` | 758 | nonmatch |  | `scoreclass::scoreclass()` |
| `0x464430` | 1502 | nonmatch |  | `scoreclass::init()` |
| `0x464a10` | 4613 | nonmatch |  | `scoreclass::getleaderboard(int)` |
| `0x465c20` | 4277 | nonmatch |  | `scoreclass::reportScore(int, int)` |

### musicclass — 13 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x460350` | 2 | match |  | `musicclass::createmusicblob()` |
| `0x460360` | 3159 | nonmatch | TU-flip | `musicclass::loadmusic()` |
| `0x460fc0` | 39 | match |  | `musicclass::musicinit()` |
| `0x460ff0` | 139 | nonmatch | TU-flip | `musicclass::playef(int, int)` |
| `0x461080` | 52 | nonmatch | TU-flip | `musicclass::playef(int)` |
| `0x4610c0` | 111 | nonmatch | TU-flip | `musicclass::processmusicfade()` |
| `0x461130` | 146 | nonmatch | TU-flip | `musicclass::processmusicfadein()` |
| `0x4611d0` | 50 | match |  | `musicclass::processmusic()` |
| `0x461210` | 54 | nonmatch | TU-flip | `musicclass::stop()` |
| `0x461250` | 22 | match |  | `musicclass::fadeout()` |
| `0x461270` | 301 | nonmatch | TU-flip | `musicclass::musicclass()` |
| `0x4613a0` | 862 | nonmatch | TU-flip | `musicclass::loadsongdata(int)` |
| `0x461700` | 596 | nonmatch | TU-flip | `musicclass::play(int)` |

### static-init — 11 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x4103e0` | 38 | match |  | `_GLOBAL__sub_I__ZN11deviceclass4initEii` |
| `0x410410` | 38 | match |  | `_GLOBAL__sub_I__ZN10enemyclassC2Ev` |
| `0x410440` | 38 | match |  | `_GLOBAL__sub_I__ZN9gameclassC2Ev` |
| `0x410470` | 38 | match |  | `_GLOBAL__sub_I__ZN13graphicsclass13setwindowsizeER11deviceclassiii` |
| `0x4104a0` | 38 | match |  | `_GLOBAL__sub_I__ZN9helpclass4initEv` |
| `0x4104d0` | 38 | todo | lockstep | `_GLOBAL__sub_I__ZN8superhex14generickeypollEv` |
| `0x410500` | 38 | todo | lockstep | `_GLOBAL__sub_I__ZN8superhex10keyPressedEi` |
| `0x410560` | 38 | todo | lockstep | `_GLOBAL__sub_I__ZN8superhex9gamelogicEv` |
| `0x410830` | 38 | match |  | `_GLOBAL__sub_I__ZN10musicclassC2Ev` |
| `0x410890` | 38 | todo | lockstep | `_GLOBAL__sub_I__ZN8superhex10gamerenderEv` |
| `0x4108c0` | 38 | match |  | `_GLOBAL__sub_I__ZN10scoreclassC2Ev` |

### helpclass — 10 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x457b30` | 19 | match |  | `helpclass::opa(int)` |
| `0x457b50` | 42 | match |  | `helpclass::opdir(int)` |
| `0x457b80` | 588 | match |  | `helpclass::number(int)` |
| `0x457dd0` | 68 | nonmatch | TU-flip | `helpclass::updateglow()` |
| `0x457e20` | 35 | nonmatch | TU-flip | `helpclass::inbox(int, int, int, int, int, int)` |
| `0x457e50` | 34 | nonmatch | TU-flip | `helpclass::inboxw(int, int, int, int, int, int)` |
| `0x457e80` | 278 | nonmatch | TU-flip | `helpclass::init()` |
| `0x457fa0` | 152 | match |  | `helpclass::twodigits(int)` |
| `0x458040` | 193 | match |  | `helpclass::threedigits(int)` |
| `0x458110` | 1285 | nonmatch | TU-flip | `helpclass::thousand(int)` |

### enemyclass — 2 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x415880` | 32 | match |  | `enemyclass::enemyclass()` |
| `0x4158a0` | 32 | match |  | `enemyclass::clear()` |

### (thunks) — 2 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x468080` | 9 | todo | lockstep | `non-virtual thunk to superhex::~superhex()` |
| `0x4684c0` | 9 | todo | lockstep | `non-virtual thunk to superhex::~superhex()` |

### deviceclass — 1 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x415620` | 593 | match |  | `deviceclass::init(int, int)` |

### highscoreclass — 1 functions

| Address | Size | Byte status | Behavior | Function |
|---|---:|---|---|---|
| `0x44b360` | 55 | nonmatch |  | `highscoreclass::~highscoreclass()` |

## Functions added by this tree (not in the original binary)

The port stays behavior-faithful, but a few functions exist here that have no
counterpart symbol in the original. Every addition below is oracle-gated (the
5-input `diffbehavior` gate in `NEXT.md` stayed green when it landed).

### generatewave restructuring — `gameclass::wave_<id>()` (33) + `spawnwall`

The original `generatewave(int)` is one 100 KB function: 543 goto labels of
inlined enemy-slot allocation. This tree decomposed it (2026-07-13/14) into:

- **33 new members** `wave_0, wave_100..109, wave_112, wave_120, wave_123,
  wave_125, wave_200, wave_201, wave_300..302, wave_400..403, wave_406,
  wave_407, wave_500..502, wave_600, wave_601, wave_1000, wave_1001` — each a
  wave's spawn list as straight-line code, certified against the original via
  a closed-form spawn formula fitted on the old binary first, refitted on the
  new one, then verified against the full regression trace.
- **`gameclass::spawnwall(int side, int distance, int width, int kind)`** — a
  new helper naming the inlined slot-search + field-write idiom; the original
  `addenemy` exists (0x4185f0) but generatewave never called it, everything
  was inlined.
- The remaining wave IDs (110/111/202 and friends) stay as inline — but now
  goto-free — branches inside `gameclass_generatewave.cpp` (1,191 lines, down
  from 7,933; 0 labels).
- The extraction surfaced **wave 109**, a hidden wave with no dispatch check
  of its own (the fall-through of the 110-family else, invisible in the goto
  web).

### drawgui_text real C

`gameclass::drawgui_text` is an asm stub in the byte-matching corpus but a
real hand-port here (`gameclass_drawgui_text.cpp`, rebuilt block-by-block from
the disassembly) — functionally it renders all HUD/menu/game-over text.

### Port scaffolding (`src/port/`)

- `main.cpp` — reconstructed `main()` (the original's `main` @0x410590 is
  outside the 220 game functions).
- `getUserDir.cpp` — real implementation recovered from the original's
  disassembly (`_ZL10getUserDirPc` @0x4158c0, XDG data-dir resolution).
- `freeimage_stubs.c` — link stubs for the image loader the game never uses at
  runtime.

## Playdate shims

The Playdate port (`playdate/`) relinks the game sources **unmodified**
against a mini-openFrameworks shim instead of real OF. Layout:

- `playdate/shim/` — the shim itself (`pdof.cpp`, ~930 lines, plus headers).
- `playdate/src/` — the driver: `main_pd.cpp` owns SDL + the Playdate
  callbacks and the update/draw loop; `pd_syscalls.c` is the handful of
  newlib syscall stubs the SDK's own `buildsupport/setup.c` (compiled
  as-is, unmodified, for the device build's malloc→`pd->realloc` routing)
  doesn't provide.
- Build via `gen_ninja.sh`: `ninja pdx | simulator | device`
  (SDK/arm toolchain auto-detected; bare `ninja` stays desktop-only).

### Driver-facing shim API (`playdate/shim/pdof.h`)

| Function | Purpose |
|---|---|
| `pdof_init(PlaydateAPI*)` | Wire the shim to the Playdate API; must run before any game object (the `gameclass` ctor already reads settings through `pd->file`). |
| `pdof_begin_frame()` | Reset per-frame state (text queue); the framebuffer clear is deferred into the batch flush. |
| `pdof_present()` | Dither the shim's 8-bit framebuffer onto the 1-bit LCD (the shim rasterizes directly; SDL is out of the frame path). |
| `pdof_flush_text()` | Draw the queued text via `pd->graphics`, after the dithered frame so glyphs land on top. |
| `pdof_queue_title_logo()` | Title wordmark as a 1-bit bitmap traced from the real bumpitup.ttf rendering (no on-device TTF rasterizer). |
| `pdof_queue_crank_indicator()` | The SDK's "Use the Crank" indicator, hand-ported from CoreLibs `crankIndicator.lua` (no C API exists); replaces the desktop arrow-button steering hint. |
| `pdof_set_border_marker(int)` | Fixed non-rotating reference triangle at the top border — a stable landmark to read the spin against during play. |
| `pdof_set_invert(int)` | Hyper-mode scene inversion: the tone mapper otherwise normalises hyper's reversed palettes into the same paper/ink look. |
| `pdof_set_ending(int)` | Bypass paper/ink forcing for the secret ending's already-luminance-correct palette. |
| `pdof_set_palette(int*,int*,int*)` | Hand the shim the live palette tables; it classifies triangles by palette index and perturbs blue LSBs so colliding RGBs stay separable (several original palettes reuse one RGB for wedge *and* wall). |

### Mini-oF surface (`playdate/shim/ofMain.h` + addon headers)

Just enough openFrameworks for the game TUs to compile and behave:

- **Classes**: `ofBaseApp`, `ofBaseSoundInput/Output`, `ofSoundPlayer` (routes
  to the synthesized-audio backend), `ofTrueTypeFont`, `ofTexture`,
  `ofRectangle`, `ofVec3f`, `ofLogNotice`, `ofMessage`, `ofDragInfo`.
- **Free functions**: logging (`ofLog`), RNG (`ofRandom`), string utils
  (`ofToString`/`ofToInt`/`ofSplitString`/`ofToDataPath`), time
  (`ofGetElapsedTimeMillis`/`ofGetElapsedTimef`), window/geometry getters,
  immediate-mode draw state (`ofBackground`/`ofSetColor`/`ofRect`/matrix
  push/pop/translate/scale), and app control (`ofSetFrameRate`, `ofExit`, …).
- **Addon shims**: `ofxShapeBatchRenderer` (the real render path — batches
  triangles into the shim rasterizer), `ofxXmlSettings` (settings/score IO via
  `pd->file`), `ofxHttpUtils`/`ofxHttpForm`/`ofxHttpResponse` (inert no-ops;
  leaderboards are scope-cut everywhere).

Device-build traps worth knowing (details in `playdate/README.md`): calloc +
placement-new for the big objects (the device heap doesn't zero), explicit
`.bss` zeroing, `atexit` no-ops, and `-DPLAYAGON_PLAYDATE` confined to the
Playdate edges of the tree.


## The Ninja build, in detail

Ninja cannot glob source files, so the build edges are enumerated once by
`gen_ninja.sh` (bash `find` + `printf`) and written to `build.ninja`. This
generator is the **only** scripting in the pipeline. Re-run it *only when the
set of source files changes* — adding or removing a `.cpp`/`.c`. Editing a
source or a header does **not** need it: every compile edge carries a proper
`gcc -MMD` depfile (`deps = gcc`), so Ninja recompiles precisely the objects
affected by a header edit and nothing more.

```sh
./gen_ninja.sh           # -> build.ninja, only if the file SET changed
ninja                    # incremental build
ninja -t clean           # remove built objects
```

The one non-compile edge is `of_patch`: it resets the openFrameworks submodule to
its pinned pristine state and re-applies `patches/openframeworks.patch`, stamped
into `obj/.of_patched.stamp`. Every compile edge whose source lives in the
submodule takes an order-only dependency on that stamp, so the patch always lands
before anything under it is compiled. Editing the patch re-applies it and rebuilds
only the affected objects.

### Build graph

```
                        ~94 objects (obj/*.o)
  src/game/*.cpp  ─┐    (incl. src/port/freeimage_stubs.c = the FreeImage mock)
  src/port/*.cpp  ─┤
  vendor/openFrameworks ─┼──[ rule cxx / cc ]──▶  obj/*.o ──┐
  vendor/of_core  ─┤        (after of_patch)                │
  vendor/addons   ─┘                                        ├──[ rule link ]──▶ dist/paperhexagon
                                                            ┘
  + host libs: GL GLU GLEW glfw X11 openal sndfile cairo freetype fontconfig curl gstreamer …
       (no FreeImage — mocked; no Poco/SDL2/portaudio — removed with the OF-nightly upgrade)
```

`obj/` and `.ninja/` are pure build cache (gitignored); `dist/paperhexagon` is
the linked product.

## Directory layout

```
clean/
├── README.md                 this file
├── build.ninja               the build graph (generated; checked in)
├── gen_ninja.sh              regenerates build.ninja (run only if source SET changes)
├── patches/
│   └── openframeworks.patch  our sole OF change (streaming-audio deadlock fix), applied by ninja
├── src/
│   ├── game/                 the decompiled game classes (.cpp + .h) — SHARED with playdate/
│   └── port/                 main(), getUserDir(), freeimage_stubs.c (the mock)
├── playdate/                 the Playdate port (ninja pdx): mini-oF shim/ + src/main_pd.cpp
│                             compile src/game/*.cpp against pd_api.h; Source/ = pdc input tree
│                             (Makefile here is a thin `ninja -C ..` wrapper; see its README)
├── vendor/                   (external code is git submodules; see .gitmodules)
│   ├── openFrameworks/       submodule: OF nightly, sparse to libs/openFrameworks +
│   │                         addons/ofxXmlSettings; patched at build time (see patches/)
│   ├── json/                 vendored: nlohmann/json  v3.11.3 — single_include/ + LICENCE
│   ├── utfcpp/               vendored: nemtrif/utfcpp  v3.2.1  — source/ + LICENCE
│   ├── pugixml/              vendored: zeux/pugixml    v1.13   — src/ + LICENCE
│   ├── addons/ofxShapeBatchRenderer/  submodule: danoli3/… @ v1.0, unmodified — COMPILED
│   ├── of_core/libs/{kiss,tess2}/     kiss_fft + tess2 — OF-patched forks, kept vendored (C)
│   └── freeimage/            submodule: danoli3/FreeImage @ 3.19.11 — header only, impl mocked
└── dist/
    ├── data/                 font + music + sounds (game assets)
    └── paperhexagon          the linked binary (built here)
```

### What is compiled

**Compiled by `ninja` (~94 translation units):** the decompiled game classes,
the openFrameworks nightly core (from the submodule, minus the
video/serial/other-backend TUs), the `ofxXmlSettings` (from the submodule) and
`ofxShapeBatchRenderer` addons, `main()`, `getUserDir()`, the FreeImage mock, and
the C libraries kiss_fft + tess2. No prebuilt libraries are used — everything
above is compiled from source; only the host system libraries in the table above
are linked.

### Dependencies

External code is pinned as **git submodules** (`git submodule update --init` after
clone). glm comes from the **system** (`/usr/include/glm`, 1.0.3). Only `kiss` +
`tess2` remain vendored in `vendor/of_core/libs` — they are OF-patched forks of
kissfft/libtess2 with no clean upstream commit to submodule against.

| dep | source |
| --- | --- |
| openFrameworks | submodule `openframeworks/openFrameworks` @ nightly + `patches/openframeworks.patch` |
| nlohmann/json  | **vendored** @ `v3.11.3` — `single_include/` only, MIT (`LICENSE.MIT`) |
| nemtrif/utfcpp | **vendored** @ `v3.2.1` — `source/` only, Boost-1.0 (`LICENSE`) |
| zeux/pugixml   | **vendored** @ `v1.13` — `src/` only, MIT (`LICENSE.md`) |
| ofxShapeBatchRenderer | submodule `danoli3/…` @ `v1.0` (2011, Zach Gage — the OF-0.7-era revision), compiled unmodified |
| glm | system (`/usr/include/glm`) |
| kiss, tess2 | vendored (OF-patched forks); licences in `vendor/of_core` — kiss = BSD-3-Clause, tess2 = SGI-B-2.0 |
| FreeImage | submodule `danoli3/FreeImage` @ `3.19.11` — header only, implementation mocked |

**openFrameworks → git submodule, pinned to a nightly commit, patched at build time.**
- `vendor/openFrameworks` is a submodule of `openframeworks/openFrameworks`,
  configured shallow + sparse (only `libs/openFrameworks` and
  `addons/ofxXmlSettings` are checked out, ~5 MB) and `ignore = dirty` (the build
  modifies its working tree in place).
- Our only change to OF — three thread-safety fixes on `ofOpenALSoundPlayer`'s
  streaming path, all upstream bugs — is **not** committed into the submodule. It
  lives in `patches/openframeworks.patch`, applied by the `of_patch` ninja rule, so
  the submodule stays a clean upstream checkout you can diff and bump. The three:
  1. `play()` self-deadlocks — it holds `ofThread`'s non-recursive mutex, then
     `startThread()` re-locks it. Streamed music never starts without this.
  2. `setPositionMS()` took no lock, so the game's seek-after-`play()` raced the
     decode thread inside `sf_readf_short()` on the same handle — reproducibly a
     SIGSEGV in libvorbis, which is the "glitch, then freeze" this port used to hit.
  3. The decode loop held that mutex across its `sleep(1)`, so with fix 2 in place
     a seek waited on an almost-permanently-held, unfair mutex: **median 392 ms,
     max 1.2 s** of main-thread stall at every music change. Releasing it before
     the sleep takes the same seek to **~0.4 ms**.
- Upstream is unfixed as of master `9827f2748` (verified 2026-07-27; the deadlock
  dates to the `std::thread` rewrite of `ofThread` in 0.10.0, and OF's own
  `ofThread` docs still promise it "does not lock its own mutex at any point").
  A report with reproducers and patches is drafted for filing; when it lands
  upstream, bump the pin and delete both the patch and the `of_patch` rule.
- To move the pin forward as the nightly advances:
  `git -C vendor/openFrameworks fetch --depth 1 origin master && git -C vendor/openFrameworks checkout <sha>`,
  re-verify the patch still applies, then commit the bumped gitlink.
The other addon/library submodules are plain pristine checkouts — nothing else is
patched.

**ofxShapeBatchRenderer → git submodule, pinned to upstream `v1.0`, compiled as-is.**
- The addon has two lives upstream: Zach Gage's original (`v1.0`, Jan 2011 — the
  revision Super Hexagon was built against) and Dan Rosser's later rework (`double`
  vertices, VBO/instanced draw paths). The game needs the former, so the submodule
  pins `v1.0` instead of the branch tip; nothing in the checkout is modified.
- Its one snag on a modern toolchain is its age: it reports over-allocation with
  bare `cerr << … << endl`, which compiled in OF 0.7 because `ofMain.h` did
  `using namespace std;` (dropped in OF 0.10). `src/port/sbr_std_compat.h` supplies
  the two `using` declarations and is injected into that single translation unit
  with `-include` (see `gen_ninja.sh`) — no patch, no fork.
- The game reaches it through one entry point, `addTriangle(ofPoint, ofPoint,
  ofPoint, layer)`; `gameclass::drawgui3dquad` builds its two triangles from
  `ofPoint`s directly, and the Playdate shim mirrors the same v1.0 API.

**FreeImage → git submodule, header only; implementation mocked.**
- FreeImage is only reached by OF's `ofImage` (image loading). The game renders
  GL primitives + freetype text and loads no image at runtime (`precache` is
  scope-cut) — matching the shipped game, whose `ldd` pulls no image library at
  all. So `src/port/freeimage_stubs.c` provides no-op `FreeImage_*` stubs and **no
  FreeImage library is linked**.
- `vendor/freeimage` is a submodule of `danoli3/FreeImage` pinned to `3.19.11`
  (`625117b`), shallow. Only `Source/FreeImage.h` is used — the mock and OF's
  `ofImage.cpp` compile against it.
- Why that fork: FreeImage has **no upstream git repo at all** (its SourceForge
  project exposes only CVS and SVN, so it cannot be a submodule), and the
  openFrameworks repo ships no copy of the header — OF pulls FreeImage as a
  prebuilt release artifact via `scripts/*/download_libs.sh`. `danoli3/FreeImage`
  is the source **openFrameworks' own apothecary uses**
  (`apothecary/formulas/FreeImage/FreeImage.sh`: `GIT_URL=…/danoli3/FreeImage`,
  `GIT_TAG=3.19.11`), so this pin tracks exactly what OF builds against.
- This replaced an untracked on-disk copy of the much older 3.15.3 header, which
  had made the tree unbuildable from a fresh clone. 3.19.11 is a strict superset
  for our purposes: every `FIF_*` enum value is unchanged (it only adds
  `FIF_WEBP`/`FIF_JXR`), and it declares every symbol the stubs define. It also
  let four bogus `-DJPEG_*` overrides be deleted from `gen_ninja.sh` — see the
  comment there.

## About the code

- **The game classes, mostly one `.cpp` each.** The decomp-era `.inl`
  fragments have been merged back into their parent `.cpp` (they were textual
  includes compiled in a specific order inside one TU, never standalone). A few
  classes are split across several `.cpp` for readability where the split is
  safe (`gameclass_generatewave.cpp`, `gameclass_drawgui_{shapes,text}.cpp`,
  `superhex_game{input,logic}.cpp`).

- **`generatewave` is real wave code, not a table.** It was originally a ~16 K-
  line Ghidra dump — an inlined slot-allocator welded together by ~540
  `goto`/`LAB_` labels. It is now `gameclass_generatewave.cpp`: a dispatch on
  the wave id that calls 33 named `gameclass::wave_<id>()` members, each built
  from `spawnwall()`/`addenemy()` calls. 0 gotos, 0 labels.

- **Members are named, not raw offsets.** The reconstruction originally accessed
  fields by raw offset (`*(int*)(self + 0xNNN)`); the tree has since been
  converted to named struct members (`grep reinterpret_cast src/` == 0). A
  handful of `field_XXXX` members remain where the field's purpose isn't yet
  identified, and six drawgui/graphics free-functions still use offset C-casts
  (see *Known limitations*). One build flag is load-bearing:
  - `-fno-strict-aliasing` — a few self-relative type puns remain (POD tail
    views, the cos/sin table aliasing); without this the optimizer can delete
    stores it wrongly thinks are dead. The tree is otherwise on the **modern**
    C++11 `std::string` ABI throughout.

## Windowing backend (GLFW)

The window / input / GL-context layer is openFrameworks' **stock GLFW backend**
(`ofAppGLFWWindow`), created by `ofSetupOpenGL(768, 480, OF_WINDOW)` in
`main.cpp`. (The original GOG binary used a private GLUT-era fork; the byte-match
research track reconstructed an SDL2 backend, but this from-source port tracks
stock OF, which is GLFW.)

`main.cpp` forces the **GLFW X11 backend** (`glfwInitHint(GLFW_PLATFORM,
GLFW_PLATFORM_X11)`) before OF calls `glfwInit`. OF's `ofAppGLFWWindow` makes
unconditional X11 calls (IME, window icon, keyboard) that crash on a native
Wayland GLFW context; X11 works on X11 sessions and, via Xwayland, on Wayland
sessions too — so this runs everywhere. (OF upstream now forces the same hint;
ours is belt-and-suspenders.)

`main.cpp` also zero-initialises the `superhex` object before construction
(`calloc` + placement-new, mirroring the original's `operator new` + `memset`):
a few decompiled fields have no constructor initialiser, and `ofSetupOpenGL`
churns the heap enough (GL context creation allocates) that `new superhex()`
would otherwise read garbage where GLUT happened to get fresh zeroed pages.

## Known limitations

Documented, not release blockers — the gate is green with all of these:

- **Six free-functions still use raw-offset C-casts** instead of named members:
  `gameclass_drawgui_{text,shapes}` and the `graphicsclass` compose/setpal/
  draw3dscene bodies. They are Ghidra `_impl(char *self, …)` free functions; the
  typed-member conversion crashes at a specific gameover frame (unresolved), so
  they were left as explicit offset arithmetic. Faithful, just less readable.
- **One latent out-of-model read** in the credits screen
  (`gameclass_drawgui_text.cpp`, `credits[]` indexed past its declared model):
  benign in normal play, but flagged by UBSAN. Fix or model before enabling a
  sanitizer build in CI.
- **Online leaderboards are removed.** Scoreoid.com, the provider that hosted
  these leaderboards is not online anymore.

## Scope

**Works:** hexagon + tunnel + player rendering, palette/visual effects, the
full HUD/menu text, menu navigation, the play loop (start → steer with
wall-blocking → collide → death → restart), and **full audio**: streamed music
tracks, all 16 sound effects, per-rank level-up voices, the new-record chime +
flash, and the music-beat-driven camera pulse. The ALSA/JACK warnings on stdout
at launch come from OpenAL enumerating devices and are harmless.

**Out of scope (by project decision):** network / online leaderboards are removed
entirely (the Scoreoid HTTP client is gone). Local score/settings persistence to
XML still works.
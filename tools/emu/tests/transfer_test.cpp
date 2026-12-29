#include "Arduino.h"
#include "Preferences.h"
#include "pet.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
uint32_t g_seed = 23; FakeSerial Serial; FakeESP ESP; FakeWire Wire;
volatile int g_touchX = 0, g_touchY = 0; volatile bool g_touchDown = false; bool wasPressed = false;
static uint32_t g_ms = 0; uint32_t millis() { return g_ms; }
void FakeESP::restart() { exit(0); }
int FakeSerial::available() { return 0; } String FakeSerial::readStringUntil(char) { return String(""); }
void sfxPlay(uint8_t) {}
static int bad = 0;
static void ck(bool ok, const char *w) { printf("%s  %s\n", ok ? "PASS" : "FAIL", w); if (!ok) bad++; }
static const uint32_t DAY = 86400, D0 = 20000 * DAY + 12 * 3600;

static PartyMon mon(int16_t dex, uint16_t lv) {
  PartyMon m; m.dex = dex; m.level = lv; m.ivAtk = 11; m.ivDef = 12; m.ivSpe = 13; m.ivHp = 14;
  m.trAtk = 5; m.trDef = 6; m.trSpe = 7; m.medals = 3; m.shiny = 0; strcpy(m.nick, "Rex");
  return m;
}

// Compare all exported fields after reboot, not just the two species IDs.
using Bytes = std::vector<uint8_t>;
static Bytes image() {
  Bytes b(SAVE_MAX_BYTES);
  b.resize(saveExport(b.data(), b.size()));
  return b;
}

enum Action { SWAP, BOX, BADGE, FAREWELL, BRING, DAILY, HATCH };
static const long budget = 10000;
static NvsStore seed(Action a) {
  nvs().clear();
  party.begin();
  Pet p; p.begin(); p.dbgHatchAs(135, false); p.setClock(D0);
  p.ageMinutes = 4321;
  p.ivAtk = 14; p.ivDef = 10; p.ivSpe = 20; p.ivHp = 23;
  p.badgesHard = 15;
  for (auto &v : p.badgesHardX) v = 15;
  p.saveNow();
  for (int i=0; i<PARTY_SLOTS; ++i) party.slots[i] = mon(i ? 10+i : 355, 32+i);
  party.hpPct[0] = 45; party.ext[0].live = 1; party.ext[0].ageMinutes = 1877;
  party.save();
  party.box[6] = mon(182,50); party.box[10] = mon(452,54);
  party.boxSave();
  if (a == BRING || a == HATCH) p.newEgg();
  if (a == HATCH) { p.eggTap(); p.eggTap(); }
  if (a == DAILY) p.setGameMode(1);
  return nvs();
}

static long run(const NvsStore &base, Action a, long at) {
  nvs() = base;
  g_seed = 23; g_ms = 100;
  party.begin();
  Pet p; p.begin();
  if (a == FAREWELL) { p.startFarewell(); g_ms += CEREMONY_MS + 1; }
  if (a == DAILY) p.setClock(D0 + DAY);
  Preferences::writeBudget() = at;
  switch (a) {
    case SWAP: p.swapWith(0); break;
    case BOX: party.swapPartyBox(0,10); break;
    case BADGE: p.winBadge(3,4,true); break;
    case FAREWELL: case DAILY: p.advanceAndBank(g_ms,true); break;
    case BRING: p.bringBack(0); break;
    case HATCH: p.eggTap(); break;
  }
  long spent = at - Preferences::writeBudget();
  Preferences::writeBudget() = -1;
  return spent;
}

// Full party, farewell, hatch, swap to the front, then rotate the
// three positions. Each completed rotation is reloaded from disk.
static void jolteon(bool menu, bool fossil) {
  seed(FAREWELL);
  g_ms = 100;
  Pet p; p.begin();
  p.ageMinutes = 72 * 60;
  p.lvlBonus = menu ? 0 : 27;
  if (fossil) p.fossilDex = 564;
  p.saveNow();
  int level = menu ? 73 : 100;
  ck(p.level() == level && p.canFarewellNow() && party.isFull(), "Jolteon eligible at exactly 72 hours with a full team");
  if (menu) p.startRetire(); else p.startFarewell();
  g_ms += CEREMONY_MS + 1;
  ck(p.advanceAndBank(g_ms, true) && p.isEgg(), "farewell produced an egg");
  party.begin();
  ck(party.box[0].dex == 135 && party.box[0].level == level && party.boxCount() == 3,
     "exactly one Jolteon moved to the first free box slot");
  Pet egg; egg.begin();
  egg.eggTap(); egg.eggTap();
  ck(egg.isEgg(), "two taps still leave an egg");
  egg.eggTap();
  ck(!egg.isEgg() && (!fossil || egg.speciesId == 564), "third tap hatches the expected egg");
  int16_t hatched = egg.speciesId;
  int failures = 0;
  for (int i=0; i<200; ++i) {
    Pet live; live.begin();
    if (live.speciesId != hatched || !party.swapPartyBox(0,0) || !live.swapWith(0) ||
        live.speciesId != 135 || live.level() != level || party.slots[0].dex != hatched ||
        party.box[0].dex != 355) { ++failures; break; }
    if (live.wantFarewellButton() || live.canRetireNow() || live.canFarewellNow()) ++failures;
    live.startRetire();
    live.startFarewell();
    live.release();
    if (live.ceremony != CER_NONE || live.retireIsEarly()) ++failures;
    // A second SWAP during the animation must not change anything.
    if (live.swapWith(0)) ++failures;
    g_ms += EVOLVE_ANIM_MS;
    if (!live.swapWith(0) || !party.swapPartyBox(0,0)) { ++failures; break; }
    // Rapid team/box moves while the front animation is still running.
    if (!party.swapPartyBox(0,6) || !party.swapPartyBox(0,10) ||
        !party.swapPartyBox(0,10) || !party.swapPartyBox(0,6)) ++failures;
    if (!saveRecoverTransfer()) ++failures;
    party.begin();
    Pet boot; boot.begin();
    if (boot.speciesId != hatched || party.slots[0].dex != 355 || party.hpPct[0] != 45 ||
        party.ext[0].ageMinutes != 1877 || party.box[0].dex != 135 || party.box[0].level != level ||
        party.box[6].dex != 182 || party.box[10].dex != 452 ||
        party.count()!=6 || party.boxCount()!=3 || boot.badgeCount(true)!=28) ++failures;
    g_ms += EVOLVE_ANIM_MS;
  }
  printf("    Jolteon level %d, hatch #%d: %d errors\n", level, hatched, failures);
  ck(!failures, "200 rapid rotations and reloads preserve all identities, HP, age and badges");
}

static void fullBox() {
  seed(FAREWELL);
  for (int i=0; i<BOX_SLOTS; ++i) party.box[i] = mon(182,50);
  ck(party.boxSave(), "the full 1008-slot box fits");
  Pet p; p.begin();
  p.startFarewell();
  g_ms += CEREMONY_MS + 1;
  ck(!p.advanceAndBank(g_ms,true) && p.isEgg() && p.endedKind == CER_FAREWELL,
     "all storage full: an explicit replacement is pending");
  Pet after; after.begin();
  ck(after.endedKind == CER_FAREWELL && after.endedMon.dex == 135 &&
     after.finishChoice(0), "the pending choice survives a restart");
  Pet boot; boot.begin();
  ck(party.begin() && boot.endedKind == CER_NONE && party.slots[0].dex == 135 &&
     party.boxCount() == BOX_SLOTS, "the replacement is applied only once");
}

int main() {
  fullBox();
  jolteon(false, true);
  jolteon(true, false);
  for (Action a : {BOX, SWAP, BADGE, FAREWELL, BRING, DAILY, HATCH}) {
    auto base = seed(a);
    run(base,a,0);
    auto before = image();
    long writes = run(base,a,budget);
    auto after = image();
    ck(before != after && writes > 4 && !saveTransferActive(), "operation committed");
    int mixed = 0;
    for (long cut=0; cut<=writes; ++cut) {
      run(base,a,cut);
      if (!saveRecoverTransfer() || image() != (cut == writes ? after : before)) ++mixed;
    }
    printf("    action %d: %ld cut points, %d inconsistent saves\n",a,writes+1,mixed);
    ck(!mixed, "each cut leaves exactly the previous or the committed save");
    if (a != BOX) continue;
    run(base,a,writes-1);
    auto interrupted = nvs();
    nvs()["svUndo"].back() ^= 1;
    ck(!saveRecoverTransfer() && nvs()["svTxn"][0], "corrupt recovery data blocks play");
    nvs() = interrupted;
    Preferences::writeBudget() = budget;
    saveRecoverTransfer();
    long recoveryWrites = budget - Preferences::writeBudget();
    Preferences::writeBudget() = -1;
    int failed = 0;
    for (long cut=0;cut<recoveryWrites;++cut) {
      nvs() = interrupted;
      Preferences::writeBudget() = cut;
      saveRecoverTransfer();
      Preferences::writeBudget() = -1;
      if (!saveRecoverTransfer() || image()!=before) ++failed;
    }
    printf("    recovery: %ld cut points\n",recoveryWrites);
    ck(!failed, "rollback survives a second power failure");
    nvs() = base;
    Bytes sd(SAVE_COPY_CAP);
    sd.resize(saveCopyPack(sd.data(),sd.size(),123));
    run(base,a,budget);
    ck(!saveCopyRestore(sd.data(),sd.size(),nullptr,0) && image()==after,
       "a stale SD copy cannot undo a completed exchange");
  }
  return bad ? 1 : 0;
}

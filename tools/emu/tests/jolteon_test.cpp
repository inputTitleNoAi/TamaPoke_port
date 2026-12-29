// Real menu hit handlers, timed farewell and forced reload of both stores.
#include "Arduino.h"
#include "Preferences.h"
#include "pet.h"
#include <cassert>
#include <cstdio>
uint32_t g_seed = 11;
FakeSerial Serial;
FakeESP ESP;
FakeWire Wire;
volatile int g_touchX = 0, g_touchY = 0;
volatile bool g_touchDown = false;
void FakeESP::restart() { exit(1); }
int FakeSerial::available() { return 0; }
String FakeSerial::readStringUntil(char) { return String(""); }
void setup();
void loop();
void onTap(int16_t,int16_t);
extern Pet pet;
extern bool partyOpen, boxOpen;
extern uint8_t partyDetail, choiceKind;
extern uint16_t boxSel;

int main() {
  setup();
  pet.dbgHatchAs(135,false);
  pet.ageMinutes = 72 * 60;
  pet.lvlBonus = 27;
  pet.fossilDex = 564;
  pet.saveNow();
  for (int i=0;i<6;++i) {
    PartyMon m;
    m.dex = i ? 10+i : 355;
    m.level = 32;
    assert(party.add(m));
  }
  assert(pet.level()==100 && pet.wantFarewellButton());
  onTap(233,202);
  assert(choiceKind==2);
  onTap(233,232);
  assert(pet.ceremony==CER_FAREWELL);
  emuSetMillis(millis()+CEREMONY_MS+2);
  loop();
  assert(pet.isEgg() && party.boxCount()==1 && party.box[0].dex==135);
  for (int i=0;i<3;++i) onTap(233,260);
  assert(pet.speciesId==564);
  puts("PASS  Level 100 Jolteon, 72 hours: farewell dialog, box and Tirtouga egg hatched by three taps");
  for (int i=0;i<20;++i) {
    partyOpen=true;
    onTap(230,340);                  // BOX
    assert(boxOpen);
    onTap(130,120);                  // slot one, team full
    assert(!boxOpen && boxSel==1);
    onTap(130,120);                  // exchange with team slot one
    assert(!boxSel && party.slots[0].dex==135 && party.box[0].dex==355);
    onTap(130,120);
    assert(partyDetail==1);
    onTap(160,360); onTap(160,360);  // SWAP
    assert(!partyOpen && pet.speciesId==135 && party.slots[0].dex==564);
    emuSetMillis(millis()+EVOLVE_ANIM_MS+1);
    assert(!pet.wantFarewellButton() && !pet.canRetireNow());
    onTap(233,202);   // a tap where the farewell prompt used to be
    assert(!choiceKind && pet.ceremony == CER_NONE && !pet.isEgg());
    Pet reloaded; reloaded.begin();
    assert(reloaded.speciesId == 135 && !reloaded.canFarewellNow());
    partyOpen=true;
    onTap(130,120); onTap(160,360); onTap(160,360);
    assert(!partyOpen && pet.speciesId==564);
    partyOpen=true;
    onTap(230,340); onTap(130,120); onTap(130,120);
    assert(saveRecoverTransfer());
    party.begin();
    Pet saved; saved.begin();
    assert(saved.speciesId==564 && party.count()==6 && party.boxCount()==1);
    assert(party.slots[0].dex==355 && party.box[0].dex==135 && party.box[0].level==100);
    emuSetMillis(millis()+EVOLVE_ANIM_MS+1);
  }
  puts("PASS  20 BOX/SWAP sequences with reloads and no second farewell");
}

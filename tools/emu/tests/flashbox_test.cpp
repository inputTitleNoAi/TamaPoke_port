#include "flash/FFat.h"
#include "party.h"
#include "save.h"
#include <cassert>
#include <cstdio>
int main() {
  Preferences p;
  p.begin("tamapoke",false);
  p.putBool("init", true);
  fault = MOUNT;
  assert(!party.begin() && !FFat.formatted);
  fault = OK;
  assert(party.begin());
  party.slots[0].dex = 355;
  party.box[6].dex = 182;
  assert(party.save() && party.boxSave());
  for (auto f : {SHORT_UNDO, SHORT_BOX, BAD_CRC, REMOVE, RENAME}) {
    fault = f;
    assert(!party.swapPartyBox(0,6));
    fault = OK;
    assert(saveRecoverTransfer() && party.begin());
    assert(party.slots[0].dex == 355 && party.box[6].dex == 182);
    assert(party.count() == 1 && party.boxCount() == 1);
  }
  assert(party.swapPartyBox(0,6) && party.begin());
  assert(party.slots[0].dex == 182 && party.box[6].dex == 355);
  FFat.files["/box.tmp"] = FFat.files["/box.bin"];
  FFat.files["/box.bin"].back() ^= 1;
  assert(party.begin() && party.box[6].dex == 355);
  FFat.files["/box.tmp"].clear();
  assert(!party.begin());
  uint8_t out[SAVE_MAX_BYTES];
  assert(saveExport(out,sizeof(out)) == 0);
  puts("PASS  Mount failure, short writes, bad CRC, remove/rename failure and corrupt box recovery");
}

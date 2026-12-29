// Fault-injecting file API only for the hardware branch of party.cpp.
// The production CRC, file replacement, NVS marker and recovery run unchanged.
#pragma once
#include <map>
#include <string>
#include <vector>
#include <cstring>

#define FILE_READ 0
#define FILE_WRITE 1
using TestFile = std::vector<uint8_t>;
enum Fault { OK, MOUNT, SHORT_UNDO, SHORT_BOX, BAD_CRC, REMOVE, RENAME };
inline Fault fault = OK;
struct File {
  TestFile *data;
  std::string path;
  size_t offset = 0;
  explicit operator bool() const { return data != nullptr; }
  size_t size() const { return data->size(); }
  size_t read(uint8_t *out, size_t n) {
    if (offset + n > size()) return 0;
    memcpy(out, data->data()+offset, n);
    offset += n;
    return n;
  }
  size_t write(const uint8_t *in, size_t n) {
    if ((fault == SHORT_BOX && path == "/box.tmp") ||
        (fault == SHORT_UNDO && path == "/undo.bin")) n /= 2;
    data->insert(data->end(), in, in+n);
    if (fault == BAD_CRC && path == "/box.tmp" && n == 4) data->back() ^= 1;
    return n;
  }
  void close() {}
};
struct TestFat {
  std::map<std::string,TestFile> files;
  bool formatted = false;
  bool begin(bool format) { formatted |= format; return fault != MOUNT; }
  bool exists(const char *s) { return files.count(s); }
  File open(const char *s, int mode) {
    if (mode == FILE_WRITE) files[s].clear();
    return {exists(s) ? &files[s] : nullptr, s};
  }
  bool remove(const char *s) { return fault != REMOVE && files.erase(s); }
  bool rename(const char *a,const char *b) {
    if (fault == RENAME || !exists(a)) return false;
    files[b] = files[a];
    return files.erase(a);
  }
};
inline TestFat FFat;

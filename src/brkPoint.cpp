#include "brkPoint.hpp"

#include <stdlib.h>

#include <cstdio>

#include "ptraceWrappers.h"

BreakPoint::BreakPoint(pid_t pid, std::uint64_t addr)
    : mPid(pid), mAddr(addr), mReadByte(0), mEnabled(false) {}

bool BreakPoint::isEnabled() const { return mEnabled; }

std::uint64_t BreakPoint::getAddr() const { return mAddr; }

[[nodiscard("enableBP() status discarded")]] int BreakPoint::enableBP() {
  auto readWord = ptReadMem(mPid, mAddr);
  mReadByte = static_cast<std::uint8_t>(readWord & 0xff);
  auto writeWord = ((readWord & ~(0xffULL)) | 0xcc);
  if (ptWriteMem(mPid, mAddr, writeWord) == -1) {
    std::perror("BreakPoint not enabled");
    return -1;
  }
  mEnabled = true;
  return 0;
}

[[nodiscard("disableBP status discarded")]] int BreakPoint::disableBP() {
  auto readWord = ptReadMem(mPid, mAddr);
  auto writeWord =
      ((readWord & ~(0xffULL)) | static_cast<std::uint64_t>(mReadByte));
  if (ptWriteMem(mPid, mAddr, writeWord) == -1) {
    std::perror("BreakPoint not disabled");
    return -1;
  }
  mEnabled = false;
  return 0;
}

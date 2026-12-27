#ifndef REGISTERS_HPP_
#define REGISTERS_HPP_

#include <sys/types.h>
#include <sys/user.h>

#include <cstdint>
#include <optional>
#include <string>

enum class Regs {
  rax,
  rbx,
  rcx,
  rdx,
  rdi,
  rsi,
  rsp,
  rbp,
  r8,
  r9,
  r10,
  r11,
  r12,
  r13,
  r14,
  r15,
  eflags,
  rip
};

class Registers {
 public:
  explicit Registers(pid_t pid);
  Registers()                             = delete;
  Registers(const Registers&)             = delete;
  Registers& operator=(const Registers&)  = delete;
  Registers(Registers&&)                  = delete;
  Registers& operator=(Registers&&)       = delete;

  int getRegisters();
  int setRegisters(user_regs_struct& regs);
  const std::optional<Regs> getRegister(const std::string& regName) const;
  uint64_t getRegisterValue(Regs reg) const;
  int setRegister(const Regs reg, uint64_t value);
  void renderRegisters() const;

 private:
  pid_t mPid;
  user_regs_struct mRegs;
};

#endif

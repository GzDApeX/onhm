// ==== SetState @ 100174b10 ====

/* CArena::SetState(CArena::ArenaState) */

void __thiscall CArena::SetState(CArena *this,int param_2)

{
  *(undefined8 *)(this + 0x18) = 0xffffffffffffffff;
  *(undefined4 *)(this + 0x20) = 0xffffffff;
  *(undefined8 *)(this + 0x28) = 0xffffffffffffffff;
  *(undefined4 *)(this + 0x30) = 0xffffffff;
  if (param_2 < 4) {
    if (param_2 == 0) {
      *(undefined8 *)(this + 0x28) = 0xffffffffffffffff;
      *(undefined8 *)(this + 8) = 0xffffffffffffffff;
      *(undefined8 *)(this + 0x10) = 0xffffffffffffffff;
      *(undefined8 *)(this + 0x18) = 0xffffffffffffffff;
      *(undefined4 *)(this + 0x20) = 0xffffffff;
      *(undefined4 *)(this + 0x178) = 0;
      *(undefined4 *)(this + 0x220) = 0;
      *(undefined4 *)this = 0;
      return;
    }
    if (param_2 == 1) {
      *(undefined8 *)(this + 0x18) = 0;
      *(undefined4 *)this = 1;
      return;
    }
  }
  else {
    if (param_2 == 4) {
      *(undefined4 *)(this + 0x20) = 0;
      *(undefined4 *)this = 4;
      return;
    }
    if (param_2 == 5) {
      *(undefined8 *)(this + 0x28) = 0;
    }
    else if (param_2 == 6) {
      *(undefined4 *)(this + 0x30) = 0;
      *(undefined4 *)this = 6;
      return;
    }
  }
  *(int *)this = param_2;
  return;
}

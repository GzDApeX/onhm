// ==== UpdateProcessMostly @ 100bbcc98 ====

/* Achievement::UpdateProcessMostly() */

byte __thiscall Achievement::UpdateProcessMostly(Achievement *this)

{
  if (((byte)this[0x194] & 1) == 0) {
    if (*(int *)(this + 0xbc) != 0) {
      *(int *)(this + 0x16c) = *(int *)(this + 0xbc) + -1;
    }
    if (*(int *)(this + 0xc0) != 0) {
      *(int *)(this + 0x170) = *(int *)(this + 0xc0) + -1;
    }
    if (*(int *)(this + 0xc4) != 0) {
      *(int *)(this + 0x174) = *(int *)(this + 0xc4) + -1;
    }
    if (*(int *)(this + 200) != 0) {
      *(int *)(this + 0x178) = *(int *)(this + 200) + -1;
    }
    if (*(int *)(this + 0xcc) != 0) {
      *(int *)(this + 0x17c) = *(int *)(this + 0xcc) + -1;
    }
    if (*(int *)(this + 0xd0) != 0) {
      *(int *)(this + 0x180) = *(int *)(this + 0xd0) + -1;
    }
    if (*(int *)(this + 0xd4) != 0) {
      *(int *)(this + 0x184) = *(int *)(this + 0xd4) + -1;
    }
    if (*(int *)(this + 0xd8) != 0) {
      *(int *)(this + 0x188) = *(int *)(this + 0xd8) + -1;
    }
    if (*(int *)(this + 0xdc) != 0) {
      *(int *)(this + 0x18c) = *(int *)(this + 0xdc) + -1;
    }
    if (*(int *)(this + 0xe0) != 0) {
      *(int *)(this + 400) = *(int *)(this + 0xe0) + -1;
    }
  }
  return (byte)this[0x194] ^ 1;
}

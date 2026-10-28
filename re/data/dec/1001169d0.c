// ==== GetQuestLogSlotByEntry @ 100116944 ====

/* Hero::GetQuestLogSlotByEntry(unsigned int) */

undefined8 __thiscall Hero::GetQuestLogSlotByEntry(Hero *this,uint param_1)

{
  if ((*(long *)(this + 0x7f98) != 0) && (*(uint *)(*(long *)(this + 0x7f98) + 0xc) == param_1)) {
    return 0;
  }
  if ((*(long *)(this + 0x7fa0) != 0) && (*(uint *)(*(long *)(this + 0x7fa0) + 0xc) == param_1)) {
    return 1;
  }
  if ((*(long *)(this + 0x7fa8) != 0) && (*(uint *)(*(long *)(this + 0x7fa8) + 0xc) == param_1)) {
    return 2;
  }
  if ((*(long *)(this + 0x7fb0) != 0) && (*(uint *)(*(long *)(this + 0x7fb0) + 0xc) == param_1)) {
    return 3;
  }
  if ((*(long *)(this + 0x7fb8) != 0) && (*(uint *)(*(long *)(this + 0x7fb8) + 0xc) == param_1)) {
    return 4;
  }
  if ((*(long *)(this + 0x7fc0) != 0) && (*(uint *)(*(long *)(this + 0x7fc0) + 0xc) == param_1)) {
    return 5;
  }
  if ((*(long *)(this + 0x7fc8) != 0) && (*(uint *)(*(long *)(this + 0x7fc8) + 0xc) == param_1)) {
    return 6;
  }
  if ((*(long *)(this + 0x7fd0) != 0) && (*(uint *)(*(long *)(this + 0x7fd0) + 0xc) == param_1)) {
    return 7;
  }
  if ((*(long *)(this + 0x7fd8) != 0) && (*(uint *)(*(long *)(this + 0x7fd8) + 0xc) == param_1)) {
    return 8;
  }
  if ((*(long *)(this + 0x7fe0) != 0) && (*(uint *)(*(long *)(this + 0x7fe0) + 0xc) == param_1)) {
    return 9;
  }
  if ((*(long *)(this + 0x7fe8) != 0) && (*(uint *)(*(long *)(this + 0x7fe8) + 0xc) == param_1)) {
    return 10;
  }
  if ((*(long *)(this + 0x7ff0) != 0) && (*(uint *)(*(long *)(this + 0x7ff0) + 0xc) == param_1)) {
    return 0xb;
  }
  if ((*(long *)(this + 0x7ff8) != 0) && (*(uint *)(*(long *)(this + 0x7ff8) + 0xc) == param_1)) {
    return 0xc;
  }
  if ((*(long *)(this + 0x8000) != 0) && (*(uint *)(*(long *)(this + 0x8000) + 0xc) == param_1)) {
    return 0xd;
  }
  if ((*(long *)(this + 0x8008) != 0) && (*(uint *)(*(long *)(this + 0x8008) + 0xc) == param_1)) {
    return 0xe;
  }
  if ((*(long *)(this + 0x8010) != 0) && (*(uint *)(*(long *)(this + 0x8010) + 0xc) == param_1)) {
    return 0xf;
  }
  if ((*(long *)(this + 0x8018) != 0) && (*(uint *)(*(long *)(this + 0x8018) + 0xc) == param_1)) {
    return 0x10;
  }
  if ((*(long *)(this + 0x8020) != 0) && (*(uint *)(*(long *)(this + 0x8020) + 0xc) == param_1)) {
    return 0x11;
  }
  if ((*(long *)(this + 0x8028) != 0) && (*(uint *)(*(long *)(this + 0x8028) + 0xc) == param_1)) {
    return 0x12;
  }
  if ((*(long *)(this + 0x8030) != 0) && (*(uint *)(*(long *)(this + 0x8030) + 0xc) == param_1)) {
    return 0x13;
  }
  return 0xffffffff;
}

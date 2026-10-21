// ==== Candidate @ 100051098 ====

/* PersonalLoot::Candidate(Creature*) */

undefined8 PersonalLoot::Candidate(Creature *param_1)

{
  int iVar1;
  undefined8 uVar2;
  
  if (param_1 == (Creature *)0x0) {
    return 0;
  }
  if (DAT_100fdb5e0 == '\0') {
    return 0;
  }
  uVar2 = (**(code **)(*(long *)param_1 + 0x240))(param_1);
  if ((int)uVar2 == 0) {
    return uVar2;
  }
  if (((byte)param_1[0xe0] & 1) == 0) {
    iVar1 = *(int *)(param_1 + 0x760);
    if (iVar1 < 0x114a) {
      if ((iVar1 - 0x106aU < 0x1e) && ((1 << (ulong)(iVar1 - 0x106aU & 0x1f) & 0x28000141U) != 0)) {
        return 1;
      }
      if ((iVar1 - 0xef8U < 0xd) && ((1 << (ulong)(iVar1 - 0xef8U & 0x1f) & 0x1809U) != 0)) {
        return 1;
      }
      if ((iVar1 - 0xdcfU < 8) && ((1 << (ulong)(iVar1 - 0xdcfU & 0x1f) & 0xc1U) != 0)) {
        return 1;
      }
    }
    else if (iVar1 < 0x12c8) {
      if ((iVar1 - 0x1224U < 0x15) && ((1 << (ulong)(iVar1 - 0x1224U & 0x1f) & 0x180007U) != 0)) {
        return 1;
      }
      if (iVar1 - 0x114aU < 2) {
        return 1;
      }
      if (iVar1 == 0x1196) {
        return 1;
      }
    }
    else if (iVar1 - 0x12c8U < 5) {
      return 1;
    }
  }
  return 0;
}

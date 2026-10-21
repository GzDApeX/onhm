// ==== WorldCandidate @ 10005106c ====

/* PersonalLoot::WorldCandidate(Creature*) */

uint PersonalLoot::WorldCandidate(Creature *param_1)

{
  uint uVar1;
  
  if (param_1 != (Creature *)0x0) {
    uVar1 = 0;
    if (*(int *)(param_1 + 0x760) - 0xef8U < 0xd) {
      uVar1 = 0x1809 >> (ulong)(*(int *)(param_1 + 0x760) - 0xef8U & 0x1f);
    }
    return uVar1 & 1;
  }
  return 0;
}

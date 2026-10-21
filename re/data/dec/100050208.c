// ==== WireVersion @ 100050208 ====

/* PersonalLoot::WireVersion() */

undefined4 PersonalLoot::WireVersion(void)

{
  undefined4 uVar1;
  
  uVar1 = 4;
  if (DAT_100fdb560 == '\0') {
    uVar1 = 5;
  }
  return uVar1;
}

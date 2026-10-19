// ==== SpellInterrupted @ 10004d1f4 ====

/* LootPrizeRouting::SpellInterrupted(unsigned long long, unsigned int) */

void LootPrizeRouting::SpellInterrupted(ulonglong param_1,uint param_2)

{
  if (param_1 == *(ulonglong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88)) {
    FUN_10004d21c(&DAT_100fdb488,param_2);
    return;
  }
  return;
}

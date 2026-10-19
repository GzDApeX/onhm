// ==== SpellFailed @ 10004d1c0 ====

/* LootPrizeRouting::SpellFailed(unsigned long long, unsigned int, unsigned int) */

void LootPrizeRouting::SpellFailed(ulonglong param_1,uint param_2,uint param_3)

{
  if ((param_3 >> 1 != 0x4004) &&
     (param_1 == *(ulonglong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88))) {
    FUN_10004d21c(&DAT_100fdb488,param_2);
    return;
  }
  return;
}

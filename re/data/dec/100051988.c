// ==== Forget @ 100051988 ====

/* PersonalLoot::Forget(unsigned long long) */

void PersonalLoot::Forget(ulonglong param_1)

{
  ulonglong local_18;
  
  if (DAT_100fdb5f0 == param_1) {
    DAT_100fdb5f0 = 0;
  }
  local_18 = param_1;
  FUN_100056ca0(&DAT_100fdb548,&local_18);
  if (DAT_100fdb5e8 == local_18) {
    DAT_100fdb5e8 = 0;
    DAT_100f83940 = 0xffffffff;
  }
  if (DAT_100fdb5d8 == local_18) {
    DAT_100fdb5d8 = 0;
    DAT_100fdb5fa = 0;
    RefreshPersonalLootUI(false);
  }
  return;
}

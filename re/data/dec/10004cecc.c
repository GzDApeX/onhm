// ==== IsPending @ 10004cecc ====

/* LootPrizeRouting::IsPending(unsigned long long) */

bool LootPrizeRouting::IsPending(ulonglong param_1)

{
  bool bVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  
  bVar1 = false;
  puVar2 = DAT_100fdb490;
  if (param_1 != 0) {
    for (; puVar2 != (undefined8 *)0x0; puVar2 = (undefined8 *)puVar2[1]) {
      while (param_1 < (ulong)puVar2[4]) {
        puVar2 = (undefined8 *)*puVar2;
        if (puVar2 == (undefined8 *)0x0) goto LAB_10004cf20;
      }
      if (param_1 <= (ulong)puVar2[4]) {
        if ((undefined8 **)puVar2 != &DAT_100fdb490) {
          return true;
        }
        break;
      }
    }
LAB_10004cf20:
    if (DAT_100fdb4a8 == (undefined8 *)0x0) {
      return false;
    }
    puVar2 = DAT_100fdb4a8;
    do {
      while ((ulong)puVar2[4] <= param_1) {
        puVar3 = puVar2;
        if ((param_1 <= (ulong)puVar2[4]) ||
           (puVar2 = (undefined8 *)puVar2[1], puVar3 = &DAT_100fdb4a8, puVar2 == (undefined8 *)0x0))
        goto LAB_10004cf60;
      }
      puVar2 = (undefined8 *)*puVar2;
      puVar3 = &DAT_100fdb4a8;
    } while (puVar2 != (undefined8 *)0x0);
LAB_10004cf60:
    bVar1 = (undefined8 **)puVar3 != &DAT_100fdb4a8;
  }
  return bVar1;
}

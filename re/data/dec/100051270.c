// ==== CanClose @ 100051270 ====

/* PersonalLoot::CanClose() */

bool PersonalLoot::CanClose(void)

{
  undefined8 *puVar1;
  
  puVar1 = DAT_100fdb550;
  while( true ) {
    while( true ) {
      if (puVar1 == (undefined8 *)0x0) {
        return true;
      }
      if ((ulong)puVar1[4] <= DAT_100fdb5d8) break;
      puVar1 = (undefined8 *)*puVar1;
    }
    if (DAT_100fdb5d8 <= (ulong)puVar1[4]) break;
    puVar1 = (undefined8 *)puVar1[1];
  }
  if ((undefined8 **)puVar1 == &DAT_100fdb550) {
    return true;
  }
  return *(int *)((long)puVar1 + 0x104) == 0;
}

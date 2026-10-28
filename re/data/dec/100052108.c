// ==== FUN_100052108 @ 100052108 ====

void FUN_100052108(void)

{
  ulong uVar1;
  undefined8 *puVar2;
  
  uVar1 = DAT_100fdb5f0;
  if ((DAT_100fdb5f0 != 0) &&
     ((DAT_100fdb5d8 == DAT_100fdb5f0 && DAT_100fdb604 != '\0') && DAT_100fdb605 != '\0')) {
    DAT_100fdb5f0 = 0;
    for (puVar2 = DAT_100fdb550; puVar2 != (undefined8 *)0x0; puVar2 = (undefined8 *)*puVar2) {
      while ((ulong)puVar2[4] <= uVar1) {
        if (uVar1 <= (ulong)puVar2[4]) {
          if ((undefined8 **)puVar2 == &DAT_100fdb550) {
            DAT_100fdb5f0 = 0;
            return;
          }
          if (*(char *)((long)puVar2 + 0x4b) != '\x01') {
            DAT_100fdb5f0 = 0;
            return;
          }
          if (*(char *)((long)puVar2 + 0x4a) != '\0') {
            DAT_100fdb5f0 = 0;
            return;
          }
          if (*(char *)(puVar2 + 9) != '\x01') {
            DAT_100fdb5f0 = 0;
            return;
          }
          PersonalLoot::Open(uVar1);
          return;
        }
        puVar2 = (undefined8 *)puVar2[1];
        if (puVar2 == (undefined8 *)0x0) {
          DAT_100fdb5f0 = 0;
          return;
        }
      }
    }
  }
  return;
}

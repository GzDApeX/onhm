// ==== PublicLootResult @ 10004da08 ====

/* PersonalLoot::PublicLootResult(unsigned long long, bool) */

void PersonalLoot::PublicLootResult(ulonglong param_1,bool param_2)

{
  undefined8 *puVar1;
  
  if (DAT_100fdb5f0 == param_1) {
    if (!param_2) {
      DAT_100fdb5f0 = 0;
      return;
    }
    DAT_100fdb604 = 1;
    if ((param_1 != 0) && (DAT_100fdb5d8 == param_1 && DAT_100fdb605 != '\0')) {
      DAT_100fdb5f0 = 0;
      for (puVar1 = DAT_100fdb550; puVar1 != (undefined8 *)0x0; puVar1 = (undefined8 *)*puVar1) {
        while ((ulong)puVar1[4] <= param_1) {
          if (param_1 <= (ulong)puVar1[4]) {
            if ((undefined8 **)puVar1 == &DAT_100fdb550) {
              DAT_100fdb5f0 = 0;
              DAT_100fdb604 = 1;
              return;
            }
            if (*(char *)((long)puVar1 + 0x4b) != '\x01') {
              DAT_100fdb5f0 = 0;
              DAT_100fdb604 = 1;
              return;
            }
            if (*(char *)((long)puVar1 + 0x4a) != '\0') {
              DAT_100fdb5f0 = 0;
              DAT_100fdb604 = 1;
              return;
            }
            if (*(char *)(puVar1 + 9) != '\x01') {
              DAT_100fdb5f0 = 0;
              DAT_100fdb604 = 1;
              return;
            }
            Open(param_1);
            return;
          }
          puVar1 = (undefined8 *)puVar1[1];
          if (puVar1 == (undefined8 *)0x0) {
            DAT_100fdb5f0 = 0;
            DAT_100fdb604 = 1;
            return;
          }
        }
      }
    }
  }
  return;
}

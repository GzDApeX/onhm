// ==== KeepPublic @ 10004d964 ====

/* PersonalLoot::KeepPublic(unsigned long long) */

bool PersonalLoot::KeepPublic(ulonglong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  if (DAT_100fdb5e0 == '\x01' && DAT_100fdb5d8 == param_1) {
    puVar1 = DAT_100fdb550;
    if (DAT_100fdb550 == (undefined8 *)0x0) {
      puVar2 = (undefined8 *)0x0;
    }
    else {
      do {
        while ((ulong)puVar1[4] <= param_1) {
          if (param_1 <= (ulong)puVar1[4]) {
            puVar2 = (undefined8 *)0x0;
            if ((undefined8 **)puVar1 != &DAT_100fdb550) {
              puVar2 = puVar1 + 5;
            }
            goto LAB_10004d9d4;
          }
          puVar1 = (undefined8 *)puVar1[1];
          if (puVar1 == (undefined8 *)0x0) {
            puVar2 = (undefined8 *)0x0;
            goto LAB_10004d9d4;
          }
        }
        puVar1 = (undefined8 *)*puVar1;
        puVar2 = (undefined8 *)0x0;
      } while (puVar1 != (undefined8 *)0x0);
    }
LAB_10004d9d4:
    if ((DAT_100fdb5fa & 1) != 0) {
      return true;
    }
    if ((puVar2 != (undefined8 *)0x0) && (*(char *)((long)puVar2 + 0x23) == '\x01')) {
      return *(char *)((long)puVar2 + 0x21) == '\x01';
    }
  }
  return false;
}

// ==== Find @ 100050cf0 ====

/* PersonalLoot::Find(unsigned long long) */

undefined8 * PersonalLoot::Find(ulonglong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  puVar2 = DAT_100fdb550;
  while( true ) {
    if (puVar2 == (undefined8 *)0x0) {
      return (undefined8 *)0x0;
    }
    while (param_1 < (ulong)puVar2[4]) {
      puVar2 = (undefined8 *)*puVar2;
      if (puVar2 == (undefined8 *)0x0) {
        return (undefined8 *)0x0;
      }
    }
    if (param_1 <= (ulong)puVar2[4]) break;
    puVar2 = (undefined8 *)puVar2[1];
  }
  puVar1 = (undefined8 *)0x0;
  if ((undefined8 **)puVar2 != &DAT_100fdb550) {
    puVar1 = puVar2 + 5;
  }
  return puVar1;
}

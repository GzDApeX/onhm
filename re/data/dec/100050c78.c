// ==== RequestCatalog @ 100050c78 ====

/* PersonalLoot::RequestCatalog() */

void PersonalLoot::RequestCatalog(void)

{
  undefined8 *puVar1;
  
  puVar1 = DAT_100fdb550;
  do {
    if (puVar1 == (undefined8 *)0x0) {
      return;
    }
    while ((ulong)puVar1[4] <= DAT_100fdb5d8) {
      if (DAT_100fdb5d8 <= (ulong)puVar1[4]) {
        if (DAT_100fdb5e0 != '\x01' || (undefined8 **)puVar1 == &DAT_100fdb550) {
          return;
        }
        if (*(char *)((long)puVar1 + 0x4b) != '\x01') {
          return;
        }
        if (puVar1[6] == 0) {
          return;
        }
        FUN_100050d44();
        return;
      }
      puVar1 = (undefined8 *)puVar1[1];
      if (puVar1 == (undefined8 *)0x0) {
        return;
      }
    }
    puVar1 = (undefined8 *)*puVar1;
  } while( true );
}

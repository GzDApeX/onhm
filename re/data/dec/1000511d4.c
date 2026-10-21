// ==== Highlight @ 1000511d4 ====

/* PersonalLoot::Highlight(unsigned long long) */

bool PersonalLoot::Highlight(ulonglong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = DAT_100fdb550;
  do {
    if (puVar1 == (undefined8 *)0x0) {
      return false;
    }
    while ((ulong)puVar1[4] <= param_1) {
      if (param_1 <= (ulong)puVar1[4]) {
        if (DAT_100fdb5e0 != '\x01' || (undefined8 **)puVar1 == &DAT_100fdb550) {
          return false;
        }
        if (*(char *)((long)puVar1 + 0x4b) != '\x01') {
          return false;
        }
        if (*(char *)((long)puVar1 + 0x4c) != '\x01') {
          return false;
        }
        return *(char *)(puVar1 + 9) == '\x01';
      }
      puVar1 = (undefined8 *)puVar1[1];
      if (puVar1 == (undefined8 *)0x0) {
        return false;
      }
    }
    puVar1 = (undefined8 *)*puVar1;
  } while( true );
}

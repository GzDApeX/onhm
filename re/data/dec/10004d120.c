// ==== SpellStarted @ 10004d120 ====

/* LootPrizeRouting::SpellStarted(unsigned long long, unsigned int, unsigned int) */

void LootPrizeRouting::SpellStarted(ulonglong param_1,uint param_2,uint param_3)

{
  undefined8 *puVar1;
  bool bVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  
  if ((param_1 == *(ulonglong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88)) &&
     (DAT_100fdb4a0 != &DAT_100fdb4a8)) {
    if (599999 < param_3) {
      param_3 = 600000;
    }
    puVar4 = DAT_100fdb4a0;
    do {
      if (*(uint *)(puVar4 + 5) == param_2) {
        *(uint *)((long)puVar4 + 0x2c) = param_3 + 10000;
      }
      puVar3 = puVar4;
      puVar1 = (undefined8 *)puVar4[1];
      if ((undefined8 *)puVar4[1] == (undefined8 *)0x0) {
        do {
          puVar4 = (undefined8 *)puVar3[2];
          bVar2 = puVar3 != (undefined8 *)*puVar4;
          puVar3 = puVar4;
        } while (bVar2);
      }
      else {
        do {
          puVar4 = puVar1;
          puVar1 = (undefined8 *)*puVar4;
        } while ((undefined8 *)*puVar4 != (undefined8 *)0x0);
      }
    } while (puVar4 != &DAT_100fdb4a8);
  }
  return;
}

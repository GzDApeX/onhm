// ==== SetOffer @ 100052408 ====

/* PersonalLoot::SetOffer(unsigned long long, unsigned long long, unsigned int,
   PersonalLoot::CatalogRow const*, bool) */

undefined8
PersonalLoot::SetOffer
          (ulonglong param_1,ulonglong param_2,uint param_3,CatalogRow *param_4,bool param_5)

{
  CatalogRow CVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  
  puVar3 = &DAT_100fdb550;
  if (DAT_100fdb550 != (undefined8 *)0x0) {
    puVar2 = DAT_100fdb550;
    do {
      while ((ulong)puVar2[4] <= param_1) {
        puVar3 = puVar2;
        if ((param_1 <= (ulong)puVar2[4]) ||
           (puVar2 = (undefined8 *)puVar2[1], puVar3 = &DAT_100fdb550, puVar2 == (undefined8 *)0x0))
        goto LAB_100052460;
      }
      puVar2 = (undefined8 *)*puVar2;
      puVar3 = &DAT_100fdb550;
    } while (puVar2 != (undefined8 *)0x0);
  }
LAB_100052460:
  if (DAT_100fdb5e0 == '\x01') {
    if (param_2 == 0) {
      return 0;
    }
    if ((undefined8 **)puVar3 == &DAT_100fdb550) {
      return 0;
    }
    if (((puVar3[6] == param_2) && (*(char *)(puVar3 + 10) == '\x01')) &&
       (*(uint *)((long)puVar3 + 0x54) == param_3)) {
      *(byte *)(puVar3 + 0xf) = param_5 | *(byte *)(puVar3 + 0xf);
      if ((param_4 == (CatalogRow *)0x0) || (*(int *)(param_4 + 4) == 0)) {
        *(undefined1 *)((long)puVar3 + 0x79) = 0;
      }
      else {
        CVar1 = param_4[8];
        *(bool *)((long)puVar3 + 0x79) = CVar1 == (CatalogRow)0x0;
        if (CVar1 == (CatalogRow)0x0) {
          FUN_100052520(puVar3 + 0x10,param_4);
        }
      }
      if (DAT_100fdb5d8 == param_1) {
        RefreshPersonalLootUI(false);
      }
      return 1;
    }
  }
  return 0;
}

// ==== RegisterRequest @ 100050294 ====

/* PersonalLoot::RegisterRequest(unsigned char, unsigned long long, unsigned long long, unsigned
   short, unsigned char) */

uint PersonalLoot::RegisterRequest
               (uchar param_1,ulonglong param_2,ulonglong param_3,ushort param_4,uchar param_5)

{
  undefined8 *puVar1;
  bool bVar2;
  undefined8 *puVar3;
  long lVar4;
  uint uVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  ulonglong local_78;
  undefined1 uStack_69;
  ulonglong *local_68;
  
  puVar7 = DAT_100fdb568;
  local_78 = param_2;
  if (0x7f < DAT_100fdb578) {
    puVar1 = (undefined8 *)DAT_100fdb568[1];
    if ((undefined8 *)DAT_100fdb568[1] == (undefined8 *)0x0) {
      do {
        puVar6 = (undefined8 *)DAT_100fdb568[2];
        bVar2 = DAT_100fdb568 != (undefined8 *)*puVar6;
        DAT_100fdb568 = puVar6;
      } while (bVar2);
    }
    else {
      do {
        puVar6 = puVar1;
        puVar1 = (undefined8 *)*puVar6;
      } while ((undefined8 *)*puVar6 != (undefined8 *)0x0);
    }
    DAT_100fdb578 = DAT_100fdb578 - 1;
    DAT_100fdb568 = puVar6;
    FUN_100054440(DAT_100fdb570,puVar7);
    operator_delete(puVar7);
  }
  uVar5 = 1;
  if (1 < DAT_100fdb5b8 + 1) {
    uVar5 = DAT_100fdb5b8 + 1;
  }
  puVar7 = &DAT_100fdb570;
  puVar1 = DAT_100fdb570;
  puVar6 = puVar7;
  DAT_100fdb5b8 = uVar5;
  if (DAT_100fdb570 != (undefined8 *)0x0) {
    do {
      while (puVar3 = puVar1, puVar7 = puVar3, uVar5 < *(uint *)(puVar3 + 4)) {
        puVar1 = (undefined8 *)*puVar3;
        puVar6 = puVar3;
        if ((undefined8 *)*puVar3 == (undefined8 *)0x0) goto LAB_1000503a4;
      }
      if (uVar5 <= *(uint *)(puVar3 + 4)) goto LAB_100050418;
      puVar1 = (undefined8 *)puVar3[1];
    } while ((undefined8 *)puVar3[1] != (undefined8 *)0x0);
    puVar6 = puVar3 + 1;
  }
LAB_1000503a4:
  puVar3 = operator_new(0x48);
  *(uint *)(puVar3 + 4) = uVar5;
  puVar3[6] = 0;
  puVar3[5] = 0;
  puVar3[8] = 0;
  puVar3[7] = 0;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = puVar7;
  *puVar6 = puVar3;
  if ((undefined8 *)*DAT_100fdb568 != (undefined8 *)0x0) {
    DAT_100fdb568 = (undefined8 *)*DAT_100fdb568;
  }
  FUN_10000b484(DAT_100fdb570,puVar3);
  DAT_100fdb578 = DAT_100fdb578 + 1;
LAB_100050418:
  *(uchar *)(puVar3 + 5) = param_1;
  *(uchar *)((long)puVar3 + 0x29) = param_5;
  puVar3[6] = param_2;
  puVar3[7] = param_3;
  *(ushort *)(puVar3 + 8) = param_4;
  uVar5 = DAT_100fdb5b8;
  if ((param_1 & 0xfd) == 5) {
    local_68 = &local_78;
    lVar4 = FUN_100056b60(&DAT_100fdb548,&DAT_100fdb548,&DAT_100d09708,&local_68,&uStack_69);
    uVar5 = DAT_100fdb5b8;
    *(uint *)(lVar4 + 0xfc) = DAT_100fdb5b8;
    *(uchar *)(lVar4 + 0x100) = param_1;
    *(undefined4 *)(lVar4 + 0x104) = 5000;
  }
  return uVar5;
}

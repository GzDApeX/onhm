// ==== HandleLootPrizes @ 10004d32c ====

/* WARNING: Removing unreachable block (ram,0x00010004d4ec) */
/* CGameSession::HandleLootPrizes(INetPacket&) */

void __thiscall CGameSession::HandleLootPrizes(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  bool bVar3;
  long lVar4;
  ulong uVar5;
  undefined8 *puVar6;
  ulong uVar7;
  undefined8 *puVar8;
  uint uVar9;
  Item *pIVar10;
  ulong uVar11;
  int *piVar12;
  ulong uVar13;
  int local_aac;
  int local_a98 [10];
  Item local_a70 [256];
  Item aIStack_970 [256];
  Item aIStack_870 [256];
  Item aIStack_770 [256];
  Item aIStack_670 [256];
  Item aIStack_570 [256];
  Item aIStack_470 [256];
  Item aIStack_370 [256];
  Item aIStack_270 [256];
  Item aIStack_170 [256];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  Item::Item(local_a70);
  Item::Item(aIStack_970);
  Item::Item(aIStack_870);
  Item::Item(aIStack_770);
  Item::Item(aIStack_670);
  Item::Item(aIStack_570);
  Item::Item(aIStack_470);
  Item::Item(aIStack_370);
  Item::Item(aIStack_270);
  Item::Item(aIStack_170);
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar11 = uVar7 + 8;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar5 < uVar11) {
    uVar13 = 0;
    uVar11 = uVar7;
  }
  else {
    uVar13 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar11;
  }
  uVar7 = uVar11 + 4;
  if (uVar5 < uVar7) {
    local_aac = 0;
    uVar7 = uVar11;
  }
  else {
    local_aac = *(int *)(*(long *)(param_1 + 0x10) + uVar11);
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  uVar11 = uVar7 + 1;
  if (uVar5 < uVar11) {
    uVar9 = 0;
  }
  else {
    uVar9 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar7 = uVar11;
  }
  puVar8 = DAT_100fdb490;
  if (uVar13 == 0) goto LAB_10004d7ac;
  for (; puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)*puVar8) {
    while ((ulong)puVar8[4] <= uVar13) {
      if (uVar13 <= (ulong)puVar8[4]) {
        if ((undefined8 **)puVar8 != &DAT_100fdb490) goto LAB_10004d554;
        goto LAB_10004d4f0;
      }
      puVar8 = (undefined8 *)puVar8[1];
      if (puVar8 == (undefined8 *)0x0) goto LAB_10004d4f0;
    }
  }
LAB_10004d4f0:
  if (DAT_100fdb4a8 == (undefined8 *)0x0) {
    bVar3 = true;
  }
  else {
    puVar8 = DAT_100fdb4a8;
    do {
      while ((ulong)puVar8[4] <= uVar13) {
        puVar6 = puVar8;
        if ((uVar13 <= (ulong)puVar8[4]) ||
           (puVar8 = (undefined8 *)puVar8[1], puVar6 = &DAT_100fdb4a8, puVar8 == (undefined8 *)0x0))
        goto LAB_10004d530;
      }
      puVar8 = (undefined8 *)*puVar8;
      puVar6 = &DAT_100fdb4a8;
    } while (puVar8 != (undefined8 *)0x0);
LAB_10004d530:
    bVar3 = (undefined8 **)puVar6 == &DAT_100fdb4a8;
  }
  bVar2 = DAT_100fdb5e0 & bVar3 ^ 1;
  if (DAT_100fdb5d8 == uVar13) {
    bVar2 = 1;
  }
  if (bVar2 == 0) goto LAB_10004d7ac;
LAB_10004d554:
  if (9 < uVar9) goto LAB_10004d7ac;
  puVar8 = DAT_100fdb490;
  if (uVar9 != 0) {
    uVar11 = (ulong)uVar9;
    pIVar10 = local_a70;
    piVar12 = local_a98;
    do {
      if (uVar7 + 8 <= uVar5) {
        *(ulong *)(param_1 + 0x18) = uVar7 + 8;
      }
      (**(code **)(*(long *)pIVar10 + 0x18))(pIVar10,param_1);
      uVar7 = *(ulong *)(param_1 + 0x18);
      uVar1 = uVar7 + 4;
      uVar5 = *(ulong *)(param_1 + 0x28);
      if (uVar1 <= uVar5) {
        *piVar12 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar7 = uVar1;
      }
      pIVar10 = pIVar10 + 0x100;
      piVar12 = piVar12 + 1;
      uVar11 = uVar11 - 1;
      puVar8 = DAT_100fdb490;
    } while (uVar11 != 0);
  }
  for (; puVar6 = DAT_100fdb4a8, puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)*puVar8) {
    while ((ulong)puVar8[4] <= uVar13) {
      if (uVar13 <= (ulong)puVar8[4]) {
        if ((undefined8 **)puVar8 != &DAT_100fdb490) goto LAB_10004d670;
        goto joined_r0x00010004d630;
      }
      puVar8 = (undefined8 *)puVar8[1];
      if (puVar8 == (undefined8 *)0x0) goto joined_r0x00010004d630;
    }
  }
joined_r0x00010004d630:
  if (puVar6 != (undefined8 *)0x0) {
    if (uVar13 < (ulong)puVar6[4]) {
      puVar6 = (undefined8 *)*puVar6;
    }
    else {
      if (uVar13 <= (ulong)puVar6[4]) {
        if ((undefined8 **)puVar6 != &DAT_100fdb4a8) {
LAB_10004d670:
          PersonalLoot::PublicInteraction(uVar13,true);
        }
        goto LAB_10004d67c;
      }
      puVar6 = (undefined8 *)puVar6[1];
    }
    goto joined_r0x00010004d630;
  }
LAB_10004d67c:
  if (uVar9 == 0 && local_aac == 0) {
    if (DAT_100fdb5e0 == 1 && DAT_100fdb5d8 == uVar13) {
      puVar8 = DAT_100fdb550;
      if (DAT_100fdb550 == (undefined8 *)0x0) {
        puVar6 = (undefined8 *)0x0;
      }
      else {
        do {
          while ((ulong)puVar8[4] <= uVar13) {
            if (uVar13 <= (ulong)puVar8[4]) {
              puVar6 = (undefined8 *)0x0;
              if ((undefined8 **)puVar8 != &DAT_100fdb550) {
                puVar6 = puVar8 + 5;
              }
              goto LAB_10004d848;
            }
            puVar8 = (undefined8 *)puVar8[1];
            if (puVar8 == (undefined8 *)0x0) {
              puVar6 = (undefined8 *)0x0;
              goto LAB_10004d848;
            }
          }
          puVar8 = (undefined8 *)*puVar8;
          puVar6 = (undefined8 *)0x0;
        } while (puVar8 != (undefined8 *)0x0);
      }
LAB_10004d848:
      if (((DAT_100fdb5fa & 1) != 0) ||
         (((puVar6 != (undefined8 *)0x0 && (*(char *)((long)puVar6 + 0x23) == '\x01')) &&
          (*(char *)((long)puVar6 + 0x21) == '\x01')))) goto LAB_10004d688;
    }
  }
  else {
LAB_10004d688:
    IGM::SetItems2LootDlg
              (*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178),local_a70,local_a98,uVar9,uVar13
               ,local_aac);
    lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    StateManager::SetState(*(StateManager **)(lVar4 + 0x498),0x70,0);
  }
  if (DAT_100fdb5f0 == uVar13) {
    if (uVar9 == 0 && local_aac == 0) {
      DAT_100fdb604 = 1;
      if ((DAT_100fdb5d8 == uVar13) && (DAT_100fdb605 != '\0')) {
        DAT_100fdb5f0 = 0;
        for (puVar8 = DAT_100fdb550; puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)*puVar8) {
          while ((ulong)puVar8[4] <= uVar13) {
            if (uVar13 <= (ulong)puVar8[4]) {
              if ((((undefined8 **)puVar8 != &DAT_100fdb550) &&
                  (*(char *)((long)puVar8 + 0x4b) == '\x01')) &&
                 ((*(char *)((long)puVar8 + 0x4a) == '\0' && (*(char *)(puVar8 + 9) == '\x01')))) {
                PersonalLoot::Open(uVar13);
              }
              goto LAB_10004d7ac;
            }
            puVar8 = (undefined8 *)puVar8[1];
            if (puVar8 == (undefined8 *)0x0) goto LAB_10004d7ac;
          }
        }
      }
    }
    else {
      DAT_100fdb5f0 = 0;
    }
  }
LAB_10004d7ac:
  Item::~Item(aIStack_170);
  Item::~Item(aIStack_270);
  Item::~Item(aIStack_370);
  Item::~Item(aIStack_470);
  Item::~Item(aIStack_570);
  Item::~Item(aIStack_670);
  Item::~Item(aIStack_770);
  Item::~Item(aIStack_870);
  Item::~Item(aIStack_970);
  Item::~Item(local_a70);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

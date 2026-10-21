// ==== Tick @ 100052580 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* PersonalLoot::Tick(int) */

void PersonalLoot::Tick(int param_1)

{
  long lVar1;
  size_t sVar2;
  size_t sVar3;
  undefined8 *puVar4;
  byte bVar5;
  byte bVar6;
  undefined *puVar7;
  undefined *puVar8;
  bool bVar9;
  int iVar10;
  long lVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  long lVar14;
  long lVar15;
  undefined8 *puVar16;
  undefined8 *local_a0;
  undefined8 *puStack_98;
  undefined8 local_90;
  long local_88;
  undefined6 uStack_80;
  undefined2 uStack_7a;
  undefined6 uStack_78;
  undefined8 uStack_72;
  undefined1 *local_68;
  
  if ((DAT_100fdb598 == DAT_100fdb5d8 &&
       CONCAT26(DAT_100fdb5a0._6_2_,(undefined6)DAT_100fdb5a0) != 0) &&
     (DAT_100fdb610 = DAT_100fdb610 + param_1, 0xf9 < DAT_100fdb610)) {
    DAT_100fdb610 = 0;
    local_a0 = (undefined8 *)0x0;
    puStack_98 = (undefined8 *)0x0;
    local_90 = 0;
    FUN_100055b6c(&local_a0,_DAT_100fdb580,_DAT_100fdb588,
                  (_DAT_100fdb588 - _DAT_100fdb580 >> 4) * 0x6db6db6db6db6db7);
    uStack_80 = (undefined6)DAT_100fdb5a0;
    local_88 = DAT_100fdb598;
    uStack_72 = CONCAT17(DAT_100fdb5b5,ram0x000100fdb5ae);
    uStack_7a = DAT_100fdb5a0._6_2_;
    uStack_78 = (undefined6)DAT_100fdb5a8;
    FUN_100050d44();
    puVar16 = local_a0;
    lVar11 = _DAT_100fdb580;
    if ((uStack_72._7_1_ == DAT_100fdb5b5) &&
       ((long)puStack_98 - (long)local_a0 == _DAT_100fdb588 - _DAT_100fdb580)) {
      if (puStack_98 != local_a0) {
        lVar14 = 0;
        lVar15 = ((long)puStack_98 - (long)local_a0 >> 4) * 0x6db6db6db6db6db7;
        do {
          lVar1 = lVar11 + lVar14;
          if (*(int *)((long)puVar16 + lVar14 + 4) != *(int *)(lVar1 + 4)) goto LAB_10005274c;
          bVar5 = *(byte *)((long)puVar16 + lVar14 + 0x27);
          sVar2 = *(size_t *)((long)puVar16 + lVar14 + 0x18);
          if (-1 < (char)bVar5) {
            sVar2 = (ulong)bVar5;
          }
          bVar6 = *(byte *)(lVar1 + 0x27);
          sVar3 = *(size_t *)(lVar1 + 0x18);
          if (-1 < (char)bVar6) {
            sVar3 = (ulong)bVar6;
          }
          if (sVar2 != sVar3) goto LAB_10005274c;
          lVar1 = lVar11 + lVar14;
          puVar12 = (undefined8 *)((long)puVar16 + lVar14 + 0x10);
          puVar4 = (void *)*puVar12;
          if (-1 < (char)bVar5) {
            puVar4 = puVar12;
          }
          puVar12 = *(void **)(lVar1 + 0x10);
          if (-1 < (char)bVar6) {
            puVar12 = (undefined8 *)(lVar1 + 0x10);
          }
          iVar10 = _memcmp(puVar4,puVar12,sVar2);
          if (iVar10 != 0) goto LAB_10005274c;
          bVar5 = *(byte *)((long)puVar16 + lVar14 + 0x57);
          sVar2 = *(size_t *)((long)puVar16 + lVar14 + 0x48);
          if (-1 < (char)bVar5) {
            sVar2 = (ulong)bVar5;
          }
          bVar6 = *(byte *)(lVar1 + 0x57);
          sVar3 = *(size_t *)(lVar1 + 0x48);
          if (-1 < (char)bVar6) {
            sVar3 = (ulong)bVar6;
          }
          if (sVar2 != sVar3) goto LAB_10005274c;
          puVar12 = (undefined8 *)((long)puVar16 + lVar14 + 0x40);
          puVar4 = (void *)*puVar12;
          if (-1 < (char)bVar5) {
            puVar4 = puVar12;
          }
          puVar13 = (undefined8 *)(lVar11 + lVar14 + 0x40);
          puVar12 = (void *)*puVar13;
          if (-1 < (char)bVar6) {
            puVar12 = puVar13;
          }
          iVar10 = _memcmp(puVar4,puVar12,sVar2);
          if (iVar10 != 0) goto LAB_10005274c;
          lVar14 = lVar14 + 0x70;
          lVar15 = lVar15 + -1;
        } while (lVar15 != 0);
      }
    }
    else {
LAB_10005274c:
      RefreshPersonalLootUI(false);
    }
    local_68 = (undefined1 *)&local_a0;
    FUN_10005511c(&local_68);
  }
  if ((DAT_100fdb5f0 != 0) && (DAT_100fdb608 = DAT_100fdb608 + param_1, 10000 < DAT_100fdb608)) {
    DAT_100fdb5f0 = 0;
  }
  if (0 < param_1) {
    FUN_100055c74(&DAT_100fdb488,param_1);
    FUN_100055c74(&DAT_100fdb4a0,param_1);
  }
  if ((DAT_100fdb5f9 == '\x01') && (DAT_100fdb5fc = DAT_100fdb5fc + param_1, 10000 < DAT_100fdb5fc))
  {
    if ((DAT_100fdb560 & 1) == 0) {
      DAT_100fdb560 = 1;
      local_a0 = &DAT_100fdb570;
      FUN_10000b79c(&local_a0,DAT_100fdb570);
      DAT_100fdb570 = 0;
      DAT_100fdb568 = &DAT_100fdb570;
      DAT_100fdb578 = 0;
      DAT_100fdb5fc = 0;
      CGameSession::SendPersonalLoot(*(CGameSession **)PTR_s_instance_100f7da70,'\0',0,0,0,0,0);
    }
    else {
      DAT_100fdb5f9 = '\0';
    }
  }
  if ((DAT_100fdb5e8 != 0) && (DAT_100fdb60c = DAT_100fdb60c + param_1, 10000 < DAT_100fdb60c)) {
    DAT_100fdb5e8 = 0;
    DAT_100f83940 = 0xffffffff;
    Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,
                     "Personal loot request timed out. Please interact again.",false,true,0,false);
  }
  if ((DAT_100fdb5fa == '\x01') && (DAT_100fdb600 = DAT_100fdb600 + param_1, 10000 < DAT_100fdb600))
  {
    DAT_100fdb5fa = '\0';
    RefreshPersonalLootUI(false);
  }
  puVar8 = PTR_s_instance_100f7daa0;
  puVar7 = PTR_s_instance_100f7da70;
  puVar16 = DAT_100fdb548;
  if (DAT_100fdb548 != &DAT_100fdb550) {
    do {
      if (0 < param_1) {
        iVar10 = *(int *)((long)puVar16 + 0x104) - param_1;
        if (iVar10 == 0 || *(int *)((long)puVar16 + 0x104) < param_1) {
          iVar10 = 0;
        }
        *(int *)((long)puVar16 + 0x104) = iVar10;
      }
      lVar11 = ObjectServer::GetUnit(*(ObjectServer **)puVar8,puVar16[4]);
      if ((lVar11 != 0) && (((**(uint **)(lVar11 + 0x18) ^ 0xffffffff) & 0x40a) == 0)) {
        if (((*(byte *)((long)puVar16 + 0x4d) & 1) == 0) &&
           ((*(byte *)((long)puVar16 + 0x4e) & 1) == 0)) {
          puVar16[0x22] = 0;
        }
        else if ((*(int *)((long)puVar16 + 0x114) < 3) &&
                (iVar10 = *(int *)(puVar16 + 0x22), *(int *)(puVar16 + 0x22) = iVar10 + param_1,
                15000 < iVar10 + param_1)) {
          *(undefined4 *)(puVar16 + 0x22) = 0;
          *(int *)((long)puVar16 + 0x114) = *(int *)((long)puVar16 + 0x114) + 1;
          *(undefined1 *)((long)puVar16 + 0x4e) = 1;
          CGameSession::SendPersonalLoot
                    (*(CGameSession **)puVar7,'\x01',puVar16[4],puVar16[6],0,0,0);
          if (puVar16[4] == DAT_100fdb5d8) {
            RefreshPersonalLootUI(false);
          }
        }
      }
      puVar4 = (undefined8 *)puVar16[1];
      if ((undefined8 *)puVar16[1] == (undefined8 *)0x0) {
        do {
          puVar12 = (undefined8 *)puVar16[2];
          bVar9 = puVar16 != (undefined8 *)*puVar12;
          puVar16 = puVar12;
        } while (bVar9);
      }
      else {
        do {
          puVar12 = puVar4;
          puVar4 = (undefined8 *)*puVar12;
        } while ((undefined8 *)*puVar12 != (undefined8 *)0x0);
      }
      puVar16 = puVar12;
    } while (puVar12 != &DAT_100fdb550);
  }
  return;
}

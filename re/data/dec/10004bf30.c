// ==== SendBuyItem @ 10004bf30 ====

/* WARNING: Removing unreachable block (ram,0x00010004c0a8) */
/* WARNING: Removing unreachable block (ram,0x00010004c0f8) */
/* WARNING: Removing unreachable block (ram,0x00010004c148) */
/* WARNING: Removing unreachable block (ram,0x00010004c198) */
/* WARNING: Removing unreachable block (ram,0x00010004c1ec) */
/* WARNING: Removing unreachable block (ram,0x00010004c240) */
/* WARNING: Removing unreachable block (ram,0x00010004c290) */
/* WARNING: Removing unreachable block (ram,0x00010004c2e0) */
/* WARNING: Removing unreachable block (ram,0x00010004c330) */
/* CGameSession::SendBuyItem(unsigned long long, unsigned int, unsigned int, unsigned int, unsigned
   int, Item const*) */

void __thiscall
CGameSession::SendBuyItem
          (CGameSession *this,ulonglong param_1,uint param_2,uint param_3,uint param_4,uint param_5,
          Item *param_6)

{
  uint *puVar1;
  int iVar2;
  long lVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  long lVar7;
  uint *puVar8;
  uint *puVar9;
  undefined **local_1a8;
  undefined8 local_1a0;
  ulonglong *local_198;
  undefined8 local_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined2 local_178;
  ulonglong local_174;
  uint local_16c;
  uint uStack_168;
  uint uStack_164;
  uint uStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  uint uStack_154;
  uint uStack_150;
  uint uStack_14c;
  uint uStack_148;
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (DAT_100fdb538 == '\x01') {
    if (DAT_100fdb510 == 0) {
      if (DAT_100fdb528 != DAT_100fdb520) {
        lVar7 = 0;
        uVar6 = 0;
        lVar3 = DAT_100fdb528;
        lVar4 = DAT_100fdb520;
        puVar8 = (uint *)0x0;
        do {
          puVar1 = (uint *)(lVar4 + lVar7);
          puVar9 = puVar8;
          if ((((*puVar1 == param_2) && (puVar1[1] == param_3)) &&
              (*(uint *)(lVar4 + lVar7 + 8) == param_4 && (param_5 == 1 && param_6 != (Item *)0x0)))
             && (iVar2 = FUN_10004c520(puVar1,param_6 + 0xc4), lVar3 = DAT_100fdb528,
                lVar4 = DAT_100fdb520, puVar9 = puVar1, iVar2 == 0)) {
            puVar9 = puVar8;
          }
          uVar6 = uVar6 + 1;
          lVar7 = lVar7 + 0x30;
          puVar8 = puVar9;
        } while (uVar6 < (ulong)((lVar3 - lVar4 >> 4) * -0x5555555555555555));
        param_1 = DAT_100fdb540;
        if (puVar9 != (uint *)0x0) goto LAB_10004c048;
      }
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
        RefreshNickShopQuote(this);
        return;
      }
      goto LAB_10004c504;
    }
  }
  else {
    puVar9 = (uint *)0x0;
LAB_10004c048:
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    uStack_180 = 0x18;
    local_188 = 0x18;
    if (puVar9 != (uint *)0x0) {
      uStack_154 = puVar9[3];
      uStack_150 = puVar9[4];
      uStack_14c = puVar9[5];
      uStack_148 = puVar9[8];
      uStack_158 = 3;
      uStack_15c = 0x4e4b5031;
      uStack_180 = 0x30;
      local_188 = 0x30;
    }
    local_178 = 0x325;
    local_190 = 0;
    local_1a0 = 0x100;
    local_1a8 = &PTR_FUN_100e709f8;
    uVar6 = 0;
    if (DAT_100fdb4c8 != DAT_100fdb4c0) {
      uVar6 = (DAT_100fdb4c8 - DAT_100fdb4c0) * 0x80 - 1;
    }
    uVar5 = DAT_100fdb4e0 + DAT_100fdb4d8;
    local_198 = &local_174;
    local_174 = param_1;
    local_16c = param_2;
    uStack_168 = param_3;
    uStack_164 = param_4;
    uStack_160 = param_5;
    if (uVar6 == uVar5) {
      FUN_100056488(&DAT_100fdb4b8);
      uVar5 = DAT_100fdb4d8 + DAT_100fdb4e0;
    }
    lVar7 = DAT_100fdb4f0;
    uVar6 = 0;
    if (DAT_100fdb4f8 != DAT_100fdb4f0) {
      uVar6 = (DAT_100fdb4f8 - DAT_100fdb4f0) * 0x200 - 1;
    }
    *(uint *)(*(long *)(DAT_100fdb4c0 + (uVar5 >> 10) * 8) + (uVar5 & 0x3ff) * 4) = param_4;
    DAT_100fdb4e0 = DAT_100fdb4e0 + 1;
    uVar5 = DAT_100fdb510 + DAT_100fdb508;
    if (uVar6 == uVar5) {
      FUN_100056780(&DAT_100fdb4e8);
      uVar5 = DAT_100fdb508 + DAT_100fdb510;
      lVar7 = DAT_100fdb4f0;
    }
    *(bool *)(*(long *)(lVar7 + (uVar5 >> 0xc) * 8) + (uVar5 & 0xfff)) = puVar9 != (uint *)0x0;
    DAT_100fdb510 = DAT_100fdb510 + 1;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_1a8);
    local_1a8 = &PTR_FUN_100e709f8;
    if ((local_198 != (ulonglong *)0x0) && (local_198 != &local_174)) {
      operator_delete__(local_198);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
LAB_10004c504:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== HandleBlackMarketBid @ 10002acd0 ====

/* CGameSession::HandleBlackMarketBid(INetPacket&) */

void __thiscall CGameSession::HandleBlackMarketBid(CGameSession *this,INetPacket *param_1)

{
  byte bVar1;
  char cVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar6;
  long lVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  ulong uVar11;
  DlgBlackMarket *this_00;
  char acStack_b8 [128];
  long local_38;
  
  puVar3 = PTR_s_instance_100f7db78;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar9 = *(ulong *)(param_1 + 0x18);
  uVar11 = uVar9 + 1;
  uVar8 = *(ulong *)(param_1 + 0x28);
  if (uVar11 <= uVar8) {
    bVar1 = *(byte *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar11;
    if ((bVar1 & 1) != 0) {
      iVar4 = CBlackMarketData::LoadFromPacketBidSuccess(*(INetPacket **)PTR_s_instance_100f7db30);
      lVar7 = *(long *)puVar3;
      if (((lVar7 != 0) &&
          (this_00 = *(DlgBlackMarket **)(lVar7 + 0x5d8), this_00 != (DlgBlackMarket *)0x0)) &&
         (iVar5 = (**(code **)(*(long *)this_00 + 0xa0))(this_00), iVar5 != 0)) {
        DlgBlackMarket::SetNeedRefresh(this_00,true);
      }
      iVar5 = 0x801;
      if (iVar4 != 0) {
        iVar5 = 0x802;
      }
      goto LAB_10002ae18;
    }
    uVar10 = uVar9 + 2;
    uVar9 = uVar11;
    uVar11 = uVar10;
  }
  uVar10 = uVar11;
  if (uVar11 <= uVar8) {
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar10 = uVar11 + 1;
    uVar9 = uVar11;
  }
  iVar4 = 0x20dd;
  uVar11 = uVar10;
  if (uVar10 <= uVar8) {
    cVar2 = *(char *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar10;
    iVar4 = 0x20db;
    uVar11 = uVar10 + 1;
    uVar9 = uVar10;
    if (cVar2 != '\0') {
      iVar4 = 0x20dd;
    }
  }
  if (uVar11 <= uVar8) {
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar9 = uVar11;
    uVar11 = uVar11 + 1;
  }
  iVar5 = 0x823;
  if ((uVar11 <= uVar8) &&
     (cVar2 = *(char *)(*(long *)(param_1 + 0x10) + uVar9), *(ulong *)(param_1 + 0x18) = uVar11,
     cVar2 != '\x02')) {
    iVar5 = iVar4;
  }
LAB_10002ae18:
  uVar6 = CStringManager::GetString(iVar5);
  _snprintf(acStack_b8,0x80,"%s");
  lVar7 = *(long *)(*(long *)puVar3 + 0x3d0);
  if (lVar7 != 0) {
    DlgMsgBox::ShowMsg(lVar7,acStack_b8,0,10,2,1,0,1,
                       CONCAT62((uint6)((ulong)uVar6 >> 0x10) & 0xffffffffff00,1),"","",0,0x10,
                       DAT_100fdade0,DAT_100fdade0,0);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

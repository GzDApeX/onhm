// ==== HandlePlayerTradeStatus @ 100071c3c ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandlePlayerTradeStatus(INetPacket&) */

void __thiscall CGameSession::HandlePlayerTradeStatus(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  PlayerTradeTargetData *this_00;
  byte bVar2;
  int iVar3;
  undefined8 uVar4;
  char *pcVar5;
  undefined1 uVar6;
  long lVar7;
  long lVar8;
  ulong uVar9;
  ulong uVar10;
  long in_x12;
  DlgTrade *this_01;
  ulonglong unaff_x20;
  
  lVar7 = *(long *)(this + 0x5c0);
  if (lVar7 == 0) {
    return;
  }
  uVar9 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar9 + 8;
  uVar10 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar10) {
    in_x12 = *(long *)(param_1 + 0x10);
    unaff_x20 = *(ulonglong *)(in_x12 + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar9 = uVar1;
  }
  iVar3 = (int)in_x12;
  uVar1 = uVar9 + 4;
  if (uVar1 <= uVar10) {
    iVar3 = *(int *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar9 = uVar1;
  }
  lVar8 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if (lVar8 == 0) {
    return;
  }
  if (*(char *)(lVar8 + 0x7fc) != '\x01') {
    return;
  }
  this_01 = *(DlgTrade **)(lVar8 + 0x440);
  if (this_01 == (DlgTrade *)0x0) {
    return;
  }
  this_00 = (PlayerTradeTargetData *)(lVar7 + 0x8998);
  if (3 < iVar3) {
    if (iVar3 < 6) {
      if (iVar3 == 4) {
        if ((uVar10 < uVar9 + 1) ||
           (bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + uVar9),
           *(ulong *)(param_1 + 0x18) = uVar9 + 1, (bVar2 & 1) != 0)) {
          uVar6 = 1;
        }
        else {
          uVar6 = 0;
          *(undefined1 *)(lVar7 + 0x8990) = 0;
        }
        *(undefined1 *)(lVar7 + 0x89d8) = uVar6;
        DlgTrade::UpdateItem(this_01);
        return;
      }
      if (iVar3 != 5) {
        return;
      }
      *(undefined8 *)(lVar7 + 0x8920) = 0;
      *(undefined4 *)(lVar7 + 0x8928) = 0;
      *(undefined1 *)(lVar7 + 0x8990) = 0;
      *(undefined8 *)(lVar7 + 0x892c) = 0xffffffffffffffff;
      *(undefined8 *)(lVar7 + 0x8934) = 0xffffffffffffffff;
      *(undefined8 *)(lVar7 + 0x893c) = 0xffffffffffffffff;
      *(undefined8 *)(lVar7 + 0x8950) = 0;
      *(undefined8 *)(lVar7 + 0x8948) = 0;
      *(undefined8 *)(lVar7 + 0x8960) = 0;
      *(undefined8 *)(lVar7 + 0x8958) = 0;
      *(undefined8 *)(lVar7 + 0x8970) = 0;
      *(undefined8 *)(lVar7 + 0x8968) = 0;
      *(undefined8 *)(lVar7 + 0x8980) = 0;
      *(undefined8 *)(lVar7 + 0x8978) = 0;
      *(undefined8 *)(lVar7 + 0x8988) = 0;
      PlayerTradeTargetData::Reset(this_00);
      (**(code **)(*(long *)this_01 + 0x88))(this_01,0,1);
      iVar3 = 0x410;
    }
    else {
      if (iVar3 != 6) {
        if (iVar3 != 7) {
          return;
        }
        *(undefined8 *)(lVar7 + 0x8920) = 0;
        *(undefined4 *)(lVar7 + 0x8928) = 0;
        *(undefined1 *)(lVar7 + 0x8990) = 0;
        *(undefined8 *)(lVar7 + 0x892c) = 0xffffffffffffffff;
        *(undefined8 *)(lVar7 + 0x8934) = 0xffffffffffffffff;
        *(undefined8 *)(lVar7 + 0x893c) = 0xffffffffffffffff;
        *(undefined8 *)(lVar7 + 0x8950) = 0;
        *(undefined8 *)(lVar7 + 0x8948) = 0;
        *(undefined8 *)(lVar7 + 0x8960) = 0;
        *(undefined8 *)(lVar7 + 0x8958) = 0;
        *(undefined8 *)(lVar7 + 0x8970) = 0;
        *(undefined8 *)(lVar7 + 0x8968) = 0;
        *(undefined8 *)(lVar7 + 0x8980) = 0;
        *(undefined8 *)(lVar7 + 0x8978) = 0;
        *(undefined8 *)(lVar7 + 0x8988) = 0;
        PlayerTradeTargetData::Reset(this_00);
        (**(code **)(*(long *)this_01 + 0x88))(this_01,0,1);
        uVar4 = CStringManager::GetString(0x412);
        Hero::ReportError(uVar4,ram0x000100fdc4f8,0,0);
        return;
      }
      if (uVar9 + 4 <= uVar10) {
        *(ulong *)(param_1 + 0x18) = uVar9 + 4;
      }
      *(undefined8 *)(lVar7 + 0x8920) = 0;
      *(undefined4 *)(lVar7 + 0x8928) = 0;
      *(undefined1 *)(lVar7 + 0x8990) = 0;
      *(undefined8 *)(lVar7 + 0x892c) = 0xffffffffffffffff;
      *(undefined8 *)(lVar7 + 0x8934) = 0xffffffffffffffff;
      *(undefined8 *)(lVar7 + 0x893c) = 0xffffffffffffffff;
      *(undefined8 *)(lVar7 + 0x8950) = 0;
      *(undefined8 *)(lVar7 + 0x8948) = 0;
      *(undefined8 *)(lVar7 + 0x8960) = 0;
      *(undefined8 *)(lVar7 + 0x8958) = 0;
      *(undefined8 *)(lVar7 + 0x8970) = 0;
      *(undefined8 *)(lVar7 + 0x8968) = 0;
      *(undefined8 *)(lVar7 + 0x8980) = 0;
      *(undefined8 *)(lVar7 + 0x8978) = 0;
      *(undefined8 *)(lVar7 + 0x8988) = 0;
      PlayerTradeTargetData::Reset(this_00);
      (**(code **)(*(long *)this_01 + 0x88))(this_01,0,1);
      iVar3 = 0x411;
    }
LAB_100071ebc:
    pcVar5 = (char *)CStringManager::GetString(iVar3);
    Hero::ReportError(pcVar5,0);
    return;
  }
  if (iVar3 == 1) {
    iVar3 = DlgChatControl::IsPlayerMaskOff(unaff_x20);
    if (iVar3 != 0) {
      SendPlayerTradeRefuse(this,unaff_x20);
      return;
    }
    DlgTrade::TradeRequest(this_01,unaff_x20);
    return;
  }
  if (iVar3 != 2) {
    if (iVar3 != 3) {
      return;
    }
    iVar3 = 0x40f;
    goto LAB_100071ebc;
  }
  if (*(ulonglong *)(lVar7 + 0x8920) == unaff_x20) {
    if (*(ulonglong *)this_00 == unaff_x20) goto LAB_100071f4c;
  }
  else {
    *(undefined4 *)(lVar7 + 0x8928) = 0;
    *(undefined1 *)(lVar7 + 0x8990) = 0;
    *(undefined8 *)(lVar7 + 0x892c) = 0xffffffffffffffff;
    *(undefined8 *)(lVar7 + 0x8934) = 0xffffffffffffffff;
    *(undefined8 *)(lVar7 + 0x893c) = 0xffffffffffffffff;
    *(undefined8 *)(lVar7 + 0x8950) = 0;
    *(undefined8 *)(lVar7 + 0x8948) = 0;
    *(undefined8 *)(lVar7 + 0x8960) = 0;
    *(undefined8 *)(lVar7 + 0x8958) = 0;
    *(undefined8 *)(lVar7 + 0x8970) = 0;
    *(undefined8 *)(lVar7 + 0x8968) = 0;
    *(undefined8 *)(lVar7 + 0x8980) = 0;
    *(undefined8 *)(lVar7 + 0x8978) = 0;
    *(undefined8 *)(lVar7 + 0x8988) = 0;
    *(ulonglong *)(lVar7 + 0x8920) = unaff_x20;
  }
  PlayerTradeTargetData::Reset(this_00);
  *(ulonglong *)this_00 = unaff_x20;
LAB_100071f4c:
                    /* WARNING: Could not recover jumptable at 0x000100071f6c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this_01 + 0x88))(this_01,1,1);
  return;
}

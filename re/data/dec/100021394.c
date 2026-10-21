// ==== HandleSNSShareEvent @ 100021394 ====

/* CGameSession::HandleSNSShareEvent(INetPacket&) */

void __thiscall CGameSession::HandleSNSShareEvent(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  ulong uVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  
  lVar4 = *(long *)(param_1 + 0x18);
  uVar1 = lVar4 + 4;
  uVar3 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar3) {
    iVar2 = *(int *)(*(long *)(param_1 + 0x10) + lVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (iVar2 < 4) {
      if (iVar2 == 1) {
        DlgDailyBonus::s_bHas7DayLoginShareEvent = 1;
        return;
      }
      if (iVar2 == 3) {
        uVar1 = lVar4 + 8;
        uVar5 = lVar4 + 0xc;
        if (uVar3 < uVar1) {
          uVar5 = uVar1;
        }
        uVar6 = uVar5 + 4;
        if (uVar3 < uVar5) {
          uVar6 = uVar5;
        }
        if ((uVar1 <= uVar3) || (uVar5 <= uVar3 || uVar6 <= uVar3)) goto LAB_10002145c;
      }
    }
    else if (iVar2 == 4) {
      uVar1 = lVar4 + 8;
      uVar5 = lVar4 + 0xc;
      if (uVar3 < uVar1) {
        uVar5 = uVar1;
      }
      uVar6 = uVar5 + 4;
      if (uVar3 < uVar5) {
        uVar6 = uVar5;
      }
      if ((uVar1 <= uVar3 || uVar5 <= uVar3) || uVar6 <= uVar3) {
LAB_10002145c:
        if (uVar3 < uVar5) {
          uVar5 = lVar4 + 8;
        }
        if (uVar3 < uVar6) {
          uVar6 = uVar5;
        }
        *(ulong *)(param_1 + 0x18) = uVar6;
        return;
      }
    }
    else if (iVar2 == 5) {
      if (lVar4 + 8U <= uVar3) {
        *(ulong *)(param_1 + 0x18) = lVar4 + 8U;
        return;
      }
    }
    else if (iVar2 == 6) {
      if (uVar3 < lVar4 + 8U) {
        CStoreLotto::s_LottoItemIdForSNS = 0;
      }
      else {
        CStoreLotto::s_LottoItemIdForSNS = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar1);
        *(ulong *)(param_1 + 0x18) = lVar4 + 8U;
      }
      return;
    }
  }
  return;
}

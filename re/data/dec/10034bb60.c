// ==== LoadSelfInfoFromPacket @ 10034bb60 ====

/* CLeaderBoard::LoadSelfInfoFromPacket(INetPacket&) */

void __thiscall CLeaderBoard::LoadSelfInfoFromPacket(CLeaderBoard *this,INetPacket *param_1)

{
  CLeaderBoard *pCVar1;
  CLeaderBoard *pCVar2;
  ulong uVar3;
  ulong uVar4;
  undefined4 unaff_w21;
  ushort uVar5;
  CLeaderBoard *pCVar6;
  CLeaderBoard *pCVar7;
  
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar3 + 2;
  if (*(ulong *)(param_1 + 0x28) < uVar4) {
    uVar5 = 0;
    uVar4 = uVar3;
  }
  else {
    uVar5 = *(ushort *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar4;
  }
  if (uVar4 + 4 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w21 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar4 + 4;
  }
  pCVar6 = this + 0xa0;
  pCVar1 = *(CLeaderBoard **)pCVar6;
  pCVar7 = pCVar6;
  if (*(CLeaderBoard **)pCVar6 != (CLeaderBoard *)0x0) {
    do {
      while (pCVar2 = pCVar1, pCVar6 = pCVar2, uVar5 < *(ushort *)(pCVar2 + 0x1c)) {
        pCVar1 = *(CLeaderBoard **)pCVar2;
        pCVar7 = pCVar2;
        if (*(CLeaderBoard **)pCVar2 == (CLeaderBoard *)0x0) goto LAB_10034bc00;
      }
      if (uVar5 <= *(ushort *)(pCVar2 + 0x1c)) goto LAB_10034bc4c;
      pCVar1 = *(CLeaderBoard **)(pCVar2 + 8);
    } while (*(CLeaderBoard **)(pCVar2 + 8) != (CLeaderBoard *)0x0);
    pCVar7 = pCVar2 + 8;
  }
LAB_10034bc00:
  pCVar2 = operator_new(0x28);
  *(ushort *)(pCVar2 + 0x1c) = uVar5;
  *(undefined4 *)(pCVar2 + 0x20) = 0;
  *(undefined8 *)pCVar2 = 0;
  *(undefined8 *)(pCVar2 + 8) = 0;
  *(CLeaderBoard **)(pCVar2 + 0x10) = pCVar6;
  *(CLeaderBoard **)pCVar7 = pCVar2;
  if (**(long **)(this + 0x98) != 0) {
    *(long *)(this + 0x98) = **(long **)(this + 0x98);
  }
  FUN_10000b484(*(undefined8 *)(this + 0xa0),pCVar2);
  *(long *)(this + 0xa8) = *(long *)(this + 0xa8) + 1;
LAB_10034bc4c:
  *(undefined4 *)(pCVar2 + 0x20) = unaff_w21;
  return;
}

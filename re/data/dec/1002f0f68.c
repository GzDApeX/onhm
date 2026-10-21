// ==== LoadCompleteDunFromPacket @ 1002f0f68 ====

/* CDailyDungeon::LoadCompleteDunFromPacket(INetPacket&) */

void __thiscall CDailyDungeon::LoadCompleteDunFromPacket(CDailyDungeon *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  CDailyDungeon *pCVar3;
  ulong uVar4;
  ulong uVar5;
  CDailyDungeon *pCVar6;
  uint unaff_w24;
  CDailyDungeon *pCVar7;
  CDailyDungeon *pCVar8;
  
  uVar4 = *(ulong *)(param_1 + 0x28);
  uVar5 = *(ulong *)(param_1 + 0x18);
  if (uVar4 != uVar5) {
    do {
      uVar1 = uVar5 + 4;
      if (uVar1 <= uVar4) {
        unaff_w24 = *(uint *)(*(long *)(param_1 + 0x10) + uVar5);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar2 = uVar5 + 8;
        uVar5 = uVar1;
        uVar1 = uVar2;
      }
      if (uVar1 <= uVar4) {
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar5 = uVar1;
      }
      pCVar6 = *(CDailyDungeon **)(this + 0x18);
      pCVar7 = this + 0x18;
      while (pCVar8 = pCVar7, pCVar6 != (CDailyDungeon *)0x0) {
        while (pCVar3 = pCVar6, pCVar7 = pCVar3, *(uint *)(pCVar3 + 0x1c) <= unaff_w24) {
          if (unaff_w24 <= *(uint *)(pCVar3 + 0x1c)) goto LAB_1002f0fc8;
          pCVar6 = *(CDailyDungeon **)(pCVar3 + 8);
          if (*(CDailyDungeon **)(pCVar3 + 8) == (CDailyDungeon *)0x0) {
            pCVar8 = pCVar3 + 8;
            goto LAB_1002f105c;
          }
        }
        pCVar6 = *(CDailyDungeon **)pCVar3;
      }
LAB_1002f105c:
      pCVar3 = operator_new(0x28);
      *(uint *)(pCVar3 + 0x1c) = unaff_w24;
      *(undefined4 *)(pCVar3 + 0x20) = 0;
      *(undefined8 *)pCVar3 = 0;
      *(undefined8 *)(pCVar3 + 8) = 0;
      *(CDailyDungeon **)(pCVar3 + 0x10) = pCVar7;
      *(CDailyDungeon **)pCVar8 = pCVar3;
      if (**(long **)(this + 0x10) != 0) {
        *(long *)(this + 0x10) = **(long **)(this + 0x10);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x18),pCVar3);
      *(long *)(this + 0x20) = *(long *)(this + 0x20) + 1;
      uVar4 = *(ulong *)(param_1 + 0x28);
      uVar5 = *(ulong *)(param_1 + 0x18);
LAB_1002f0fc8:
      *(undefined4 *)(pCVar3 + 0x20) = 1;
    } while (uVar4 != uVar5);
  }
  return;
}

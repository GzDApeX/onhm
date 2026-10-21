// ==== LoadPVPResultFromNetpack @ 1001754f8 ====

/* CArena::LoadPVPResultFromNetpack(INetPacket&) */

void __thiscall CArena::LoadPVPResultFromNetpack(CArena *this,INetPacket *param_1)

{
  CArena CVar1;
  undefined4 uVar2;
  long lVar3;
  ulong uVar4;
  long lVar5;
  CArena *pCVar6;
  ulong uVar7;
  
  this[0x2d0] = (CArena)0x0;
  lVar3 = *(long *)(param_1 + 0x18);
  uVar7 = lVar3 + 4;
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar7 <= uVar4) {
    *(undefined4 *)(this + 0x2c8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar3);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar3 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_1 + 0x28);
    uVar7 = lVar5 + 8;
  }
  if (uVar7 <= uVar4) {
    *(undefined4 *)(this + 0x2cc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar3);
    lVar3 = *(long *)(param_1 + 0x18) + 4;
    *(long *)(param_1 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_1 + 0x28);
  }
  if (lVar3 + 1U <= uVar4) {
    CVar1 = *(CArena *)(*(long *)(param_1 + 0x10) + lVar3);
    this[0x2d0] = CVar1;
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 1;
    if (CVar1 != (CArena)0x0) {
      uVar7 = 0;
      pCVar6 = this + 0x2d8;
      do {
        FUN_100176228(pCVar6,param_1);
        uVar7 = uVar7 + 1;
        pCVar6 = pCVar6 + 0x28;
      } while (uVar7 < (byte)this[0x2d0]);
    }
  }
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar3 != 0) {
    *(undefined4 *)(this + 0x14) = 0;
    CVar1 = this[0x2d0];
    if (CVar1 != (CArena)0x0) {
      uVar7 = 0;
      pCVar6 = this + 0x2d8;
      do {
        if (*(long *)(lVar3 + 8) == *(long *)pCVar6) {
          if (uVar7 < (byte)CVar1 >> 1) {
            return;
          }
          uVar2 = 1;
          goto LAB_100175604;
        }
        uVar7 = uVar7 + 1;
        pCVar6 = pCVar6 + 0x28;
      } while ((byte)CVar1 != uVar7);
    }
  }
  uVar2 = 0xffffffff;
LAB_100175604:
  *(undefined4 *)(this + 0x14) = uVar2;
  return;
}

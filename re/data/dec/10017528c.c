// ==== LoadPVPTeamFromNetpack @ 10017528c ====

/* CArena::LoadPVPTeamFromNetpack(INetPacket&) */

void __thiscall CArena::LoadPVPTeamFromNetpack(CArena *this,INetPacket *param_1)

{
  int iVar1;
  long lVar2;
  CArena *pCVar3;
  
  *(undefined4 *)(this + 0x178) = 0;
  lVar2 = *(long *)(param_1 + 0x18);
  if (lVar2 + 4U <= *(ulong *)(param_1 + 0x28)) {
    iVar1 = *(int *)(*(long *)(param_1 + 0x10) + lVar2);
    *(int *)(this + 0x178) = iVar1;
    lVar2 = *(long *)(param_1 + 0x18) + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    if (0 < iVar1) {
      lVar2 = 0;
      pCVar3 = this + 0x180;
      do {
        FUN_100175374(pCVar3,param_1);
        lVar2 = lVar2 + 1;
        pCVar3 = pCVar3 + 0x28;
      } while (lVar2 < *(int *)(this + 0x178));
      lVar2 = *(long *)(param_1 + 0x18);
    }
  }
  *(undefined4 *)(this + 0x220) = 0;
  if (lVar2 + 4U <= *(ulong *)(param_1 + 0x28)) {
    iVar1 = *(int *)(*(long *)(param_1 + 0x10) + lVar2);
    *(int *)(this + 0x220) = iVar1;
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
    if (0 < iVar1) {
      lVar2 = 0;
      pCVar3 = this + 0x228;
      do {
        FUN_100175374(pCVar3,param_1);
        lVar2 = lVar2 + 1;
        pCVar3 = pCVar3 + 0x28;
      } while (lVar2 < *(int *)(this + 0x220));
    }
  }
  return;
}

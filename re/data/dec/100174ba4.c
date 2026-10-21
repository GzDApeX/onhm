// ==== Update @ 100174ba4 ====

/* CArena::Update(int) */

void __thiscall CArena::Update(CArena *this,int param_1)

{
  int iVar1;
  undefined *puVar2;
  
  puVar2 = PTR_s_instance_100f7db78;
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    if (-1 < *(long *)(this + 0x18)) {
      *(long *)(this + 0x18) = *(long *)(this + 0x18) + (long)param_1;
    }
    if (-1 < *(int *)(this + 0x20)) {
      iVar1 = *(int *)(this + 0x20) + param_1;
      if (29999 < iVar1) {
        iVar1 = -1;
      }
      *(int *)(this + 0x20) = iVar1;
    }
    if (-1 < *(long *)(this + 0x28)) {
      *(long *)(this + 0x28) = *(long *)(this + 0x28) + (long)param_1;
    }
    if ((-1 < *(int *)(this + 0x30)) &&
       (iVar1 = *(int *)(this + 0x30) + param_1, *(int *)(this + 0x30) = iVar1, 29999 < iVar1)) {
      *(undefined4 *)(this + 0x30) = 0xffffffff;
      CGameSession::SendArenaAbort(*(CGameSession **)PTR_s_instance_100f7da70);
      if (*(DlgPVPBattleResult **)(*(long *)puVar2 + 0x468) != (DlgPVPBattleResult *)0x0) {
        DlgPVPBattleResult::Show(*(DlgPVPBattleResult **)(*(long *)puVar2 + 0x468),false);
        return;
      }
    }
  }
  return;
}

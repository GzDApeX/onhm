// ==== HandleTeamMemberQuit @ 100070d94 ====

/* CGameSession::HandleTeamMemberQuit(INetPacket&) */

void __thiscall CGameSession::HandleTeamMemberQuit(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ulonglong unaff_x19;
  IGM *this_00;
  
  uVar1 = *(ulong *)(param_1 + 0x18);
  uVar2 = uVar1 + 8;
  if (uVar2 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar1);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar1 = uVar2;
  }
  if (uVar1 + 1 <= *(ulong *)(param_1 + 0x28)) {
    uVar2 = (ulong)*(byte *)(*(long *)(param_1 + 0x10) + uVar1);
    *(ulong *)(param_1 + 0x18) = uVar1 + 1;
  }
  if (*(Team **)(*(long *)(this + 0x5c0) + 0x8918) != (Team *)0x0) {
    Team::Remove(*(Team **)(*(long *)(this + 0x5c0) + 0x8918),unaff_x19,(bool)((byte)uVar2 & 1));
    this_00 = *(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if ((this_00 != (IGM *)0x0) && (this_00[0x7fc] == (IGM)0x1)) {
      IGM::RemoveMate(this_00,unaff_x19);
      if (*(DlgTopBar **)(this_00 + 0x298) != (DlgTopBar *)0x0) {
        DlgTopBar::UpdateItem(*(DlgTopBar **)(this_00 + 0x298));
        return;
      }
    }
  }
  return;
}

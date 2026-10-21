// ==== HandleArenaInfo @ 10006414c ====

/* CGameSession::HandleArenaInfo(INetPacket&) */

void __thiscall CGameSession::HandleArenaInfo(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  int iVar3;
  long lVar4;
  DlgPVPTopList *this_00;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if ((uVar1 <= *(ulong *)(param_1 + 0x28)) &&
     (iVar3 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
     *(ulong *)(param_1 + 0x18) = uVar1, iVar3 - 4U < 0xfffffffe)) {
    *(undefined2 *)(this + 0x5f0) = 0;
    *(undefined8 *)(this + 0x5fc) = 0;
    *(undefined8 *)(this + 0x5f4) = 0;
  }
  CArena::LoadPVPTeamFromNetpack((CArena *)&IGM::s_arena,param_1);
  puVar2 = PTR_s_instance_100f7db78;
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  if (lVar4 != 0) {
    if (*(DlgPVPSetting **)(lVar4 + 0x478) != (DlgPVPSetting *)0x0) {
      DlgPVPSetting::Show(*(DlgPVPSetting **)(lVar4 + 0x478),false);
      lVar4 = *(long *)puVar2;
    }
    this_00 = *(DlgPVPTopList **)(lVar4 + 0x470);
    if ((this_00 != (DlgPVPTopList *)0x0) &&
       (iVar3 = (**(code **)(*(long *)this_00 + 0xa0))(this_00), iVar3 != 0)) {
      DlgPVPTopList::Show(this_00,false);
      return;
    }
  }
  return;
}

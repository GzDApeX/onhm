// ==== HandleArenaGetPlayerData @ 1000638cc ====

/* CGameSession::HandleArenaGetPlayerData(INetPacket&) */

void __thiscall CGameSession::HandleArenaGetPlayerData(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  int iVar3;
  long lVar4;
  ulong uVar5;
  DlgWatching *this_00;
  DlgPVPBattleResult *this_01;
  long lVar6;
  undefined **local_180;
  undefined8 local_178;
  undefined1 *puStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined2 local_150;
  undefined1 auStack_14c [260];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar4 == 0) {
LAB_1000639e4:
    *(undefined2 *)(this + 0x5f0) = 0;
    *(undefined8 *)(this + 0x5fc) = 0;
    *(undefined8 *)(this + 0x5f4) = 0;
  }
  else {
    uVar5 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar5 + 8;
    if (*(ulong *)(param_1 + 0x28) < uVar1) {
LAB_100063940:
      puVar2 = PTR_s_instance_100f7db78;
      if (*(long *)PTR_s_instance_100f7db78 == 0) {
        if ((uVar5 + 4 <= *(ulong *)(param_1 + 0x28)) &&
           (iVar3 = *(int *)(*(long *)(param_1 + 0x10) + uVar5),
           *(ulong *)(param_1 + 0x18) = uVar5 + 4, iVar3 - 4U < 0xfffffffe)) goto LAB_1000639e4;
      }
      else {
        iVar3 = CArena::LoadPVPModeFromNetpack((CArena *)&IGM::s_arena,param_1);
        if (iVar3 - 4U < 0xfffffffe) {
          *(undefined2 *)(this + 0x5f0) = 0;
          *(undefined8 *)(this + 0x5fc) = 0;
          *(undefined8 *)(this + 0x5f4) = 0;
        }
        if (IGM::s_arena != 4) {
          GS_GamePlay::EnableClientControl
                    (*(char **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58));
        }
        if (*(DlgTeamSetting **)(*(long *)puVar2 + 0x358) == (DlgTeamSetting *)0x0) {
          Hero::ReportError("No TeamSetting instance, can not show arena player data info.",0);
        }
        else {
          DlgTeamSetting::UpdateArenaPlayerDisplay(*(DlgTeamSetting **)(*(long *)puVar2 + 0x358));
        }
        if (*(DlgPVPSetting **)(*(long *)puVar2 + 0x478) == (DlgPVPSetting *)0x0) {
          Hero::ReportError("No PVPSetting instance, can not show arena player data info.",0);
        }
        else {
          DlgPVPSetting::UpdateArenaPlayerDisplay(*(DlgPVPSetting **)(*(long *)puVar2 + 0x478));
        }
        this_01 = *(DlgPVPBattleResult **)(*(long *)puVar2 + 0x468);
        if (((this_01 != (DlgPVPBattleResult *)0x0) && (DAT_100fd75d8 < 0)) &&
           (iVar3 = (**(code **)(*(long *)this_01 + 0xa0))(this_01), iVar3 != 0)) {
          DlgPVPBattleResult::Show(this_01,false);
          local_158 = 0;
          uStack_160 = 0;
          local_168 = 0;
          puStack_170 = (undefined1 *)0x0;
          local_178 = 0;
          local_150 = 0x814;
          INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
          local_180 = &PTR_FUN_100e709f8;
          CClientSession::SendPacket
                    (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_180);
          local_180 = &PTR_FUN_100e709f8;
          if ((puStack_170 != (undefined1 *)0x0) && (puStack_170 != auStack_14c)) {
            operator_delete__(puStack_170);
          }
          INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
        }
      }
    }
    else {
      lVar6 = *(long *)(*(long *)(param_1 + 0x10) + uVar5);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar5 = uVar1;
      if (lVar6 == *(long *)(lVar4 + 8)) goto LAB_100063940;
      this_00 = *(DlgWatching **)(*(long *)PTR_s_instance_100f7db78 + 0x530);
      if ((this_00 != (DlgWatching *)0x0) &&
         (lVar4 = DlgWatching::GetWatchingPlayerGUID(this_00), lVar6 == lVar4)) {
        CArena::LoadPVPModeForWatchPlayer((CArena *)&IGM::s_arena,param_1);
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
          DlgWatching::UpdatePropertyPartArenaPage(this_00);
          return;
        }
        goto LAB_100063b7c;
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
LAB_100063b7c:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

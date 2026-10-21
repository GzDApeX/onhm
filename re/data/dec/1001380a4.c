// ==== HandleAcceptQuest @ 1001380a4 ====

/* Hero::HandleAcceptQuest(INetPacket&) */

void __thiscall Hero::HandleAcceptQuest(Hero *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  int iVar3;
  QuestLog *this_00;
  long *plVar4;
  CTableCache *pCVar5;
  ulong uVar6;
  ulonglong extraout_x1;
  ulonglong uVar7;
  ulong uVar8;
  long lVar9;
  uint uVar10;
  uint uVar11;
  ulong unaff_x25;
  ulong unaff_x26;
  int unaff_w27;
  undefined8 local_1a0;
  undefined1 *local_198;
  undefined8 *local_190;
  long local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined2 local_170;
  undefined8 local_16c [32];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar8 = *(ulong *)(param_1 + 0x18);
  uVar6 = uVar8 + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar6) {
    uVar11 = 0xffffffff;
  }
  else {
    uVar11 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar8 + 8;
    uVar8 = uVar6;
    uVar6 = uVar1;
  }
  if (*(ulong *)(param_1 + 0x28) < uVar6) {
    uVar10 = 0xffffffff;
  }
  else {
    uVar10 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar6;
  }
  lVar9 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x7f0);
  if ((lVar9 != 0) && (uVar11 == *(uint *)(lVar9 + 0xc))) {
    this_00 = operator_new(0x3c0);
    QuestLog::QuestLog(this_00);
    QuestLog::Init(this_00,param_1,this,uVar11,uVar10);
    uVar8 = *(ulong *)(param_1 + 0x18);
    uVar6 = uVar8 + 4;
    if (uVar6 <= *(ulong *)(param_1 + 0x28)) {
      unaff_w27 = *(int *)(*(long *)(param_1 + 0x10) + uVar8);
      *(ulong *)(param_1 + 0x18) = uVar6;
      uVar8 = uVar6;
    }
    uVar7 = extraout_x1;
    if (uVar8 + 8 <= *(ulong *)(param_1 + 0x28)) {
      uVar7 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar8);
      *(ulong *)(param_1 + 0x18) = uVar8 + 8;
    }
    if (((unaff_w27 != 0) &&
        (plVar4 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar7),
        plVar4 != (long *)0x0)) && (*(int *)plVar4[3] != 0x20a)) {
      (**(code **)(*plVar4 + 0x2d0))(plVar4);
      pCVar5 = DatabaseMgr::GetTable<CreatureAnimation>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      local_198 = (undefined1 *)0x0;
      local_190 = (undefined8 *)0x0;
      local_188 = 0;
      local_1a0 = (undefined **)((ulong)local_1a0._4_4_ << 0x20);
      std::string::assign((char *)&local_198);
      local_180 = 0;
      uStack_178 = (ulong)uStack_178._4_4_ << 0x20;
      do {
        uVar8 = *(ulong *)(param_1 + 0x18);
        uVar6 = uVar8 + 4;
        if (uVar6 <= *(ulong *)(param_1 + 0x28)) {
          unaff_x26 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar8);
          *(ulong *)(param_1 + 0x18) = uVar6;
          uVar1 = uVar8 + 8;
          uVar8 = uVar6;
          uVar6 = uVar1;
        }
        if (uVar6 <= *(ulong *)(param_1 + 0x28)) {
          unaff_x25 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar8);
          *(ulong *)(param_1 + 0x18) = uVar6;
        }
        iVar3 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,unaff_x26,&local_1a0);
        if (iVar3 != 0) {
          (**(code **)(*plVar4 + 0x2d8))(plVar4,unaff_x26,unaff_x25,0);
        }
        unaff_w27 = unaff_w27 + -1;
      } while (unaff_w27 != 0);
      if (local_188 < 0) {
        operator_delete(local_198);
      }
    }
    iVar3 = GetQuestLogSlotByEntry(this,*(uint *)(this_00 + 0xc));
    SetRenderQuestState(this,iVar3,true,false,4);
    local_188 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_16c[0] = *(undefined8 *)(this + 8);
    local_1a0 = &PTR_FUN_100e709f8;
    local_198 = &DAT_00000100;
    uStack_178 = 8;
    local_180 = 8;
    local_170 = 0x444;
    local_190 = local_16c;
    CClientSession::SendPacket
              (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_1a0);
    SfxUI::Play2DSfx(0x2f,0,0);
    puVar2 = PTR_s_instance_100f7db78;
    uVar6 = DlgQuestLog::HasTrackedQuest
                      (*(DlgQuestLog **)(*(long *)PTR_s_instance_100f7db78 + 0x300));
    if ((uVar6 & 1) == 0) {
      DlgQuestLog::TrackQuest(*(DlgQuestLog **)(*(long *)puVar2 + 0x300),uVar10);
    }
    local_1a0 = &PTR_FUN_100e709f8;
    if ((local_190 != (undefined8 *)0x0) && (local_190 != local_16c)) {
      operator_delete__(local_190);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

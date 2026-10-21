// ==== HandleCompleteQuest @ 100138458 ====

/* Hero::HandleCompleteQuest(INetPacket&) */

void __thiscall Hero::HandleCompleteQuest(Hero *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  QuestLog *this_00;
  long *plVar4;
  CTableCache *pCVar5;
  ulonglong extraout_x1;
  ulonglong uVar6;
  ulong uVar7;
  uint uVar8;
  DlgQuestLog *this_01;
  ulong unaff_x24;
  ulong unaff_x25;
  int unaff_w26;
  undefined8 local_1a0;
  void *local_198;
  undefined8 *local_190;
  long local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined2 local_170;
  undefined8 local_16c [32];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar8 = 0xffffffff;
  }
  else {
    uVar8 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  this_00 = (QuestLog *)GetQuestLogByEntry(this,uVar8);
  if (this_00 != (QuestLog *)0x0) {
    iVar3 = GetQuestLogSlotByEntry(this,uVar8);
    SetRenderQuestState(this,iVar3,false,true,4);
    QuestLog::Destroy(this_00);
    uVar7 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar7 + 4;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      unaff_w26 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar7 = uVar1;
    }
    uVar6 = extraout_x1;
    if (uVar7 + 8 <= *(ulong *)(param_1 + 0x28)) {
      uVar6 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar7);
      *(ulong *)(param_1 + 0x18) = uVar7 + 8;
    }
    if ((unaff_w26 != 0) &&
       (plVar4 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar6),
       plVar4 != (long *)0x0)) {
      (**(code **)(*plVar4 + 0x2d0))();
      pCVar5 = DatabaseMgr::GetTable<CreatureAnimation>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      local_198 = (void *)0x0;
      local_190 = (undefined8 *)0x0;
      local_188 = 0;
      local_1a0 = (undefined **)((ulong)local_1a0._4_4_ << 0x20);
      std::string::assign((char *)&local_198);
      local_180 = 0;
      uStack_178 = (ulong)uStack_178._4_4_ << 0x20;
      do {
        uVar7 = *(ulong *)(param_1 + 0x18);
        uVar1 = uVar7 + 4;
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          unaff_x25 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar7);
          *(ulong *)(param_1 + 0x18) = uVar1;
          uVar2 = uVar7 + 8;
          uVar7 = uVar1;
          uVar1 = uVar2;
        }
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          unaff_x24 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar7);
          *(ulong *)(param_1 + 0x18) = uVar1;
        }
        iVar3 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,unaff_x25,&local_1a0);
        if (iVar3 != 0) {
          (**(code **)(*plVar4 + 0x2d8))(plVar4,unaff_x25,unaff_x24,0);
        }
        unaff_w26 = unaff_w26 + -1;
      } while (unaff_w26 != 0);
      if (local_188 < 0) {
        operator_delete(local_198);
      }
    }
    local_188 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_16c[0] = *(undefined8 *)(this + 8);
    local_1a0 = &PTR_FUN_100e709f8;
    local_198 = (void *)0x100;
    uStack_178 = 8;
    local_180 = 8;
    local_170 = 0x444;
    local_190 = local_16c;
    CClientSession::SendPacket
              (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_1a0);
    SfxUI::Play2DSfx(0x30,0,0);
    this_01 = *(DlgQuestLog **)(*(long *)PTR_s_instance_100f7db78 + 0x300);
    if (this_01 != (DlgQuestLog *)0x0) {
      DlgQuestLog::CancelTrackQuest(this_01,uVar8);
      DlgQuestLog::ResetQuestLogScroll(this_01);
    }
    TeachMgr::CheckHint(*(TeachMgr **)PTR_s_instance_100f7dbd8,0x39,(LocatableObject *)0x0);
    local_1a0 = &PTR_FUN_100e709f8;
    if ((local_190 != (undefined8 *)0x0) && (local_190 != local_16c)) {
      operator_delete__(local_190);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

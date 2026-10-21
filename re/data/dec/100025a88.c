// ==== HandleQuestDestroyed @ 100025a88 ====

/* CGameSession::HandleQuestDestroyed(INetPacket&) */

void __thiscall CGameSession::HandleQuestDestroyed(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  Hero *this_00;
  QuestLog *this_01;
  uint in_w8;
  ulong uVar3;
  int unaff_w19;
  DlgQuestLog *this_02;
  
  this_00 = *(Hero **)(this + 0x5c0);
  if (this_00 != (Hero *)0x0) {
    uVar3 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar3 + 4;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      in_w8 = *(uint *)(*(long *)(param_1 + 0x10) + uVar3);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar2 = uVar3 + 8;
      uVar3 = uVar1;
      uVar1 = uVar2;
    }
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      unaff_w19 = *(int *)(*(long *)(param_1 + 0x10) + uVar3);
      *(ulong *)(param_1 + 0x18) = uVar1;
    }
    this_01 = (QuestLog *)Hero::GetQuestLogInSlot(this_00,in_w8);
    if (this_01 != (QuestLog *)0x0) {
      QuestLog::Destroy(this_01);
    }
    SfxUI::Play2DSfx(0x31,0,0);
    this_02 = *(DlgQuestLog **)(*(long *)PTR_s_instance_100f7db78 + 0x300);
    if (this_02 != (DlgQuestLog *)0x0) {
      DlgQuestLog::CancelTrackQuest(this_02,unaff_w19);
      DlgQuestLog::ResetQuestLogScroll(this_02);
      return;
    }
  }
  return;
}

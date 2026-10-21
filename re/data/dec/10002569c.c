// ==== HandleRequestCreatureQuestUpdate @ 10002569c ====

/* CGameSession::HandleRequestCreatureQuestUpdate(INetPacket&) */

void __thiscall
CGameSession::HandleRequestCreatureQuestUpdate(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ushort uVar2;
  Hero *this_00;
  QuestLog *this_01;
  uint uVar3;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar3 = 0xffffffff;
  }
  else {
    uVar3 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  this_01 = (QuestLog *)Hero::GetQuestLogByEntry(this_00,uVar3);
  if (this_01 != (QuestLog *)0x0) {
    uVar2 = *(ushort *)(param_1 + 0x30);
    if (uVar2 < 0x44e) {
      if (uVar2 == 0x44c) {
        QuestLog::OnQuestUpdateKill(this_01,param_1);
        return;
      }
      if (uVar2 == 0x44d) {
        QuestLog::OnQuestUpdateLoot(this_01,param_1);
        return;
      }
    }
    else {
      if (uVar2 == 0x44e) {
        QuestLog::OnQuestUpdateTrigger(this_01,param_1);
        return;
      }
      if (uVar2 == 0x44f) {
        QuestLog::OnQuestUpdateCanBeFinish((INetPacket *)this_01);
        return;
      }
    }
  }
  return;
}

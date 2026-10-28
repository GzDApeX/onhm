// ==== OnQuestUpdateTrigger @ 1000f50bc ====

/* QuestLog::OnQuestUpdateTrigger(INetPacket&) */

void __thiscall QuestLog::OnQuestUpdateTrigger(QuestLog *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  ulong uVar3;
  uint in_w11;
  ulong uVar4;
  
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar3 = uVar4 + 4;
  if (uVar3 <= *(ulong *)(param_1 + 0x28)) {
    in_w11 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar3;
    uVar1 = uVar4 + 8;
    uVar4 = uVar3;
    uVar3 = uVar1;
  }
  uVar1 = (ulong)in_w11;
  if (*(ulong *)(param_1 + 0x28) < uVar3) {
    uVar2 = *(uint *)(this + uVar1 * 4 + 0x30);
  }
  else {
    uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(uint *)(this + uVar1 * 4 + 0x30) = uVar2;
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  }
  if (*(uint *)(this + uVar1 * 4 + 0x2d4) <= uVar2) {
    this[uVar1 + 0x2cd] = (QuestLog)0x1;
  }
  Hero::SetRenderQuestState(*(Hero **)this,*(int *)(this + 200),false,false,in_w11);
  return;
}

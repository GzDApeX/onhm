// ==== HandleQuestObjectiveRemove @ 1000257c8 ====

/* CGameSession::HandleQuestObjectiveRemove(INetPacket&) */

void CGameSession::HandleQuestObjectiveRemove(INetPacket *param_1)

{
  ulong uVar1;
  long in_x1;
  ulong in_x8;
  long lVar2;
  
  lVar2 = *(long *)(in_x1 + 0x18);
  uVar1 = lVar2 + 4;
  if (uVar1 <= *(ulong *)(in_x1 + 0x28)) {
    in_x8 = (ulong)*(uint *)(*(long *)(in_x1 + 0x10) + lVar2);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar1 = lVar2 + 8;
  }
  if (uVar1 <= *(ulong *)(in_x1 + 0x28)) {
    *(ulong *)(in_x1 + 0x18) = uVar1;
  }
  if (*(Hero **)(param_1 + 0x5c0) == (Hero *)0x0) {
    return;
  }
  Hero::RemoveQuestObjective(*(Hero **)(param_1 + 0x5c0),in_x8);
  return;
}

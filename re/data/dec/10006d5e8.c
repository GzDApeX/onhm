// ==== HandleSpellLearn @ 10006d5e8 ====

/* CGameSession::HandleSpellLearn(INetPacket&) */

void __thiscall CGameSession::HandleSpellLearn(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long lVar2;
  uint uVar3;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar3 = 0;
  }
  else {
    uVar3 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  Hero::LoadSpellProto(*(Hero **)(this + 0x5c0),uVar3);
  Hero::AddSpell(*(Hero **)(this + 0x5c0),uVar3);
  Hero::ReplaceLowLevelSpell(*(Hero **)(this + 0x5c0),uVar3);
  lVar2 = Hero::GetSpellProto(*(Hero **)(this + 0x5c0),uVar3);
  if ((lVar2 != 0) && (*(int *)(lVar2 + 4) == 0x66)) {
    TeachMgr::CheckHint(*(TeachMgr **)PTR_s_instance_100f7dbd8,0x2a,(LocatableObject *)0x0);
    return;
  }
  return;
}

// ==== HandleSpellForget @ 10006d68c ====

/* CGameSession::HandleSpellForget(INetPacket&) */

void __thiscall CGameSession::HandleSpellForget(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  Hero::RemoveSpell(*(Hero **)(this + 0x5c0),uVar2);
  return;
}

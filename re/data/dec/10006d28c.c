// ==== HandleAuraUpdate @ 10006d28c ====

/* CGameSession::HandleAuraUpdate(INetPacket&) */

void __thiscall CGameSession::HandleAuraUpdate(CGameSession *this,INetPacket *param_1)

{
  long lVar1;
  uint uVar2;
  uint uVar3;
  Hero *this_00;
  
  this_00 = *(Hero **)(this + 0x5c0);
  if (this_00 != (Hero *)0x0) {
    lVar1 = *(long *)(param_1 + 0x18);
    uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + lVar1);
    *(long *)(param_1 + 0x18) = lVar1 + 4;
    uVar3 = *(uint *)(*(long *)(param_1 + 0x10) + lVar1 + 4);
    *(long *)(param_1 + 0x18) = lVar1 + 8;
    Hero::UpdateSpellAuraDuration(this_00,uVar2,uVar3);
    return;
  }
  return;
}

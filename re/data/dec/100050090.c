// ==== HandleItemEnchanceRemove @ 100050090 ====

/* CGameSession::HandleItemEnchanceRemove(INetPacket&) */

void __thiscall CGameSession::HandleItemEnchanceRemove(CGameSession *this,INetPacket *param_1)

{
  long lVar1;
  Item *this_00;
  uint extraout_w8;
  uint uVar2;
  ulong uVar3;
  ulong uVar4;
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar1 != 0) {
    uVar3 = *(ulong *)(param_1 + 0x18);
    uVar4 = uVar3 + 4;
    uVar2 = extraout_w8;
    if (uVar4 <= *(ulong *)(param_1 + 0x28)) {
      uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + uVar3);
      *(ulong *)(param_1 + 0x18) = uVar4;
      uVar3 = uVar4;
    }
    if (uVar3 + 8 <= *(ulong *)(param_1 + 0x28)) {
      uVar4 = *(ulong *)(*(long *)(param_1 + 0x10) + uVar3);
      *(ulong *)(param_1 + 0x18) = uVar3 + 8;
    }
    if (((uVar2 < 0x1d1) &&
        (this_00 = *(Item **)(*(long *)(lVar1 + 0x8900) + (ulong)uVar2 * 8 + 0x70),
        this_00 != (Item *)0x0)) && (*(ulong *)(this_00 + 8) == uVar4)) {
      Item::SetSpellProperty(this_00,0,0);
      return;
    }
  }
  return;
}

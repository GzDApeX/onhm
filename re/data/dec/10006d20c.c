// ==== HandleSpellRemoveCooldown @ 10006d20c ====

/* CGameSession::HandleSpellRemoveCooldown(INetPacket&) */

void __thiscall CGameSession::HandleSpellRemoveCooldown(CGameSession *this,INetPacket *param_1)

{
  long lVar1;
  uint uVar2;
  uint uVar3;
  
  lVar1 = *(long *)(param_1 + 0x18);
  uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + lVar1);
  *(long *)(param_1 + 0x18) = lVar1 + 4;
  uVar3 = *(uint *)(*(long *)(param_1 + 0x10) + lVar1 + 4);
  *(long *)(param_1 + 0x18) = lVar1 + 8;
  CCoolDownMgr::RemoveSpellCoolDown(*(CCoolDownMgr **)PTR_s_instance_100f7da68,uVar2,uVar3);
  return;
}

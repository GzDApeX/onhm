// ==== HandleItemRemoveCooldown @ 10005013c ====

/* CGameSession::HandleItemRemoveCooldown(INetPacket&) */

void __thiscall CGameSession::HandleItemRemoveCooldown(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  
  uVar1 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  CCoolDownMgr::RemoveItemCoolDown(*(CCoolDownMgr **)PTR_s_instance_100f7da68,uVar1);
  return;
}

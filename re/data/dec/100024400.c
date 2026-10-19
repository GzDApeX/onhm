// ==== HandleObjectRemove @ 100024400 ====

/* CGameSession::HandleObjectRemove(INetPacket&) */

void __thiscall CGameSession::HandleObjectRemove(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  ulonglong uVar3;
  uint uVar4;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar3 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    puVar2 = PTR_s_instance_100f7daa0;
    uVar4 = (uint)(uVar3 >> 0x20);
    if (((uVar4 ^ 0xffffffff) & 10) == 0) {
      ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
      ObjectServer::DeleteCreature(*(ObjectServer **)puVar2,uVar3);
      return;
    }
    if (((uVar4 ^ 0xffffffff) & 0x12) == 0) {
      ObjectServer::DeleteStaticObject(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
      return;
    }
    if (uVar4 == 0x802) {
      ObjectServer::DeleteEtherealObject(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
      return;
    }
    if (uVar4 == 4) {
      ItemStorage::RemoveItemByGuid(*(ItemStorage **)(*(long *)(this + 0x5c0) + 0x8900),uVar3);
      DlgItem::s_lockedDestoryingItem = 0xffffffffffffffff;
                    /* WARNING: Could not recover jumptable at 0x0001000244e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(**(long **)(this + 0x5c0) + 0x3b8))();
      return;
    }
  }
  return;
}

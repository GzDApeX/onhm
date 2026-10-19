// ==== HandleObjectLooted @ 10005eb4c ====

/* CGameSession::HandleObjectLooted(INetPacket&) */

void __thiscall CGameSession::HandleObjectLooted(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  StaticObject *this_00;
  ulong uVar2;
  ulong uVar3;
  long lVar4;
  ulonglong unaff_x19;
  byte unaff_w20;
  DlgLoot *this_01;
  
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar2 = uVar3 + 8;
  if (uVar2 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar3 = uVar2;
  }
  if (uVar3 + 1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w20 = *(byte *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar3 + 1;
  }
  this_00 = (StaticObject *)
            ObjectServer::GetStaticObject(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x19);
  if (this_00 != (StaticObject *)0x0) {
    StaticObject::RefreshLootState(this_00,(bool)(unaff_w20 & 1));
    lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if (((lVar4 != 0) && (*(char *)(lVar4 + 0x7fc) == '\x01')) && ((unaff_w20 & 1) == 0)) {
      this_01 = *(DlgLoot **)(lVar4 + 0x2d0);
      uVar2 = LootPrizeRouting::IsPending(unaff_x19);
      if ((((uVar2 & 1) == 0) && (this_01 != (DlgLoot *)0x0)) &&
         ((iVar1 = (**(code **)(*(long *)this_01 + 0xa0))(this_01), iVar1 != 0 &&
          (*(ulonglong *)(this_01 + 0xd8) == unaff_x19)))) {
        DlgLoot::CancelLoot(this_01,false);
        return;
      }
    }
  }
  return;
}

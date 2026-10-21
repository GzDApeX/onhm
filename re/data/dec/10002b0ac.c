// ==== HandleGetItemStorage @ 10002b0ac ====

/* CGameSession::HandleGetItemStorage(INetPacket&) */

CGameSession * __thiscall CGameSession::HandleGetItemStorage(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ItemStorage *this_00;
  CGameSession *pCVar2;
  ulong uVar3;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar3 = *(ulong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    if ((((((uVar3 ^ 0xffffffffffffffff) & 0x20a00000000) == 0) &&
         (uVar3 == *(ulong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88))) &&
        (*(long *)(*(long *)PTR_s_instance_100f7da70 + 0x5c0) != 0)) &&
       (this_00 = *(ItemStorage **)(*(long *)(*(long *)PTR_s_instance_100f7da70 + 0x5c0) + 0x8900),
       this = (CGameSession *)0x0, this_00 != (ItemStorage *)0x0)) {
      pCVar2 = (CGameSession *)ItemStorage::LoadFromCreatePacket(this_00,param_1);
      return pCVar2;
    }
  }
  return this;
}

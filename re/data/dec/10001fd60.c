// ==== HandleCharacterDelete @ 10001fd60 ====

/* CGameSession::HandleCharacterDelete(INetPacket&) */

void __thiscall CGameSession::HandleCharacterDelete(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  byte in_w10;
  ulong uVar4;
  
  if (*(long *)PTR_s_instance_100f7db80 != 0) {
    uVar4 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar4 + 4;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      iVar3 = *(int *)(*(long *)(param_1 + 0x10) + uVar4);
      *(ulong *)(param_1 + 0x18) = uVar1;
      in_w10 = iVar3 == 0x5002;
      uVar2 = uVar4 + 8;
      uVar4 = uVar1;
      uVar1 = uVar2;
    }
    if ((uVar1 <= *(ulong *)(param_1 + 0x28)) &&
       (iVar3 = *(int *)(*(long *)(param_1 + 0x10) + uVar4), *(ulong *)(param_1 + 0x18) = uVar1,
       (in_w10 & 0 < iVar3) == 1)) {
      RefreshCharacterList(this);
      return;
    }
    __canPlay = 1;
  }
  return;
}

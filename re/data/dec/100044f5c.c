// ==== HandleTopUpState @ 100044f5c ====

/* CGameSession::HandleTopUpState(INetPacket&) */

void __thiscall CGameSession::HandleTopUpState(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  void *pvVar2;
  long lVar3;
  ulong uVar4;
  ulong uVar5;
  void *local_58;
  undefined8 uStack_50;
  long local_48;
  
  uStack_50 = 0;
  uVar1 = *(ulong *)(param_1 + 0x18) + 4;
  uVar5 = *(ulong *)(param_1 + 0x28);
  uVar4 = *(ulong *)(param_1 + 0x18);
  if (uVar1 <= uVar5) {
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = uVar1;
  }
  uVar1 = uVar4 + 2;
  if (uVar5 < uVar1) {
    local_58 = (void *)0x0;
    local_48 = 0;
  }
  else {
    uVar4 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    local_58 = (void *)0x0;
    local_48 = 0;
    if ((uVar4 != 0) && (uVar4 <= uVar5 - uVar1)) {
      pvVar2 = operator_new__(uVar4);
      if (uVar1 + uVar4 <= uVar5) {
        _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar4);
        *(ulong *)(param_1 + 0x18) = uVar1 + uVar4;
      }
      std::string::append((char *)&local_58,(ulong)pvVar2);
      operator_delete__(pvVar2);
    }
  }
  if (((*(long *)PTR_s_instance_100f7db80 != 0) &&
      (lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278), lVar3 != 0)) &&
     (lVar3 = *(long *)(lVar3 + 800), lVar3 != 0)) {
    *(undefined1 *)(lVar3 + 0x103) = 0;
  }
  if (local_48 < 0) {
    operator_delete(local_58);
  }
  return;
}

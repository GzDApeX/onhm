// ==== HandlePlayerChangeGuild @ 1000261b8 ====

/* CGameSession::HandlePlayerChangeGuild(INetPacket&) */

void __thiscall CGameSession::HandlePlayerChangeGuild(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  void *pvVar2;
  long *plVar3;
  ulong uVar4;
  ulonglong unaff_x19;
  ulong uVar5;
  void *local_68;
  undefined8 uStack_60;
  long local_58;
  
  uStack_60 = 0;
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar4 + 8;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar5) {
    unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = uVar1;
  }
  uVar1 = uVar4 + 2;
  if (uVar5 < uVar1) {
    local_68 = (void *)0x0;
    local_58 = 0;
  }
  else {
    uVar4 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    local_68 = (void *)0x0;
    local_58 = 0;
    if ((uVar4 != 0) && (uVar4 <= uVar5 - uVar1)) {
      pvVar2 = operator_new__(uVar4);
      if (uVar1 + uVar4 <= uVar5) {
        _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar4);
        *(ulong *)(param_1 + 0x18) = uVar1 + uVar4;
      }
      std::string::append((char *)&local_68,(ulong)pvVar2);
      operator_delete__(pvVar2);
    }
  }
  plVar3 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x19);
  if ((plVar3 != (long *)0x0) && (((*(uint *)plVar3[3] ^ 0xffffffff) & 0x20a) == 0)) {
    std::string::operator=((string *)(plVar3 + 0x1d),(string *)&local_68);
    (**(code **)(*plVar3 + 0x288))();
  }
  if (local_58 < 0) {
    operator_delete(local_68);
  }
  return;
}

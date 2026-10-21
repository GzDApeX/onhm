// ==== HandleGuildRise @ 1000272c4 ====

/* CGameSession::HandleGuildRise(INetPacket&) */

void __thiscall CGameSession::HandleGuildRise(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  long lVar2;
  void *pvVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  void *local_58;
  undefined8 uStack_50;
  long local_48;
  
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar2 != 0) {
    local_58 = (void *)0x0;
    uStack_50 = 0;
    local_48 = 0;
    uVar4 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar4 + 2;
    uVar6 = *(ulong *)(param_1 + 0x28);
    if (uVar1 <= uVar6) {
      uVar5 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
      *(ulong *)(param_1 + 0x18) = uVar1;
      local_48 = 0;
      uVar4 = uVar1;
      if ((uVar5 != 0) && (uVar5 <= uVar6 - uVar1)) {
        pvVar3 = operator_new__(uVar5);
        if (uVar1 + uVar5 <= uVar6) {
          _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar5);
          *(ulong *)(param_1 + 0x18) = uVar1 + uVar5;
        }
        std::string::append((char *)&local_58,(ulong)pvVar3);
        operator_delete__(pvVar3);
        uVar4 = *(ulong *)(param_1 + 0x18);
        uVar6 = *(ulong *)(param_1 + 0x28);
      }
    }
    uVar1 = uVar4 + 4;
    uVar4 = uVar4 + 8;
    if (uVar6 < uVar1) {
      uVar4 = uVar1;
    }
    if (uVar1 <= uVar6 || uVar4 <= uVar6) {
      if (uVar6 < uVar4) {
        uVar4 = uVar1;
      }
      *(ulong *)(param_1 + 0x18) = uVar4;
    }
    if (*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x4f0) != 0) {
      *(undefined1 *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x4f0) + 0x6454) = 1;
      SendGetGuildMemberInfo(*(CGameSession **)PTR_s_instance_100f7da70);
    }
    if (local_48 < 0) {
      operator_delete(local_58);
    }
  }
  return;
}

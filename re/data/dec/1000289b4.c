// ==== HandleServerInfo @ 1000289b4 ====

/* CGameSession::HandleServerInfo(INetPacket&) */

void __thiscall CGameSession::HandleServerInfo(CGameSession *this,INetPacket *param_1)

{
  char ***pppcVar1;
  byte bVar2;
  byte bVar3;
  undefined *puVar4;
  bool bVar5;
  void *pvVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  char **local_58;
  undefined8 uStack_50;
  long local_48;
  
  local_58 = (char **)0x0;
  uStack_50 = 0;
  local_48 = 0;
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar8 = uVar7 + 2;
  uVar9 = *(ulong *)(param_1 + 0x28);
  if (uVar9 < uVar8) {
    bVar5 = false;
    uVar8 = uVar7;
  }
  else {
    uVar7 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar8;
    local_58 = (char **)0x0;
    local_48 = 0;
    if ((uVar7 == 0) || (uVar9 - uVar8 < uVar7)) {
      bVar5 = false;
    }
    else {
      pvVar6 = operator_new__(uVar7);
      if (uVar8 + uVar7 <= uVar9) {
        _memcpy(pvVar6,(void *)(*(long *)(param_1 + 0x10) + uVar8),uVar7);
        *(ulong *)(param_1 + 0x18) = uVar8 + uVar7;
      }
      std::string::append((char *)&local_58,(ulong)pvVar6);
      operator_delete__(pvVar6);
      uVar8 = *(ulong *)(param_1 + 0x18);
      bVar5 = local_48 < 0;
    }
  }
  bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + uVar8);
  *(ulong *)(param_1 + 0x18) = uVar8 + 1;
  puVar4 = PTR_s_instance_100f7db88;
  bVar3 = *(byte *)(*(long *)(param_1 + 0x10) + uVar8 + 1);
  *(ulong *)(param_1 + 0x18) = uVar8 + 2;
  pppcVar1 = (char ***)local_58;
  if (!bVar5) {
    pppcVar1 = &local_58;
  }
  Game::SetWarning(*(Game **)puVar4,(char *)pppcVar1,(bool)(bVar2 & 1),(bool)(bVar3 & 1),0,false);
  if (local_48 < 0) {
    operator_delete(local_58);
  }
  return;
}

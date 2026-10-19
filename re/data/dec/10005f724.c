// ==== HandleAddFriendMsg @ 10005f724 ====

/* CGameSession::HandleAddFriendMsg(INetPacket&) */

void __thiscall CGameSession::HandleAddFriendMsg(CGameSession *this,INetPacket *param_1)

{
  void *pvVar1;
  long lVar2;
  DlgFriendList *pDVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  void *local_70;
  undefined8 uStack_68;
  long local_60;
  void *local_58;
  undefined8 uStack_50;
  long local_48;
  
  uStack_50 = 0;
  uVar6 = *(ulong *)(param_1 + 0x18) + 4;
  uVar5 = *(ulong *)(param_1 + 0x28);
  uVar4 = *(ulong *)(param_1 + 0x18);
  if (uVar6 <= uVar5) {
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar4 = uVar6;
  }
  uVar6 = uVar4 + 2;
  if (uVar5 < uVar6) {
    local_58 = (void *)0x0;
    local_48 = 0;
    uVar6 = uVar4;
  }
  else {
    uVar4 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar6;
    local_58 = (void *)0x0;
    local_48 = 0;
    if ((uVar4 != 0) && (uVar4 <= uVar5 - uVar6)) {
      pvVar1 = operator_new__(uVar4);
      if (uVar6 + uVar4 <= uVar5) {
        _memcpy(pvVar1,(void *)(*(long *)(param_1 + 0x10) + uVar6),uVar4);
        *(ulong *)(param_1 + 0x18) = uVar6 + uVar4;
      }
      std::string::append((char *)&local_58,(ulong)pvVar1);
      operator_delete__(pvVar1);
      uVar6 = *(ulong *)(param_1 + 0x18);
      uVar5 = *(ulong *)(param_1 + 0x28);
    }
  }
  if (uVar6 + 4 <= uVar5) {
    *(ulong *)(param_1 + 0x18) = uVar6 + 4;
  }
  lVar2 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if (((lVar2 != 0) && ((*(byte *)(lVar2 + 0x7fc) & 1) != 0)) &&
     (pDVar3 = *(DlgFriendList **)(lVar2 + 0x410), pDVar3 != (DlgFriendList *)0x0)) {
    if (local_48 < 0) {
      FUN_10000f614(&local_70,local_58,uStack_50);
    }
    else {
      uStack_68 = uStack_50;
      local_70 = local_58;
      local_60 = local_48;
    }
    DlgFriendList::AddFriendCallBack(pDVar3,&local_70);
    if (local_60 < 0) {
      operator_delete(local_70);
    }
  }
  if (local_48 < 0) {
    operator_delete(local_58);
  }
  return;
}

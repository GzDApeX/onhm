// ==== HandleHelloClient @ 10001da18 ====

/* CGameSession::HandleHelloClient(INetPacket&) */

void __thiscall CGameSession::HandleHelloClient(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  CGameSession CVar2;
  void *pvVar3;
  DlgCreatePlayer *this_00;
  ulong uVar4;
  ulong uVar5;
  uint uVar6;
  ulong uVar7;
  
  uVar4 = *(long *)(param_1 + 0x18) + 2;
  if (*(ulong *)(param_1 + 0x28) < uVar4) {
    uVar6 = 0;
    CVar2 = this[0x1192f];
  }
  else {
    uVar6 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar4;
    CVar2 = this[0x1192f];
  }
  if ((char)CVar2 < '\0') {
    **(undefined1 **)(this + 0x11918) = 0;
    *(undefined8 *)(this + 0x11920) = 0;
  }
  else {
    this[0x11918] = (CGameSession)0x0;
    this[0x1192f] = (CGameSession)0x0;
  }
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar5 = *(ulong *)(param_1 + 0x28);
  if ((uVar6 != 0) && (uVar7 = (ulong)uVar6, uVar7 <= uVar5 - uVar4)) {
    if ((char)this[0x1192f] < '\0') {
      **(undefined1 **)(this + 0x11918) = 0;
      *(undefined8 *)(this + 0x11920) = 0;
    }
    else {
      this[0x11918] = (CGameSession)0x0;
      this[0x1192f] = (CGameSession)0x0;
    }
    pvVar3 = operator_new__(uVar7);
    uVar4 = *(long *)(param_1 + 0x18) + uVar7;
    if (uVar4 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar7);
      *(ulong *)(param_1 + 0x18) = uVar4;
    }
    std::string::append((char *)(this + 0x11918),(ulong)pvVar3);
    operator_delete__(pvVar3);
    uVar4 = *(ulong *)(param_1 + 0x18);
    uVar5 = *(ulong *)(param_1 + 0x28);
  }
  if (uVar4 + 4 <= uVar5) {
    *(undefined4 *)(this + 0x11930) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar4);
    uVar4 = *(long *)(param_1 + 0x18) + 4;
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
  }
  uVar7 = uVar4 + 1;
  if (uVar7 <= uVar5) {
    DlgStore::s_bHasLottoFunc = *(undefined1 *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar1 = uVar4 + 2;
    uVar4 = uVar7;
    uVar7 = uVar1;
  }
  if (uVar7 <= uVar5) {
    DlgStore::s_bHasSubscriFunc = *(undefined1 *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  if ((*(long *)PTR_s_instance_100f7db80 != 0) &&
     (this_00 = *(DlgCreatePlayer **)(*(long *)PTR_s_instance_100f7db80 + 0x278),
     this_00 != (DlgCreatePlayer *)0x0)) {
    DlgCreatePlayer::InitSubScriVisbleState(this_00);
  }
  UpdateWebLogInfo(this);
  if (*(ReconnectMgr **)(this + 0x116e8) != (ReconnectMgr *)0x0) {
    ReconnectMgr::SetGameServerOk(*(ReconnectMgr **)(this + 0x116e8),true);
    return;
  }
  return;
}

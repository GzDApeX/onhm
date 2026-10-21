// ==== HandleChatMuted @ 10005a83c ====

/* CGameSession::HandleChatMuted(INetPacket&) */

void __thiscall CGameSession::HandleChatMuted(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  char cVar2;
  CGameSession CVar3;
  ulong uVar4;
  undefined8 uVar5;
  ulong uVar6;
  ulong uVar7;
  undefined8 uVar8;
  
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar7 = uVar6 + 1;
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar4 < uVar7) {
    CVar3 = (CGameSession)0x0;
    uVar7 = uVar6;
  }
  else {
    cVar2 = *(char *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar7;
    CVar3 = (CGameSession)(cVar2 == '\x01');
  }
  uVar6 = uVar7 + 8;
  if (uVar4 < uVar6) {
    uVar8 = 0;
  }
  else {
    uVar8 = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar7 + 0x10;
    uVar7 = uVar6;
    uVar6 = uVar1;
  }
  if (uVar4 < uVar6) {
    uVar5 = 0;
  }
  else {
    uVar5 = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar6;
  }
  this[0x631] = CVar3;
  *(undefined8 *)(this + 0x638) = uVar8;
  *(undefined8 *)(this + 0x640) = uVar5;
  uVar8 = System::GetClientRealTime();
  *(undefined8 *)(this + 0x648) = uVar8;
  this[0x650] = (CGameSession)0x1;
  if (((this[0x631] == (CGameSession)0x1) && (*(ulong *)(this + 0x638) != 0)) &&
     (*(ulong *)(this + 0x638) <= *(ulong *)(this + 0x640))) {
    this[0x631] = (CGameSession)0x0;
    *(undefined8 *)(this + 0x638) = 0;
  }
  ShowChatMuteWarning(this);
  return;
}

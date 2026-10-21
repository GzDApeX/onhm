// ==== HandleFunctionLimited @ 100029434 ====

/* CGameSession::HandleFunctionLimited(INetPacket&) */

void __thiscall CGameSession::HandleFunctionLimited(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  uVar3 = *(ulong *)(param_1 + 0x28);
  uVar2 = *(long *)(param_1 + 0x18) + 8;
  if (uVar3 < uVar1) {
    uVar2 = uVar1;
  }
  if (uVar1 <= uVar3 || uVar2 <= uVar3) {
    if (uVar3 < uVar2) {
      uVar2 = uVar1;
    }
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  Hero::ReportError("",0);
  return;
}

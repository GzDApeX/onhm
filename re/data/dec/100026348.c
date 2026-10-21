// ==== HandlePermissionError @ 100026348 ====

/* CGameSession::HandlePermissionError(INetPacket&) */

void __thiscall CGameSession::HandlePermissionError(CGameSession *this,INetPacket *param_1)

{
  DlgLimitedAccount *this_00;
  
  if (*(long *)(param_1 + 0x18) + 4U <= *(ulong *)(param_1 + 0x28)) {
    *(ulong *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4U;
  }
  this_00 = *(DlgLimitedAccount **)(*(long *)PTR_s_instance_100f7db78 + 0x2c0);
  (**(code **)(*(long *)this_00 + 0x88))(this_00,1,1);
  DlgLimitedAccount::WarningLimitedAccount(this_00,3);
  return;
}

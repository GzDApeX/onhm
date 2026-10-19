// ==== HandleTeamDisband @ 100070cb0 ====

/* CGameSession::HandleTeamDisband(INetPacket&) */

void __thiscall CGameSession::HandleTeamDisband(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  Hero *this_00;
  undefined8 uVar3;
  int iVar4;
  long lVar5;
  
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  iVar4 = 0x572;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    iVar4 = 0x55b;
    if ((bVar2 & 1) == 0) {
      iVar4 = 0x572;
    }
  }
  this_00 = *(Hero **)(this + 0x5c0);
  if (this_00 != (Hero *)0x0) {
    if (*(long *)(this_00 + 0x8918) != 0) {
      Hero::DisbandTeam(this_00);
      lVar5 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
      if ((lVar5 != 0) && (*(char *)(lVar5 + 0x7fc) == '\x01')) {
        IGM::DisbandTeam();
        if (*(DlgTopBar **)(lVar5 + 0x298) != (DlgTopBar *)0x0) {
          DlgTopBar::UpdateItem(*(DlgTopBar **)(lVar5 + 0x298));
        }
      }
    }
    lVar5 = *(long *)PTR_s_instance_100f7db78;
    if (lVar5 != 0) {
      uVar3 = CStringManager::GetString(iVar4);
      IGM::ReceiveMsg(lVar5,9,0,"",0,"",uVar3,0,0xffffffff);
    }
  }
  return;
}

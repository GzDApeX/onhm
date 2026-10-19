// ==== HandleResetDungeonRespon @ 100061314 ====

/* CGameSession::HandleResetDungeonRespon(INetPacket&) */

void __thiscall CGameSession::HandleResetDungeonRespon(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  char *pcVar4;
  long lVar5;
  undefined8 uVar6;
  ulong uVar7;
  ulong unaff_x19;
  byte unaff_w20;
  char acStack_238 [512];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar7 + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar7 = uVar1;
  }
  if (uVar7 + 1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w20 = *(byte *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar7 + 1;
  }
  if ((int)unaff_x19 == 0xe002) {
    pcVar4 = (char *)GetErrorMessage(0xe002);
    _snprintf(acStack_238,0x200,pcVar4);
    this = (CGameSession *)
           IGM::ReceiveMsg(*(undefined8 *)PTR_s_instance_100f7db78,9,0,"",0,"",acStack_238,"",
                           0xffffffff);
  }
  if ((unaff_w20 & 1) == 0) {
    lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    this = (CGameSession *)0x0;
    if (lVar5 != 0) {
      puVar2 = &DAT_100fdb80c;
      if ((int)unaff_x19 != 0xe002) {
        puVar2 = (undefined4 *)((long)&DAT_100fdb7ff + 1);
      }
      uVar3 = *puVar2;
      uVar6 = GetErrorMessage(unaff_x19);
      this = (CGameSession *)Hero::ReportError(uVar6,uVar3,0,0);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(this);
  }
  return;
}

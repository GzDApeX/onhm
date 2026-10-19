// ==== HandleAHSystemMsg @ 100060d54 ====

/* CGameSession::HandleAHSystemMsg(INetPacket&) */

void CGameSession::HandleAHSystemMsg(INetPacket *param_1)

{
  code *pcVar1;
  int iVar2;
  char *pcVar3;
  long in_x1;
  int in_w2;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  int unaff_w19;
  void *local_250 [2];
  char local_239;
  char acStack_238 [512];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar5 = *(ulong *)(in_x1 + 0x18);
  uVar6 = uVar5 + 4;
  uVar4 = *(ulong *)(in_x1 + 0x28);
  if (uVar6 <= uVar4) {
    unaff_w19 = *(int *)(*(long *)(in_x1 + 0x10) + uVar5);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar7 = uVar5 + 8;
    uVar5 = uVar6;
    uVar6 = uVar7;
  }
  uVar7 = uVar6;
  if (uVar6 <= uVar4) {
    param_1 = (INetPacket *)(ulong)*(uint *)(*(long *)(in_x1 + 0x10) + uVar5);
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar7 = uVar6 + 4;
    uVar5 = uVar6;
  }
  uVar6 = uVar5;
  if (uVar7 <= uVar4) {
    uVar5 = (ulong)*(uint *)(*(long *)(in_x1 + 0x10) + uVar5);
    *(ulong *)(in_x1 + 0x18) = uVar7;
    uVar6 = uVar7;
    uVar7 = uVar7 + 4;
  }
  if (uVar4 < uVar7) {
    Item::GetNameWithPrefix((Item *)param_1,(int)uVar5,in_w2);
                    /* WARNING: Does not return */
    pcVar1 = (code *)SoftwareBreakpoint(1,0x100060f0c);
    (*pcVar1)();
  }
  iVar2 = *(int *)(*(long *)(in_x1 + 0x10) + uVar6);
  *(ulong *)(in_x1 + 0x18) = uVar7;
  Item::GetNameWithPrefix((Item *)param_1,(int)uVar5,in_w2);
  if (iVar2 != 0) {
    _snprintf(acStack_238,0x40," x %d");
    std::string::append((char *)local_250);
  }
  if (unaff_w19 == 0x1f9) {
    iVar2 = 0x557;
  }
  else {
    if (unaff_w19 != 0x1fa) goto LAB_100060e84;
    iVar2 = 0x556;
  }
  pcVar3 = (char *)CStringManager::GetString(iVar2);
  _sprintf(acStack_238,pcVar3);
LAB_100060e84:
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",acStack_238,0,0xffffffff);
  }
  if (local_239 < '\0') {
    operator_delete(local_250[0]);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

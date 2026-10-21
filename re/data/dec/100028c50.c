// ==== HandlePlayerTitleChange @ 100028c50 ====

/* CGameSession::HandlePlayerTitleChange(INetPacket&) */

void CGameSession::HandlePlayerTitleChange(INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  long *plVar3;
  long in_x1;
  ulonglong in_x8;
  ulong uVar4;
  undefined4 unaff_w19;
  long lVar5;
  
  uVar4 = *(ulong *)(in_x1 + 0x18);
  uVar1 = uVar4 + 8;
  if (uVar1 <= *(ulong *)(in_x1 + 0x28)) {
    in_x8 = *(ulonglong *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar4 = uVar1;
  }
  if (uVar4 + 4 <= *(ulong *)(in_x1 + 0x28)) {
    unaff_w19 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(ulong *)(in_x1 + 0x18) = uVar4 + 4;
  }
  plVar3 = (long *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,in_x8);
  if ((plVar3 != (long *)0x0) && (((*(uint *)plVar3[3] ^ 0xffffffff) & 0x20a) == 0)) {
    *(undefined4 *)(plVar3 + 0x20) = unaff_w19;
    (**(code **)(*plVar3 + 0x288))();
  }
  if ((((*(long *)PTR_s_instance_100f7db78 != 0) &&
       (lVar5 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x310), lVar5 != 0)) &&
      (*(long **)(lVar5 + 0x290) != (long *)0x0)) &&
     (iVar2 = (**(code **)(**(long **)(lVar5 + 0x290) + 0xa0))(), iVar2 != 0)) {
    DlgAchievement::UpdateTitle(*(DlgAchievement **)(lVar5 + 0x290));
    return;
  }
  return;
}

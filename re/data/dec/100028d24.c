// ==== HandleGetPlayerTitle @ 100028d24 ====

/* CGameSession::HandleGetPlayerTitle(INetPacket&) */

void __thiscall CGameSession::HandleGetPlayerTitle(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  long *plVar2;
  ulonglong uVar3;
  long lVar4;
  
  uVar3 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
  plVar2 = (long *)ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,uVar3);
  if ((plVar2 != (long *)0x0) && (((*(uint *)plVar2[3] ^ 0xffffffff) & 0x20a) == 0)) {
    (**(code **)(*plVar2 + 0x380))(plVar2,param_1);
  }
  if ((((*(long *)PTR_s_instance_100f7db78 != 0) &&
       (lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x310), lVar4 != 0)) &&
      (*(long **)(lVar4 + 0x290) != (long *)0x0)) &&
     (iVar1 = (**(code **)(**(long **)(lVar4 + 0x290) + 0xa0))(), iVar1 != 0)) {
    DlgAchievement::UpdateTitleList(*(DlgAchievement **)(lVar4 + 0x290));
    return;
  }
  return;
}

// ==== HandleGuildKick @ 1000271cc ====

/* CGameSession::HandleGuildKick(INetPacket&) */

void __thiscall CGameSession::HandleGuildKick(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  undefined *puVar3;
  long lVar4;
  undefined8 uVar5;
  
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar4 != 0) {
    uVar1 = *(long *)(param_1 + 0x18) + 4;
    if ((*(ulong *)(param_1 + 0x28) < uVar1) ||
       (iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
       *(ulong *)(param_1 + 0x18) = uVar1, iVar2 != 0)) {
      SendGetGuildMemberInfo(this);
      puVar3 = PTR_s_instance_100f7db78;
      (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x410) + 0x88))
                (*(long **)(*(long *)PTR_s_instance_100f7db78 + 0x410),0,1);
      lVar4 = *(long *)(*(long *)puVar3 + 0x3d0);
      if (lVar4 != 0) {
        uVar5 = CStringManager::GetString(0x34d);
        DlgMsgBox::ShowMsg(lVar4,uVar5,0,10,2,1,1,0,1,"","",0,0x10,DAT_100fdade0,DAT_100fdade0,0);
      }
    }
  }
  return;
}

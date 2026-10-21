// ==== HandleEquipRespon @ 10004e77c ====

/* CGameSession::HandleEquipRespon(INetPacket&) */

void __thiscall CGameSession::HandleEquipRespon(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  char *pcVar3;
  long *plVar4;
  Hero *this_00;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    if (*(long *)(this + 0x5c0) == 0) goto LAB_10004e838;
    iVar2 = 0;
LAB_10004e7ac:
    pcVar3 = (char *)GetErrorMessage(iVar2);
  }
  else {
    iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    this_00 = *(Hero **)(this + 0x5c0);
    if ((this_00 != (Hero *)0x0) && (iVar2 == 0x6000)) {
      Hero::LoadFromCharacterStatsPacket(this_00,param_1);
      plVar4 = *(long **)(this + 0x5c0);
      (**(code **)(*plVar4 + 0x368))(plVar4,plVar4[0x1122],0xffffffff,0,1);
      goto LAB_10004e838;
    }
    if (this_00 == (Hero *)0x0 || iVar2 != 0x6025) {
      if ((this_00 == (Hero *)0x0) || (iVar2 != 0x6026)) {
        if (this_00 == (Hero *)0x0) goto LAB_10004e838;
        goto LAB_10004e7ac;
      }
      iVar2 = 0x80c;
    }
    else {
      iVar2 = 0x20c9;
    }
    pcVar3 = (char *)CStringManager::GetString(iVar2);
  }
  Hero::ReportError(pcVar3,0);
LAB_10004e838:
  DlgCharacter::SetWaitChangeEqOver
            (*(DlgCharacter **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x310));
  return;
}

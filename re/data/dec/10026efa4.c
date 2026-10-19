// ==== onClicked @ 10026efa4 ====

/* DlgMailBox::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgMailBox::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  ulong uVar7;
  char *pcVar8;
  long *plVar9;
  DlgMailAttach *this;
  long lVar10;
  void *local_c0;
  undefined8 uStack_b8;
  long local_b0;
  undefined8 local_a0;
  void *local_98;
  undefined8 uStack_90;
  long local_88;
  void *local_80;
  undefined8 uStack_78;
  long local_70;
  undefined8 local_68;
  
  puVar2 = PTR_s_instance_100f7db88;
  puVar1 = PTR_s_instance_100f7db78;
  if ((ulong)(uint)param_3 == *(ulong *)(param_1 + 0x300)) {
    plVar9 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x4c8);
    uVar7 = (**(code **)(*plVar9 + 0xa0))(plVar9);
    bVar3 = _g_bIsReplying;
    if ((uVar7 & 1) == 0) {
      if ((_g_bNeedToLimiteMail == '\x01') &&
         (lVar10 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar10 != 0)) {
        pcVar8 = (char *)CStringManager::GetString(0x85c);
        Hero::ReportError(pcVar8,0);
        return;
      }
    }
    else {
      (**(code **)(*plVar9 + 0x88))(plVar9,0,1);
      if ((bVar3 & 1) == 0) {
        ButtonUnit::SetState((ButtonUnit *)(param_1 + 0x280),2);
        return;
      }
    }
    WriteLetter((DlgMailBox *)param_1);
    return;
  }
  if ((ulong)(uint)param_3 == *(ulong *)(param_1 + 0x260)) {
    (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
    _g_bNeedToLimiteMail = 0;
    return;
  }
  plVar9 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x4c0);
  lVar10 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 400);
  iVar6 = *(int *)(param_1 + 0x350);
  if (iVar6 != -1) {
    ScrollCycle::DeSelectElement(*(ScrollCycle **)(param_1 + 0x228),iVar6);
  }
  iVar4 = ScrollCycle::onClicked(*(char **)(param_1 + 0x228),param_2,param_3,param_4);
  *(int *)(param_1 + 0x350) = iVar4;
  if (iVar4 == -1) {
    if (iVar6 != -1) {
      return;
    }
  }
  else {
    this = *(DlgMailAttach **)(*(long *)puVar1 + 0x4d8);
    iVar4 = (**(code **)(*plVar9 + 0xa0))(plVar9);
    if ((iVar4 == 0) || ((iVar4 = *(int *)(param_1 + 0x350), iVar4 != -1 && (iVar4 != iVar6)))) {
      DlgMailAttach::ClearAttachment(this);
      (**(code **)(*(long *)this + 0x88))(this,0,1);
      uVar5 = ScrollCycle::GetElementItemData
                        (*(ScrollCycle **)(param_1 + 0x228),*(int *)(param_1 + 0x350));
      if ((int)uVar5 < 0) {
        return;
      }
      lVar10 = lVar10 + (ulong)uVar5 * 0x40;
      local_a0 = *(undefined8 *)(lVar10 + 8);
      if (*(char *)(lVar10 + 0x27) < '\0') {
        FUN_10000f614(&local_98,*(undefined8 *)(lVar10 + 0x10),*(undefined8 *)(lVar10 + 0x18));
      }
      else {
        uStack_90 = *(undefined8 *)(lVar10 + 0x18);
        local_98 = *(void **)(lVar10 + 0x10);
        local_88 = *(long *)(lVar10 + 0x20);
      }
      if (*(char *)(lVar10 + 0x3f) < '\0') {
        FUN_10000f614(&local_80,*(undefined8 *)(lVar10 + 0x28),*(undefined8 *)(lVar10 + 0x30));
      }
      else {
        uStack_78 = *(undefined8 *)(lVar10 + 0x30);
        local_80 = *(void **)(lVar10 + 0x28);
        local_70 = *(long *)(lVar10 + 0x38);
      }
      local_68 = *(undefined8 *)(lVar10 + 0x40);
      _printf("clicked index %d data %d\n");
      if (local_88 < 0) {
        FUN_10000f614(&local_c0,local_98,uStack_90);
      }
      else {
        uStack_b8 = uStack_90;
        local_c0 = local_98;
        local_b0 = local_88;
      }
      std::string::operator=((string *)(plVar9 + 0x6b),(string *)&local_c0);
      if (local_b0 < 0) {
        operator_delete(local_c0);
      }
      MailSystem::SendReceiveMailRequest(*(MailSystem **)(*(long *)puVar2 + 400),(int)local_a0);
      if (local_70 < 0) {
        operator_delete(local_80);
      }
      if (-1 < local_88) {
        return;
      }
      operator_delete(local_98);
      return;
    }
    if (iVar4 != iVar6) {
      return;
    }
  }
  iVar6 = (**(code **)(*plVar9 + 0xa0))(plVar9);
  if (iVar6 == 0) {
    return;
  }
  (**(code **)(*plVar9 + 0x88))(plVar9,0,1);
  ScrollCycle::DeSelectElement(*(ScrollCycle **)(param_1 + 0x228),*(int *)(param_1 + 0x350));
  return;
}

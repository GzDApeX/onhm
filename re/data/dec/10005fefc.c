// ==== HandleSocialSameGsFriendsExtendDataUpdateResp @ 10005fefc ====

/* CGameSession::HandleSocialSameGsFriendsExtendDataUpdateResp(INetPacket&) */

void __thiscall
CGameSession::HandleSocialSameGsFriendsExtendDataUpdateResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  CStopwatchMgr *pCVar3;
  long lVar4;
  DlgFriendList *this_00;
  int iVar5;
  undefined8 local_a0;
  void *pvStack_98;
  undefined8 uStack_90;
  long lStack_88;
  undefined1 local_80;
  undefined4 local_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined8 local_6c;
  undefined8 uStack_64;
  undefined2 local_5c;
  void *local_58;
  undefined8 uStack_50;
  long local_48;
  
  puVar2 = PTR_s_instance_100f7dad0;
  pCVar3 = *(CStopwatchMgr **)PTR_s_instance_100f7dad0;
  if (pCVar3 == (CStopwatchMgr *)0x0) {
    pCVar3 = operator_new(0x20);
    CStopwatchMgr::CStopwatchMgr(pCVar3);
    pCVar3 = *(CStopwatchMgr **)puVar2;
    if (pCVar3 != (CStopwatchMgr *)0x0) goto LAB_10005ff44;
  }
  else {
LAB_10005ff44:
    CStopwatchMgr::Stop(pCVar3,3);
    pCVar3 = *(CStopwatchMgr **)puVar2;
    if (pCVar3 == (CStopwatchMgr *)0x0) {
      pCVar3 = operator_new(0x20);
      CStopwatchMgr::CStopwatchMgr(pCVar3);
      pCVar3 = *(CStopwatchMgr **)puVar2;
    }
    CStopwatchMgr::GetTime(pCVar3,3);
    _printf("\nSTOPWATCH--%s:%d\n");
    pCVar3 = *(CStopwatchMgr **)puVar2;
    if (pCVar3 != (CStopwatchMgr *)0x0) goto LAB_10005ffa4;
  }
  pCVar3 = operator_new(0x20);
  CStopwatchMgr::CStopwatchMgr(pCVar3);
  pCVar3 = *(CStopwatchMgr **)puVar2;
LAB_10005ffa4:
  CStopwatchMgr::SendTracking(pCVar3,3,0x17,1);
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    iVar5 = 0;
    lVar4 = *(long *)(this + 0x5c0);
  }
  else {
    iVar5 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    lVar4 = *(long *)(this + 0x5c0);
  }
  if ((((lVar4 != 0) && (lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178), lVar4 != 0))
      && (*(char *)(lVar4 + 0x7fc) == '\x01')) &&
     (this_00 = *(DlgFriendList **)(lVar4 + 0x410), this_00 != (DlgFriendList *)0x0)) {
    if (0 < iVar5) {
      do {
        local_58 = (void *)0x0;
        uStack_50 = 0;
        local_48 = 0;
        pvStack_98 = (void *)0x0;
        local_a0 = 0;
        lStack_88 = 0;
        uStack_90 = 0;
        local_80 = 0;
        uStack_74 = 0;
        uStack_70 = 0;
        local_7c = 0;
        uStack_78 = 0;
        uStack_64 = 0;
        local_6c = 0;
        local_5c = 0;
        uVar1 = *(long *)(param_1 + 0x18) + 8;
        if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
          local_a0 = *(undefined8 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(ulong *)(param_1 + 0x18) = uVar1;
        }
        DlgFriendList::tag_ItemData::LoadExtendDataFromPacket((tag_ItemData *)&local_a0,param_1);
        Hero::SocialFriendExtendDataUpdate(*(Hero **)(this + 0x5c0),(tag_ItemData *)&local_a0);
        Hero::SocialFriendInfoCopy(*(Hero **)(this + 0x5c0),(tag_ItemData *)&local_a0);
        DlgFriendList::ModifyItem(this_00,&local_a0,0);
        if (local_48 < 0) {
          operator_delete(local_58);
        }
        else {
        }
        if (uStack_64._3_1_ < '\0') {
          operator_delete((void *)CONCAT44(uStack_74,uStack_78));
        }
        if (lStack_88 < 0) {
          operator_delete(pvStack_98);
        }
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    DlgFriendList::UpdateItem(this_00);
  }
  return;
}

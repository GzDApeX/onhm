// ==== SetNeedRefresh @ 10028a268 ====

/* DlgPVPTopList::SetNeedRefresh(bool) */

void __thiscall DlgPVPTopList::SetNeedRefresh(DlgPVPTopList *this,bool param_1)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_s_instance_100f7dbe8;
  if (param_1) {
    iVar2 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
    if (iVar2 != 0) {
      UIWaitMgr::CancelWait(*(UIWaitMgr **)puVar1,(long)this);
    }
  }
  this[0x256] = (DlgPVPTopList)param_1;
  return;
}

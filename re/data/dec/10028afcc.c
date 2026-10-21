// ==== SetArenaTypeAndShow @ 10028afcc ====

/* DlgPVPTopList::SetArenaTypeAndShow(BattleGroundSpace::ArenaType) */

void __thiscall DlgPVPTopList::SetArenaTypeAndShow(DlgPVPTopList *this,undefined4 param_2)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_s_instance_100f7dbe8;
  iVar2 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
  if (iVar2 != 0) {
    UIWaitMgr::CancelWait(*(UIWaitMgr **)puVar1,(long)this);
  }
  *(undefined4 *)(this + 600) = param_2;
  Show(this,true);
  return;
}

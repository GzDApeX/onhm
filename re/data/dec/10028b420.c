// ==== onDragged @ 10028b420 ====

/* DlgPVPTopList::onDragged(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgPVPTopList::onDragged
          (DlgPVPTopList *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ulong uVar1;
  
  uVar1 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
  if ((uVar1 & 1) != 0) {
    return;
  }
  ScrollCycle::onDragged(*(ScrollCycle **)(this + 0x228),param_1,param_2,param_3,param_4);
  return;
}

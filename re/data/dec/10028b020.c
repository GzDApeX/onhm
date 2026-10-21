// ==== onPressed @ 10028b020 ====

/* DlgPVPTopList::onPressed(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgPVPTopList::onPressed
          (DlgPVPTopList *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ulong uVar1;
  character *pcVar2;
  
  uVar1 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
  if ((uVar1 & 1) != 0) {
    return;
  }
  pcVar2 = *(character **)(this + 0x368);
  if (param_2 != pcVar2) {
    ScrollCycle::onPressed(*(ScrollCycle **)(this + 0x228),param_1,param_2,param_3,param_4);
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00010028b0c0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)pcVar2 + 0x2a0))(pcVar2,1);
  return;
}

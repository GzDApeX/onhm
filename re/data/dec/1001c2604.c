// ==== Show @ 1001c2604 ====

/* DlgAuction::Show(bool, bool) */

void __thiscall DlgAuction::Show(DlgAuction *this,bool param_1,bool param_2)

{
  long lVar1;
  
  if (param_1) {
    if ((*(byte *)(*(long *)(this + 8) + 0x103) & 1) == 0) {
      *(undefined4 *)(this + 0x2d0) = 0;
      *(undefined2 *)(this + 0x2d4) = 0;
      CPageBid::ClearData(*(CPageBid **)(this + 600));
      ShowPage(this,0);
      _g_showUIOnly = 1;
    }
    (**(code **)(*(long *)this + 0x140))(this);
  }
  else if (*(byte *)(*(long *)(this + 8) + 0x103) != 0) {
    (**(code **)(**(long **)(this + 600) + 0x88))(*(long **)(this + 600),0,param_2);
    (**(code **)(**(long **)(this + 0x260) + 0x88))(*(long **)(this + 0x260),0,param_2);
    (**(code **)(**(long **)(this + 0x268) + 0x88))(*(long **)(this + 0x268),0,param_2);
    CPageBid::ResetBid(*(CPageBid **)(this + 600));
    CPageAuction::ResetAuction(*(CPageAuction **)(this + 0x260));
    DlgMsgBox::CancelMsg(*(DlgMsgBox **)(*(long *)PTR_s_instance_100f7db78 + 0x3d0),this);
    lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    *(undefined8 *)(lVar1 + 0x7eb4) = 0;
    *(undefined1 *)(lVar1 + 0x7ebc) = 0;
    _g_showUIOnly = 0;
  }
  DlgBase::Show((DlgBase *)this,param_1,param_2);
  return;
}

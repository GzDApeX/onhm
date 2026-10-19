// ==== onReleased @ 10037af2c ====

/* CPageAuctionList::onReleased(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageAuctionList::onReleased
          (CPageAuctionList *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  long *plVar2;
  
  if ((param_2 != (character *)0x0) &&
     ((*(long **)(this + 0x20) == (long *)0x0 ||
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 != 0)))) {
    DlgBase::onReleased((DlgBase *)(this + 0x348),param_1,param_2,param_3,param_4);
    this[0x5e1] = (CPageAuctionList)0x0;
    FUN_10037bad0(this + 0x348);
    plVar2 = *(long **)(this + 0x630);
    *(undefined1 *)(*(long *)(*plVar2 + 0x18) + 0x103) = 0;
    *(undefined1 *)(*(long *)(plVar2[7] + 0x18) + 0x103) = 0;
  }
  return;
}

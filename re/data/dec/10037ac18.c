// ==== onPressed @ 10037ac18 ====

/* CPageAuctionList::onPressed(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageAuctionList::onPressed
          (CPageAuctionList *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  
  if ((param_2 != (character *)0x0) &&
     ((*(long **)(this + 0x20) == (long *)0x0 ||
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 != 0)))) {
    FUN_10037ac98(this + 0x348,param_1,param_2,param_3,param_4);
    return;
  }
  return;
}

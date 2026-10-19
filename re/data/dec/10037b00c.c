// ==== onDragged @ 10037b00c ====

/* CPageAuctionList::onDragged(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageAuctionList::onDragged
          (CPageAuctionList *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  
  if ((param_2 != (character *)0x0) &&
     ((*(long **)(this + 0x20) == (long *)0x0 ||
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 != 0)))) {
    FUN_10037b08c(this + 0x348,param_1,param_2,param_3,param_4);
    return;
  }
  return;
}

// ==== onButtonReleasedOutside @ 10037b22c ====

/* CPageAuctionList::onButtonReleasedOutside(char*, gameswf::character const*, int, RenderFX::Cursor
   const&) */

void CPageAuctionList::onButtonReleasedOutside
               (char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  long *plVar2;
  
  if ((param_3 != 0) &&
     ((*(long **)(param_1 + 0x20) == (long *)0x0 ||
      (iVar1 = (**(code **)(**(long **)(param_1 + 0x20) + 0x60))(), iVar1 != 0)))) {
    DlgBase::onButtonReleasedOutside(param_1 + 0x348,param_2,param_3,param_4);
    param_1[0x5e1] = '\0';
    FUN_10037bad0(param_1 + 0x348);
    plVar2 = *(long **)(param_1 + 0x630);
    *(undefined1 *)(*(long *)(*plVar2 + 0x18) + 0x103) = 0;
    *(undefined1 *)(*(long *)(plVar2[7] + 0x18) + 0x103) = 0;
  }
  return;
}

// ==== onClicked @ 10037a6b8 ====

/* CPageAuctionList::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageAuctionList::onClicked
          (CPageAuctionList *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  CPageAuctionList CVar2;
  undefined4 uVar3;
  
  if ((param_2 == (character *)0x0) ||
     ((*(long **)(this + 0x20) != (long *)0x0 &&
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 == 0)))) {
    return;
  }
  FUN_10037a834(this + 0x348,param_1,param_2,param_3,param_4);
  if (*(character **)(this + 0x260) == param_2) {
    if (*(int *)(this + 0x65c) != 4) {
      uVar3 = 4;
      goto LAB_10037a7f8;
    }
    goto LAB_10037a7e8;
  }
  if (*(character **)(this + 0x270) == param_2) {
    if (*(int *)(this + 0x65c) == 1) goto LAB_10037a7e8;
    CVar2 = (CPageAuctionList)0x1;
    *(undefined4 *)(this + 0x65c) = 1;
LAB_10037a800:
    this[0x660] = CVar2;
    iVar1 = 1;
  }
  else {
    if (*(character **)(this + 0x280) == param_2) {
      if (*(int *)(this + 0x65c) != 5) {
        uVar3 = 5;
LAB_10037a7f8:
        *(undefined4 *)(this + 0x65c) = uVar3;
        CVar2 = (CPageAuctionList)0x1;
        goto LAB_10037a800;
      }
LAB_10037a7e8:
      CVar2 = (CPageAuctionList)((byte)this[0x660] ^ 1);
      goto LAB_10037a800;
    }
    if (*(character **)(this + 0x290) == param_2) {
      if (*(int *)(this + 0x65c) != 6) {
        uVar3 = 6;
        goto LAB_10037a7f8;
      }
      goto LAB_10037a7e8;
    }
    if ((*(character **)(this + 0x2d8) == param_2) && (1 < *(int *)(this + 0x338))) {
      iVar1 = *(int *)(this + 0x338) + -1;
    }
    else {
      if ((*(character **)(this + 0x2e0) != param_2) ||
         (*(int *)(this + 0x33c) <= *(int *)(this + 0x338))) goto LAB_10037a81c;
      iVar1 = *(int *)(this + 0x338) + 1;
    }
  }
  *(int *)(this + 0x338) = iVar1;
  *(int *)(this + 0x658) = iVar1;
  QueryData(this,*(int *)(this + 0x664));
LAB_10037a81c:
  UpdateButtonCheck(this);
  return;
}

// ==== onDragged @ 1003802c4 ====

/* CPageBid::onDragged(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageBid::onDragged(CPageBid *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  
  if ((param_2 != (character *)0x0) &&
     ((*(long **)(this + 0x20) == (long *)0x0 ||
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 != 0)))) {
    FUN_100380344(this + 0x4b0,param_1,param_2,param_3,param_4);
    return;
  }
  return;
}

// ==== onPressed @ 10037f958 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CPageBid::onPressed(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageBid::onPressed(CPageBid *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  CPageBid *pCVar2;
  
  if ((param_2 != (character *)0x0) &&
     ((*(long **)(this + 0x20) == (long *)0x0 ||
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 != 0)))) {
    if (*(character **)(this + 0x458) == param_2) {
      pCVar2 = this + 0x480;
      if ((char)this[0x497] < '\0') {
        pCVar2 = *(CPageBid **)pCVar2;
      }
      BaseMenu::SetSWFText
                (*(BaseMenu **)(this + 0x478),*(undefined8 *)(this + 0x4a8),pCVar2,ram0x000100ff08cc
                 ,0,0);
    }
    if (*(character **)(this + 0x3f0) == param_2) {
      pCVar2 = this + 0x418;
      if ((char)this[0x42f] < '\0') {
        pCVar2 = *(CPageBid **)pCVar2;
      }
      BaseMenu::SetSWFText
                (*(BaseMenu **)(this + 0x410),*(undefined8 *)(this + 0x440),pCVar2,ram0x000100ff08cc
                 ,0,0);
    }
    FUN_1002c2c88(this + 0x4b0,param_1,param_2,param_3,param_4);
    FUN_10037fa90(this + 0x818,param_1,param_2,param_3,param_4);
    FUN_10037fa90(this + 0xae8,param_1,param_2,param_3,param_4);
    FUN_10037fca4(this + 0xdb8,param_1,param_2,param_3,param_4);
    return;
  }
  return;
}

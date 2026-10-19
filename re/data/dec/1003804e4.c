// ==== onButtonReleasedOutside @ 1003804e4 ====

/* CPageBid::onButtonReleasedOutside(char*, gameswf::character const*, int, RenderFX::Cursor const&)
    */

void __thiscall
CPageBid::onButtonReleasedOutside
          (CPageBid *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  CPageBid *pCVar2;
  Cursor *pCVar3;
  long *plVar4;
  
  pCVar3 = (Cursor *)(ulong)(uint)param_3;
  if ((param_2 != (character *)0x0) &&
     ((*(long **)(this + 0x20) == (long *)0x0 ||
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 != 0)))) {
    if (*(character **)(this + 0x458) == param_2) {
      pCVar2 = this + 0x480;
      if ((char)this[0x497] < '\0') {
        pCVar2 = *(CPageBid **)pCVar2;
      }
      BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x478),*(undefined8 *)(this + 0x4a8),pCVar2,0,0,0);
    }
    if (*(character **)(this + 0x3f0) == param_2) {
      pCVar2 = this + 0x418;
      if ((char)this[0x42f] < '\0') {
        pCVar2 = *(CPageBid **)pCVar2;
      }
      BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x410),*(undefined8 *)(this + 0x440),pCVar2,0,0,0);
    }
    DlgBase::onButtonReleasedOutside
              ((char *)(this + 0x4b0),(character *)param_1,(int)param_2,pCVar3);
    this[0x749] = (CPageBid)0x0;
    FUN_1003817bc(this + 0x4b0);
    plVar4 = *(long **)(this + 0x798);
    *(undefined1 *)(*(long *)(*plVar4 + 0x18) + 0x103) = 0;
    *(undefined1 *)(*(long *)(plVar4[6] + 0x18) + 0x103) = 0;
    FUN_100380058(this + 0x818,param_1,param_2,pCVar3,param_4);
    FUN_100380058(this + 0xae8,param_1,param_2,pCVar3,param_4);
    FUN_100380058(this + 0xdb8,param_1,param_2,pCVar3,param_4);
    return;
  }
  return;
}

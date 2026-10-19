// ==== onButtonReleasedOutside @ 1001c35d8 ====

/* DlgAuction::onButtonReleasedOutside(char*, gameswf::character const*, int, RenderFX::Cursor
   const&) */

void __thiscall
DlgAuction::onButtonReleasedOutside
          (DlgAuction *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  long *plVar2;
  
  if ((param_2 != (character *)0x0) &&
     ((*(long **)(this + 0x20) == (long *)0x0 ||
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 != 0)))) {
    plVar2 = *(long **)(this + 600);
    if ((plVar2[1] != 0) && (*(char *)(plVar2[1] + 0x103) == '\x01')) {
      (**(code **)(*plVar2 + 0x60))(plVar2,param_1,param_2,param_3,param_4);
    }
    plVar2 = *(long **)(this + 0x260);
    if ((plVar2[1] != 0) && (*(char *)(plVar2[1] + 0x103) == '\x01')) {
      (**(code **)(*plVar2 + 0x60))(plVar2,param_1,param_2,param_3,param_4);
    }
    plVar2 = *(long **)(this + 0x268);
    if ((plVar2[1] != 0) && (*(char *)(plVar2[1] + 0x103) == '\x01')) {
                    /* WARNING: Could not recover jumptable at 0x0001001c36c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*plVar2 + 0x60))(plVar2,param_1,param_2,param_3,param_4);
      return;
    }
  }
  return;
}

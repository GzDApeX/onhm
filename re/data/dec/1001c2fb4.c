// ==== onClicked @ 1001c2fb4 ====

/* DlgAuction::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgAuction::onClicked(DlgAuction *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  long *plVar2;
  character *pcVar3;
  
  if ((param_2 == (character *)0x0) ||
     ((*(long **)(this + 0x20) != (long *)0x0 &&
      (iVar1 = (**(code **)(**(long **)(this + 0x20) + 0x60))(), iVar1 == 0)))) {
    return;
  }
  plVar2 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
  if (*(character **)(this + 0x2b0) == param_2) {
    if (plVar2 != (long *)0x0) {
      (**(code **)(*plVar2 + 0x88))(plVar2,0,1);
    }
                    /* WARNING: Could not recover jumptable at 0x0001001c3164. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(long *)this + 0x88))(this,0,1);
    return;
  }
  pcVar3 = *(character **)(this + 0x290);
  if ((pcVar3 == param_2) && (*(int *)(this + 0x2d0) != 0)) {
    if (plVar2 != (long *)0x0) {
      (**(code **)(*plVar2 + 0x88))(plVar2,0,1);
      pcVar3 = *(character **)(this + 0x290);
    }
    SfxUI::Play2DSfx(7,pcVar3,0);
    iVar1 = 0;
  }
  else {
    pcVar3 = *(character **)(this + 0x298);
    if ((pcVar3 == param_2) && (*(int *)(this + 0x2d0) != 1)) {
      if (plVar2 != (long *)0x0) {
        (**(code **)(*plVar2 + 0x88))(plVar2,0,1);
        pcVar3 = *(character **)(this + 0x298);
      }
      SfxUI::Play2DSfx(7,pcVar3,0);
      iVar1 = 1;
    }
    else {
      pcVar3 = *(character **)(this + 0x2a0);
      if ((pcVar3 == param_2) && (*(int *)(this + 0x2d0) != 2)) {
        if (plVar2 != (long *)0x0) {
          (**(code **)(*plVar2 + 0x88))(plVar2,0,1);
          pcVar3 = *(character **)(this + 0x2a0);
        }
        SfxUI::Play2DSfx(7,pcVar3,0);
        iVar1 = 2;
      }
      else {
        pcVar3 = *(character **)(this + 0x2a8);
        if ((pcVar3 != param_2) || (*(int *)(this + 0x2d0) == 3)) {
          plVar2 = *(long **)(this + 600);
          if ((plVar2[1] != 0) && (*(char *)(plVar2[1] + 0x103) == '\x01')) {
            (**(code **)(*plVar2 + 0x48))(plVar2,param_1,param_2,param_3,param_4);
          }
          plVar2 = *(long **)(this + 0x260);
          if ((plVar2[1] != 0) && (*(char *)(plVar2[1] + 0x103) == '\x01')) {
            (**(code **)(*plVar2 + 0x48))(plVar2,param_1,param_2,param_3,param_4);
          }
          plVar2 = *(long **)(this + 0x268);
          if (plVar2[1] == 0) {
            return;
          }
          if (*(char *)(plVar2[1] + 0x103) != '\x01') {
            return;
          }
                    /* WARNING: Could not recover jumptable at 0x0001001c3110. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (**(code **)(*plVar2 + 0x48))(plVar2,param_1,param_2,param_3,param_4);
          return;
        }
        if (plVar2 != (long *)0x0) {
          (**(code **)(*plVar2 + 0x88))(plVar2,0,1);
          pcVar3 = *(character **)(this + 0x2a8);
        }
        SfxUI::Play2DSfx(7,pcVar3,0);
        iVar1 = 3;
      }
    }
  }
  ShowPage(this,iVar1);
  return;
}

// ==== onPressed @ 10024ff94 ====

/* DlgLeaderBoard::onPressed(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgLeaderBoard::onPressed
          (DlgLeaderBoard *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  character *pcVar1;
  long lVar2;
  
  pcVar1 = *(character **)(this + 0x2f0);
  if (param_2 != pcVar1) {
    pcVar1 = *(character **)(this + 0x358);
    if (param_2 != pcVar1) {
      lVar2 = 0;
      do {
        pcVar1 = *(character **)(*(long *)(this + 0x260) + lVar2 + 0x48);
        if ((param_2 == pcVar1) ||
           (pcVar1 = *(character **)(*(long *)(this + 0x260) + lVar2 + 0x50), param_2 == pcVar1)) {
          if (param_2 != (character *)0x0) {
            (**(code **)(*(long *)pcVar1 + 0x2a0))(pcVar1,1);
          }
        }
        else if (pcVar1 != (character *)0x0) {
          pcVar1[0x103] = (character)0x0;
        }
        lVar2 = lVar2 + 0x70;
      } while (lVar2 != 0x460);
      ScrollCycle::onPressed(*(ScrollCycle **)(this + 0x228),param_1,param_2,param_3,param_4);
      return;
    }
    if (param_2 == (character *)0x0) {
      return;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000100250074. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)pcVar1 + 0x2a0))(pcVar1,1);
  return;
}

// ==== onReleased @ 10025008c ====

/* DlgLeaderBoard::onReleased(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgLeaderBoard::onReleased(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  long *plVar1;
  long *plVar2;
  long lVar3;
  
  plVar2 = (long *)(ulong)(uint)param_3;
  plVar1 = *(long **)(param_1 + 0x2f0);
  if (plVar2 != plVar1) {
    plVar1 = *(long **)(param_1 + 0x358);
    if (plVar2 != plVar1) {
      lVar3 = 0;
      do {
        plVar1 = *(long **)(*(long *)(param_1 + 0x260) + lVar3 + 0x48);
        if (plVar2 == plVar1) {
          if (plVar2 != (long *)0x0) goto LAB_1002500d8;
        }
        else {
          plVar1 = *(long **)(*(long *)(param_1 + 0x260) + lVar3 + 0x50);
          if (plVar2 == plVar1 && plVar1 != (long *)0x0) {
LAB_1002500d8:
            (**(code **)(*plVar1 + 0x2a0))(plVar1,0);
          }
        }
        lVar3 = lVar3 + 0x70;
        if (lVar3 == 0x460) {
          ScrollCycle::onReleased(*(char **)(param_1 + 0x228),param_2,param_3,param_4);
          return;
        }
      } while( true );
    }
    if (plVar2 == (long *)0x0) {
      return;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000100250164. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*plVar1 + 0x2a0))(plVar1,0);
  return;
}

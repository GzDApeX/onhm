// ==== onReleased @ 10020c9e0 ====

/* DlgDailyBonus::onReleased(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgDailyBonus::onReleased(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  long lVar1;
  uint uVar2;
  ulong uVar3;
  int local_24;
  
  local_24 = -1;
  *(undefined1 *)(*(long *)(param_1 + 0x2b8) + 0x103) = 0;
  uVar2 = CheckEnabledItemIndexType
                    ((DlgDailyBonus *)param_1,(character *)(ulong)(uint)param_3,&local_24,true);
  if (uVar2 != 0xffffffff) {
    if (local_24 < 1) {
      lVar1 = (ulong)uVar2 * 8 + 600;
    }
    else {
      if (uVar2 == 6) {
        uVar3 = 6;
      }
      else {
        uVar3 = (ulong)uVar2;
        (**(code **)(**(long **)(param_1 + (ulong)uVar2 * 8 + 0x398) + 0x2a0))
                  (*(long **)(param_1 + (ulong)uVar2 * 8 + 0x398),0);
      }
      lVar1 = uVar3 * 8 + 0x330;
    }
    (**(code **)(**(long **)(param_1 + lVar1) + 0x2a0))(*(long **)(param_1 + lVar1),0);
  }
  return;
}

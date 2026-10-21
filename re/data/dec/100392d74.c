// ==== UpdateRewardDisplay @ 100392d74 ====

/* CRandDungeonDlg::UpdateRewardDisplay() */

void __thiscall CRandDungeonDlg::UpdateRewardDisplay(CRandDungeonDlg *this)

{
  long lVar1;
  int local_40;
  int iStack_3c;
  undefined1 local_2c;
  undefined4 local_28;
  undefined4 uStack_24;
  
  CRandDungeon::GetDunInfoGivenSpecMap
            ((CRandDungeon *)&IGM::s_randDungeon,*(undefined4 *)(this + 0x1d0),&local_40);
  if (-1 < (int)*(uint *)(this + 0x1c8)) {
    if (*(uint *)(this + 0x1c8) < 2) {
      lVar1 = *(long *)(this + 0xa0);
    }
    else {
      lVar1 = *(long *)(this + 0xa0);
      if (local_40 != -1 || iStack_3c != -1) {
        if ((lVar1 != 0) && (*(long *)(this + 0xa8) != 0)) {
          *(undefined1 *)(*(long *)(this + 0xa8) + 0x103) = 1;
        }
        FUN_100392e20(this + 0xa0,local_2c,local_28,uStack_24,0,0);
        return;
      }
    }
    if ((lVar1 != 0) && (*(long *)(this + 0xa8) != 0)) {
      *(undefined1 *)(*(long *)(this + 0xa8) + 0x103) = 1;
    }
  }
  return;
}

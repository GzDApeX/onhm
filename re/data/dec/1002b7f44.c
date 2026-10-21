// ==== ShowMountSkill @ 1002b7f44 ====

/* DlgShortcutBar::ShowMountSkill(bool, unsigned int) */

void __thiscall DlgShortcutBar::ShowMountSkill(DlgShortcutBar *this,bool param_1,uint param_2)

{
  long lVar1;
  long lVar2;
  ulong uVar3;
  undefined4 uVar4;
  undefined1 uVar5;
  
  lVar1 = *(long *)(this + 0x518);
  if ((lVar1 != 0) &&
     (lVar2 = *(long *)(this + 0x670), 0x24f < (ulong)(*(long *)(this + 0x678) - lVar2))) {
    if (param_1) {
      if (param_2 == 0) {
        return;
      }
      uVar3 = (ulong)param_2;
      uVar4 = 1;
      uVar5 = 1;
    }
    else {
      uVar3 = 0;
      uVar4 = 0;
      uVar5 = 0;
    }
    *(ulong *)(lVar2 + 0x248) = uVar3;
    *(undefined4 *)(lVar2 + 0x240) = uVar4;
    *(undefined1 *)(lVar1 + 0x103) = uVar5;
  }
  return;
}

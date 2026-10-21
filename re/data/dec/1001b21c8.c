// ==== displayCallback @ 1001b21c8 ====

/* DlgAchievement::displayCallback(int, int, long) */

void __thiscall
DlgAchievement::displayCallback(DlgAchievement *this,int param_1,int param_2,long param_3)

{
  int iVar1;
  
  iVar1 = (int)param_3;
  if (iVar1 - 0x29U < 7) {
    AchElement::DisplayCallbackIcon
              ((AchElement *)(*(long *)(this + 600) + (ulong)(iVar1 - 0x29U) * 0x50),
               *(character **)(*(long *)(this + 0x228) + 0x48));
    return;
  }
  if (iVar1 - 0x30U < 3) {
    AchDesc::DisplayCallbackReward
              ((int)this + 0x298,param_1,(character *)(ulong)(uint)param_2,
               (int)*(undefined8 *)(*(long *)(this + 0x6a0) + 0xd8));
    return;
  }
  if (iVar1 - 0x33U < 10) {
    AchDesc::DisplayCallBackIcon
              ((AchDesc *)(this + 0x298),*(character **)(*(long *)(this + 0x6a0) + 0xd8),
               iVar1 - 0x33U);
    return;
  }
  return;
}

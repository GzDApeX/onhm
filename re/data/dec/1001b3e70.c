// ==== AddAchievement @ 1001b3e70 ====

/* DlgAchievementHint::AddAchievement(Achievement&) */

void __thiscall DlgAchievementHint::AddAchievement(DlgAchievementHint *this,Achievement *param_1)

{
  long lVar1;
  void *pvVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  
  pvVar2 = *(void **)(this + 0x280);
  if (pvVar2 < *(void **)(this + 0x288)) {
    _memcpy(pvVar2,param_1,0x150);
    if ((char)param_1[0x167] < '\0') {
      FUN_10000f614((long)pvVar2 + 0x150,*(undefined8 *)(param_1 + 0x150),
                    *(undefined8 *)(param_1 + 0x158));
    }
    else {
      uVar4 = *(undefined8 *)(param_1 + 0x158);
      uVar3 = *(undefined8 *)(param_1 + 0x150);
      *(undefined8 *)((long)pvVar2 + 0x160) = *(undefined8 *)(param_1 + 0x160);
      *(undefined8 *)((long)pvVar2 + 0x158) = uVar4;
      *(undefined8 *)((long)pvVar2 + 0x150) = uVar3;
    }
    uVar4 = *(undefined8 *)(param_1 + 0x170);
    uVar3 = *(undefined8 *)(param_1 + 0x168);
    uVar6 = *(undefined8 *)(param_1 + 0x180);
    uVar5 = *(undefined8 *)(param_1 + 0x178);
    uVar7 = *(undefined8 *)(param_1 + 0x185);
    *(undefined8 *)((long)pvVar2 + 0x18d) = *(undefined8 *)(param_1 + 0x18d);
    *(undefined8 *)((long)pvVar2 + 0x185) = uVar7;
    *(undefined8 *)((long)pvVar2 + 0x170) = uVar4;
    *(undefined8 *)((long)pvVar2 + 0x168) = uVar3;
    *(undefined8 *)((long)pvVar2 + 0x180) = uVar6;
    *(undefined8 *)((long)pvVar2 + 0x178) = uVar5;
    lVar1 = (long)pvVar2 + 0x198;
    *(long *)(this + 0x280) = lVar1;
  }
  else {
    lVar1 = FUN_10013677c(this + 0x278,param_1);
  }
  *(long *)(this + 0x280) = lVar1;
  return;
}

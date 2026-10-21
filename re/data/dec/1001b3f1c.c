// ==== AddAchievement @ 1001b3f1c ====

/* DlgAchievementHint::AddAchievement(int) */

void __thiscall DlgAchievementHint::AddAchievement(DlgAchievementHint *this,int param_1)

{
  CTableCache *pCVar1;
  long lVar2;
  void *pvVar3;
  int local_1c8 [84];
  void *local_78;
  undefined8 uStack_70;
  undefined7 local_68;
  char cStack_61;
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined5 uStack_48;
  undefined3 local_43;
  undefined5 uStack_40;
  undefined8 uStack_3b;
  
  pCVar1 = DatabaseMgr::GetTable<Achievement>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  if (pCVar1 != (CTableCache *)0x0) {
    Achievement::Achievement((Achievement *)local_1c8);
    (**(code **)(*(long *)pCVar1 + 0x18))(pCVar1,param_1,local_1c8);
    if (local_1c8[0] != 0) {
      pvVar3 = *(void **)(this + 0x280);
      if (pvVar3 < *(void **)(this + 0x288)) {
        _memcpy(pvVar3,local_1c8,0x150);
        if (cStack_61 < '\0') {
          FUN_10000f614((long)pvVar3 + 0x150,local_78,uStack_70);
        }
        else {
          *(ulong *)((long)pvVar3 + 0x160) = CONCAT17(cStack_61,local_68);
          *(undefined8 *)((long)pvVar3 + 0x158) = uStack_70;
          *(void **)((long)pvVar3 + 0x150) = local_78;
        }
        *(undefined8 *)((long)pvVar3 + 0x18d) = uStack_3b;
        *(ulong *)((long)pvVar3 + 0x185) = CONCAT53(uStack_40,local_43);
        *(undefined8 *)((long)pvVar3 + 0x170) = uStack_58;
        *(undefined8 *)((long)pvVar3 + 0x168) = local_60;
        *(ulong *)((long)pvVar3 + 0x180) = CONCAT35(local_43,uStack_48);
        *(undefined8 *)((long)pvVar3 + 0x178) = uStack_50;
        lVar2 = (long)pvVar3 + 0x198;
        *(long *)(this + 0x280) = lVar2;
      }
      else {
        lVar2 = FUN_10013677c(this + 0x278,local_1c8);
      }
      *(long *)(this + 0x280) = lVar2;
    }
    if (cStack_61 < '\0') {
      operator_delete(local_78);
    }
  }
  return;
}

// ==== UseItem @ 100113354 ====

/* Hero::UseItem(int) */

undefined8 __thiscall Hero::UseItem(Hero *this,int param_1)

{
  undefined8 uVar1;
  long lVar2;
  SpellCastTarget aSStack_38 [24];
  
  if ((uint)param_1 < 0x1d1) {
    lVar2 = *(long *)(*(long *)(this + 0x8900) + (ulong)(uint)param_1 * 8 + 0x70);
    if (lVar2 == 0) {
      uVar1 = 0x6004;
    }
    else {
      SpellCastTarget::SpellCastTarget(aSStack_38,*(ulonglong *)(this + 0x508));
      DlgItemInfo::SendUseItemRequest
                (*(DlgItemInfo **)(*(long *)PTR_s_instance_100f7db78 + 800),*(int *)(lVar2 + 0x20),
                 *(ulonglong *)(lVar2 + 8),aSStack_38);
      uVar1 = 0x6000;
    }
    return uVar1;
  }
  return 0x6004;
}

// ==== RideOnMount @ 10011b658 ====

/* Hero::RideOnMount(bool) */

undefined8 Hero::RideOnMount(bool param_1)

{
  undefined4 uVar1;
  int iVar2;
  ulong uVar3;
  undefined8 uVar4;
  long *plVar5;
  CTableCache *pCVar6;
  long lVar7;
  DlgShortcutBar *this;
  
  uVar3 = (ulong)param_1;
  uVar4 = Player::RideOnMount(param_1);
  if ((int)uVar4 != 0) {
    if (*(Model **)(uVar3 + 0x88) != (Model *)0x0) {
      uVar1 = Model::GetAnimLength(*(Model **)(uVar3 + 0x88),"run_normal");
      *(undefined4 *)(uVar3 + 0x8874) = uVar1;
      iVar2 = Model::GetAnimLength(*(Model **)(uVar3 + 0x88),"walk_backward");
      *(int *)(uVar3 + 0x8878) = iVar2 / 2;
      if (_g_bIsIphone5S == '\x01') {
        plVar5 = *(long **)(*(long *)(uVar3 + 0x88) + 0x80);
        (**(code **)(*plVar5 + 0x1c8))(plVar5,1);
      }
    }
    lVar7 = *(long *)(uVar3 + 0xa8);
    if (*(int *)(lVar7 + 0x38) != 0) {
      pCVar6 = DatabaseMgr::GetTable<SpellPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      (**(code **)(*(long *)pCVar6 + 0x18))
                (pCVar6,*(undefined4 *)(*(long *)(uVar3 + 0xa8) + 0x38),uVar3 + 0x8a60);
      lVar7 = *(long *)(uVar3 + 0xa8);
    }
    if (((*(uint *)(lVar7 + 0x38) != 0) &&
        (*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0)) &&
       (this = *(DlgShortcutBar **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x2a0),
       this != (DlgShortcutBar *)0x0)) {
      DlgShortcutBar::ShowMountSkill(this,true,*(uint *)(lVar7 + 0x38));
    }
  }
  return uVar4;
}

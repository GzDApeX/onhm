// ==== RefreshPersonalLootUI @ 10026439c ====

/* RefreshPersonalLootUI(bool) */

void RefreshPersonalLootUI(bool param_1)

{
  int iVar1;
  ulonglong uVar2;
  ulong uVar3;
  long lVar4;
  DlgLoot *this;
  DlgPersonalLoot *this_00;
  
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  if ((lVar4 != 0) && (*(char *)(lVar4 + 0x7fc) == '\x01')) {
    this_00 = *(DlgPersonalLoot **)(lVar4 + 0x5f8);
    this = *(DlgLoot **)(lVar4 + 0x2d0);
    if (this_00 != (DlgPersonalLoot *)0x0) {
      DlgPersonalLoot::Refresh(this_00,param_1);
    }
    uVar2 = PersonalLoot::Current();
    lVar4 = PersonalLoot::Find(uVar2);
    if ((this != (DlgLoot *)0x0) && (iVar1 = PersonalLoot::KeepPublic(uVar2), iVar1 != 0)) {
      if (*(ulonglong *)(this + 0xd8) != uVar2) {
        DlgLoot::setupItems(this,(Item *)0x0,(int *)0x0,0,uVar2,0);
      }
      DlgLoot::RefreshPersonalEntry(this);
      iVar1 = PersonalLoot::AllowPublicReveal();
      if ((((iVar1 != 0) && (uVar3 = (**(code **)(*(long *)this + 0xa0))(this), (uVar3 & 1) == 0))
          && ((this_00 == (DlgPersonalLoot *)0x0 ||
              (uVar3 = (**(code **)(*(long *)this_00 + 0xa0))(this_00), (uVar3 & 1) == 0)))) &&
         ((lVar4 == 0 || (*(char *)(lVar4 + 0x20) != '\x02')))) {
        lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        if (lVar4 != 0) {
          StateManager::SetState(*(StateManager **)(lVar4 + 0x498),0x70,0);
        }
                    /* WARNING: Could not recover jumptable at 0x0001002644c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(*(long *)this + 0x88))(this,1,1);
        return;
      }
    }
  }
  return;
}

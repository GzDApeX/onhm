// ==== DoUpgradeStorage @ 1002ce9f0 ====

/* DlgStorageBox::DoUpgradeStorage(void*, ItemStorageUpgrade*) */

void __thiscall
DlgStorageBox::DoUpgradeStorage(DlgStorageBox *this,void *param_1,ItemStorageUpgrade *param_2)

{
  undefined *puVar1;
  uint uVar2;
  STOREM *this_00;
  char *pcVar3;
  Hero *pHVar4;
  DlgStore *pDVar5;
  char acStack_b8 [128];
  long local_38;
  
  puVar1 = PTR_s_instance_100f7dbe0;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (*(int *)param_1 == 2) {
    if (*(int *)(param_2 + 0x10) == 5) {
      uVar2 = DlgStore::s_heroStone & ((int)DlgStore::s_heroStone >> 0x1f ^ 0xffffffffU);
    }
    else {
      uVar2 = Hero::GetMoney();
    }
    if (uVar2 < *(uint *)(param_2 + 0x14)) {
      if (*(long *)PTR_s_instance_100f7dba0 == 0) {
        this_00 = operator_new(0x6f8);
        STOREM::STOREM(this_00);
        (**(code **)(*(long *)this_00 + 0x10))(this_00,0);
        pDVar5 = *(DlgStore **)(this_00 + 0x240);
      }
      else {
        pDVar5 = *(DlgStore **)(*(long *)PTR_s_instance_100f7dba0 + 0x240);
      }
      if (pDVar5 != (DlgStore *)0x0) {
        if (*(int *)(param_2 + 0x10) == 5) {
          pcVar3 = (char *)CStringManager::GetString(0x8cf);
          _sprintf(acStack_b8,pcVar3);
          DlgStore::ShowMsgToOpenStore(pDVar5,acStack_b8,2);
        }
        else {
          pHVar4 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar1);
          Hero::GetMoney(pHVar4,0);
          pcVar3 = (char *)CStringManager::GetString(0x2093);
          _sprintf(acStack_b8,pcVar3);
          DlgStore::ShowMsgToOpenStore(pDVar5,acStack_b8,3);
        }
      }
    }
    else {
      *(undefined4 *)(this + 0x268) = *(undefined4 *)(*(long *)(this + 600) + 0x58);
      *(undefined4 *)(this + 0x26c) = *(undefined4 *)(*(long *)(this + 0x260) + 0x58);
      CGameSession::SendItemStorageUpgrade
                (*(CGameSession **)PTR_s_instance_100f7da70,*(undefined4 *)(param_2 + 4),
                 *(undefined4 *)(param_2 + 0xc),*(undefined4 *)(param_2 + 8));
    }
  }
  else if (param_2 == (ItemStorageUpgrade *)0x0) goto LAB_1002ceb9c;
  operator_delete(param_2);
LAB_1002ceb9c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

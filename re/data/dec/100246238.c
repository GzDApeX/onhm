// ==== SendUseItemRequest @ 100246238 ====

/* DlgItemInfo::SendUseItemRequest(int, unsigned long long, SpellCastTarget&) */

void __thiscall
DlgItemInfo::SendUseItemRequest
          (DlgItemInfo *this,int param_1,ulonglong param_2,SpellCastTarget *param_3)

{
  bool bVar1;
  undefined *puVar2;
  long lVar3;
  Item *this_00;
  ulong uVar4;
  undefined8 *puVar5;
  char *pcVar6;
  undefined8 uVar7;
  int *piVar8;
  undefined8 in_stack_fffffffffffffed0;
  char acStack_e8 [128];
  long local_68;
  
  puVar2 = PTR_s_instance_100f7dbe0;
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  this_00 = (Item *)ItemStorage::GetItemByGuid(*(ItemStorage **)(lVar3 + 0x8900),param_2);
  if ((this_00 != (Item *)0x0) && (lVar3 = Item::GetProto(this_00), lVar3 != 0)) {
    uVar4 = Item::IsBinded(this_00);
    if (((uVar4 & 1) == 0) && (lVar3 = Item::GetProto(this_00), *(int *)(lVar3 + 0x118) == 3)) {
      puVar5 = operator_new(0x38);
      *puVar5 = &PTR_FUN_100e84338;
      puVar5[1] = SendUseItemCallback;
      puVar5[2] = 0;
      puVar5[3] = this;
      *(int *)(puVar5 + 4) = param_1;
      puVar5[5] = param_2;
      puVar5[6] = param_3;
      lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
      if (lVar3 != 0) {
        pcVar6 = (char *)CStringManager::GetString(0x551);
        uVar7 = Item::GetName(this_00);
        _sprintf(acStack_e8,pcVar6);
        in_stack_fffffffffffffed0 = CONCAT62((uint6)((ulong)uVar7 >> 0x10) & 0xffffffffff00,1);
        DlgMsgBox::ShowMsg(lVar3,acStack_e8,puVar5,6,2,0,0,0,in_stack_fffffffffffffed0,"","",0,0x10,
                           DAT_100fe88a0,DAT_100fe88a0,0);
      }
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    piVar8 = (int *)Item::GetProto(this_00);
    if (*piVar8 == 0x1840) {
      uVar4 = BusinessSkillData::isHaveUniqueBS(*(BusinessSkillData **)PTR_s_instance_100f7db40);
      if ((uVar4 & 1) == 0) {
        ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
        pcVar6 = (char *)CStringManager::GetString(0x2068);
        Hero::ReportError(pcVar6,0);
      }
      else {
        puVar5 = operator_new(0x38);
        *puVar5 = &PTR_FUN_100e84338;
        puVar5[1] = SendUseItemCallback;
        puVar5[2] = 0;
        puVar5[3] = this;
        *(int *)(puVar5 + 4) = param_1;
        puVar5[5] = param_2;
        puVar5[6] = param_3;
        lVar3 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
        if (lVar3 != 0) {
          uVar7 = CStringManager::GetString(0x5c9);
          DlgMsgBox::ShowMsg(lVar3,uVar7,puVar5,6,2,0,0,0,
                             CONCAT62((uint6)((ulong)in_stack_fffffffffffffed0 >> 0x10) &
                                      0xffffffffff00,1),"","",0,0x10,DAT_100fe88a0,DAT_100fe88a0,0);
        }
      }
    }
    else if (bVar1) {
      CGameSession::SendUseItem(*(CGameSession **)PTR_s_instance_100f7da70,param_1,param_2,param_3);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

// ==== Update @ 100229afc ====

/* DlgGuildList::Update(int) */

void DlgGuildList::Update(int param_1)

{
  char cVar1;
  uint uVar2;
  ulong uVar3;
  long lVar4;
  char *pcVar5;
  long *plVar6;
  char *pcVar7;
  long lVar8;
  long lVar9;
  undefined8 local_78 [4];
  long local_58;
  
  uVar3 = (ulong)(uint)param_1;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar4 != 0) {
    local_78[0] = CStringManager::GetString(0x32b);
    local_78[1] = CStringManager::GetString(0x32c);
    local_78[2] = CStringManager::GetString(0x32d);
    local_78[3] = CStringManager::GetString(0x32e);
    lVar9 = 0;
    lVar8 = 0;
    do {
      uVar2 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(uVar3 + 0x228),(int)lVar8);
      if (-1 < (int)uVar2) {
        pcVar7 = (char *)(uVar3 + 0x2c8 + (ulong)uVar2 * 0x58);
        uVar2 = *(uint *)(pcVar7 + 0x30);
        if (2 < uVar2) {
          uVar2 = 3;
        }
        plVar6 = (long *)(lVar4 + 0x2b90 + (ulong)uVar2 * 0x20);
        if (*(char *)((long)plVar6 + 0x17) < '\0') {
          plVar6 = (long *)*plVar6;
          cVar1 = *(char *)plVar6;
        }
        else {
          cVar1 = (char)*plVar6;
        }
        if (cVar1 == '\0') {
          plVar6 = (long *)local_78[uVar2];
        }
        pcVar5 = pcVar7;
        if (pcVar7[0x17] < '\0') {
          pcVar5 = *(char **)pcVar7;
        }
        Guild_UI::gud_InfoRow::SetInfo
                  ((gud_InfoRow *)(*(long *)(uVar3 + 0x278) + lVar9),pcVar5,(uint)(byte)pcVar7[0x35]
                   ,(uint)(byte)pcVar7[0x44],(char *)plVar6,(bool)pcVar7[0x3c]);
      }
      lVar8 = lVar8 + 1;
      lVar9 = lVar9 + 0x38;
    } while (lVar8 != 8);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

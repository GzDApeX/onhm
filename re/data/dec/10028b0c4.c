// ==== onReleased @ 10028b0c4 ====

/* DlgPVPTopList::onReleased(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgPVPTopList::onReleased(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined *puVar4;
  bool bVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  ulong uVar10;
  character *pcVar11;
  CallbackFuncBase *pCVar12;
  long *plVar13;
  int *piVar14;
  
  puVar4 = PTR_s_instance_100f7dbe8;
  uVar10 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
  if ((uVar10 & 1) == 0) {
    pcVar11 = *(character **)(param_1 + 0x368);
    if ((character *)(ulong)(uint)param_3 == pcVar11) {
                    /* WARNING: Could not recover jumptable at 0x00010028b184. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)pcVar11 + 0x2a0))(pcVar11,0);
      return;
    }
    ScrollCycle::onReleased(*(char **)(param_1 + 0x228),param_2,param_3,param_4);
    iVar6 = ScrollCycle::IsMaskReleasedOrRelOutside
                      (*(ScrollCycle **)(param_1 + 0x228),(character *)(ulong)(uint)param_3);
    if (iVar6 != 0) {
      if (*(int *)(param_1 + 600) == 0) {
        plVar13 = &DAT_100fd75f0;
        piVar14 = &DAT_100fd75e8;
      }
      else {
        if (*(int *)(param_1 + 600) != 2) {
          return;
        }
        plVar13 = &DAT_100fd7608;
        piVar14 = &DAT_100fd75ec;
      }
      iVar6 = *piVar14;
      iVar3 = iVar6 + (int)(plVar13[1] - *plVar13 >> 3) * -0x49249249;
      uVar7 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),0);
      uVar2 = uVar7;
      if (0x7fffffff < uVar7) {
        uVar2 = 0xffffffff;
      }
      bVar5 = iVar6 <= (int)uVar7 && (int)uVar7 < iVar3 || (int)uVar7 < 0;
      uVar8 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),1);
      uVar9 = uVar8;
      if (uVar2 <= uVar8) {
        uVar9 = uVar2;
      }
      uVar1 = uVar8;
      if (-1 < (int)uVar7) {
        uVar1 = uVar9;
      }
      if ((uVar8 & 0x80000000) == 0) {
        bVar5 = (iVar6 <= (int)uVar8 && (int)uVar8 < iVar3) && bVar5;
        uVar2 = uVar1;
      }
      uVar9 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),2);
      uVar7 = uVar9;
      if (uVar2 <= uVar9) {
        uVar7 = uVar2;
      }
      uVar8 = uVar9;
      if (-1 < (int)uVar2) {
        uVar8 = uVar7;
      }
      if ((uVar9 & 0x80000000) == 0) {
        bVar5 = (bool)((iVar6 <= (int)uVar9 && (int)uVar9 < iVar3) & bVar5);
        uVar2 = uVar8;
      }
      uVar9 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),3);
      uVar7 = uVar9;
      if (uVar2 <= uVar9) {
        uVar7 = uVar2;
      }
      uVar8 = uVar9;
      if (-1 < (int)uVar2) {
        uVar8 = uVar7;
      }
      if ((uVar9 & 0x80000000) == 0) {
        bVar5 = (bool)((iVar6 <= (int)uVar9 && (int)uVar9 < iVar3) & bVar5);
        uVar2 = uVar8;
      }
      uVar9 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),4);
      uVar7 = uVar9;
      if (uVar2 <= uVar9) {
        uVar7 = uVar2;
      }
      uVar8 = uVar9;
      if (-1 < (int)uVar2) {
        uVar8 = uVar7;
      }
      if ((uVar9 & 0x80000000) == 0) {
        bVar5 = (bool)((iVar6 <= (int)uVar9 && (int)uVar9 < iVar3) & bVar5);
        uVar2 = uVar8;
      }
      uVar9 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),5);
      uVar7 = uVar9;
      if (uVar2 <= uVar9) {
        uVar7 = uVar2;
      }
      uVar8 = uVar9;
      if (-1 < (int)uVar2) {
        uVar8 = uVar7;
      }
      if ((uVar9 & 0x80000000) == 0) {
        bVar5 = (bool)((iVar6 <= (int)uVar9 && (int)uVar9 < iVar3) & bVar5);
        uVar2 = uVar8;
      }
      uVar9 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),6);
      uVar7 = uVar9;
      if (uVar2 <= uVar9) {
        uVar7 = uVar2;
      }
      uVar8 = uVar9;
      if (-1 < (int)uVar2) {
        uVar8 = uVar7;
      }
      if ((uVar9 & 0x80000000) == 0) {
        bVar5 = (bool)((iVar6 <= (int)uVar9 && (int)uVar9 < iVar3) & bVar5);
        uVar2 = uVar8;
      }
      uVar9 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),7);
      uVar7 = uVar9;
      if (uVar2 <= uVar9) {
        uVar7 = uVar2;
      }
      uVar8 = uVar9;
      if (-1 < (int)uVar2) {
        uVar8 = uVar7;
      }
      if ((uVar9 & 0x80000000) == 0) {
        bVar5 = (bool)((iVar6 <= (int)uVar9 && (int)uVar9 < iVar3) & bVar5);
        uVar2 = uVar8;
      }
      if ((!bVar5) && (-1 < (int)uVar2)) {
        iVar6 = 0;
        if (6 < uVar2) {
          iVar6 = uVar2 - 7;
        }
        uVar10 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)puVar4);
        if ((uVar10 & 1) == 0) {
          pCVar12 = operator_new(0x28);
          *(undefined ***)pCVar12 = &PTR_FUN_100e881a0;
          *(code **)(pCVar12 + 8) = CallbackPVPListOverTime;
          *(undefined8 *)(pCVar12 + 0x10) = 0;
          *(char **)(pCVar12 + 0x18) = param_1;
          *(undefined4 *)(pCVar12 + 0x20) = 0;
          UIWaitMgr::StartWait
                    (*(UIWaitMgr **)puVar4,(long)param_1,20000,"",(character *)0x0,
                     (CallbackFuncBase *)0x0,pCVar12,(CallbackFuncBase *)0x0,true);
        }
        CGameSession::SendArenaGetTopPlayerData
                  (*(CGameSession **)PTR_s_instance_100f7da70,*(int *)(param_1 + 600),iVar6,0x14);
        return;
      }
    }
  }
  return;
}

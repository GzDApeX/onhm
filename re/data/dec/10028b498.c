// ==== onClicked @ 10028b498 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgPVPTopList::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgPVPTopList::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int *piVar1;
  int *piVar2;
  long *plVar3;
  long *plVar4;
  void *pvVar5;
  undefined *puVar6;
  ulong uVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  CallbackFuncBase *pCVar10;
  int iVar11;
  ulong uVar12;
  DlgMsgInput *pDVar13;
  CGameSession *pCVar14;
  long lVar15;
  long lVar16;
  void *local_80;
  undefined8 uStack_78;
  long local_70;
  void *local_60;
  undefined8 uStack_58;
  long local_50;
  
  puVar6 = PTR_s_instance_100f7dbe8;
  uVar12 = (ulong)(uint)param_3;
  uVar7 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
  if ((uVar7 & 1) == 0) {
    if (uVar12 == *(ulong *)(param_1 + 0x368)) {
      DlgBase::Show((DlgBase *)param_1,false,true);
      Reset((DlgPVPTopList *)param_1);
      return;
    }
    if (uVar12 == *(ulong *)(param_1 + 0x2d0)) {
      pDVar13 = *(DlgMsgInput **)(*(long *)PTR_s_instance_100f7db78 + 0x430);
      if (pDVar13 != (DlgMsgInput *)0x0) {
        puVar8 = operator_new(0x20);
        *puVar8 = &PTR_FUN_100e881e8;
        puVar8[1] = MessageInputCallback;
        puVar8[2] = 0;
        puVar8[3] = param_1;
        uVar9 = CStringManager::GetString(0x675);
        DlgMsgInput::StartInput(pDVar13,uVar9,ram0x000100feb0e8,puVar8,0xc,0);
        return;
      }
    }
    else {
      if (uVar12 == *(ulong *)(param_1 + 0x380)) {
        param_1[600] = '\0';
        param_1[0x259] = '\0';
        param_1[0x25a] = '\0';
        param_1[0x25b] = '\0';
        ScrollCycle::Reset(*(ScrollCycle **)(param_1 + 0x228));
        iVar11 = *(int *)(param_1 + 600);
        *(bool *)(*(long *)(param_1 + 0x380) + 0x103) = iVar11 != 0;
        *(bool *)(*(long *)(param_1 + 0x388) + 0x103) = iVar11 == 0;
        piVar1 = &DAT_100fd75e8;
        piVar2 = &DAT_100fd75e0;
        plVar3 = &DAT_100fd75f0;
        plVar4 = &DAT_100fd75f8;
        if (iVar11 != 0) {
          piVar1 = &DAT_100fd75ec;
          piVar2 = &DAT_100fd75e4;
          plVar3 = &DAT_100fd7608;
          plVar4 = &DAT_100fd7610;
        }
        lVar15 = *plVar3;
        lVar16 = *plVar4;
        iVar11 = *piVar1;
        ScrollCycle::SetItems(*(ScrollCycle **)(param_1 + 0x228),*piVar2);
        if (iVar11 < 1) {
          iVar11 = 0;
        }
        else {
          iVar11 = iVar11 + ((int)((ulong)(lVar16 - lVar15) >> 3) * -0x49249249) / 2;
          if (iVar11 < 4) {
            iVar11 = 3;
          }
          iVar11 = iVar11 + -3;
        }
        ScrollCycle::SetCurTopOrLeftIndex(*(ScrollCycle **)(param_1 + 0x228),iVar11);
        uVar7 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)puVar6);
        if ((uVar7 & 1) == 0) {
          pCVar10 = operator_new(0x28);
          *(undefined ***)pCVar10 = &PTR_FUN_100e881a0;
          *(code **)(pCVar10 + 8) = CallbackPVPListOverTime;
          *(undefined8 *)(pCVar10 + 0x10) = 0;
          *(char **)(pCVar10 + 0x18) = param_1;
          *(undefined4 *)(pCVar10 + 0x20) = 0;
          UIWaitMgr::StartWait
                    (*(UIWaitMgr **)puVar6,(long)param_1,20000,"",(character *)0x0,
                     (CallbackFuncBase *)0x0,pCVar10,(CallbackFuncBase *)0x0,true);
        }
        puVar6 = PTR_s_instance_100f7da70;
        CGameSession::SendArenaGetTopPlayerData(*(CGameSession **)PTR_s_instance_100f7da70,0,0,0x14)
        ;
        pCVar14 = *(CGameSession **)puVar6;
        if (param_1[0x2f7] < '\0') {
          FUN_10000f614(&local_60,*(undefined8 *)(param_1 + 0x2e0),*(undefined8 *)(param_1 + 0x2e8))
          ;
        }
        else {
          uStack_58 = *(undefined8 *)(param_1 + 0x2e8);
          local_60 = *(void **)(param_1 + 0x2e0);
          local_50 = *(long *)(param_1 + 0x2f0);
        }
        CGameSession::SendArenaGetSearchFromTopList(pCVar14,&local_60,0);
        pvVar5 = local_60;
        lVar15 = local_50;
      }
      else {
        if (uVar12 != *(ulong *)(param_1 + 0x388)) {
          return;
        }
        param_1[600] = '\x02';
        param_1[0x259] = '\0';
        param_1[0x25a] = '\0';
        param_1[0x25b] = '\0';
        ScrollCycle::Reset(*(ScrollCycle **)(param_1 + 0x228));
        iVar11 = *(int *)(param_1 + 600);
        *(bool *)(*(long *)(param_1 + 0x380) + 0x103) = iVar11 != 0;
        *(bool *)(*(long *)(param_1 + 0x388) + 0x103) = iVar11 == 0;
        piVar1 = &DAT_100fd75e8;
        piVar2 = &DAT_100fd75e0;
        plVar3 = &DAT_100fd75f0;
        plVar4 = &DAT_100fd75f8;
        if (iVar11 != 0) {
          piVar1 = &DAT_100fd75ec;
          piVar2 = &DAT_100fd75e4;
          plVar3 = &DAT_100fd7608;
          plVar4 = &DAT_100fd7610;
        }
        lVar15 = *plVar3;
        lVar16 = *plVar4;
        iVar11 = *piVar1;
        ScrollCycle::SetItems(*(ScrollCycle **)(param_1 + 0x228),*piVar2);
        if (iVar11 < 1) {
          iVar11 = 0;
        }
        else {
          iVar11 = iVar11 + ((int)((ulong)(lVar16 - lVar15) >> 3) * -0x49249249) / 2;
          if (iVar11 < 4) {
            iVar11 = 3;
          }
          iVar11 = iVar11 + -3;
        }
        ScrollCycle::SetCurTopOrLeftIndex(*(ScrollCycle **)(param_1 + 0x228),iVar11);
        uVar7 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)puVar6);
        if ((uVar7 & 1) == 0) {
          pCVar10 = operator_new(0x28);
          *(undefined ***)pCVar10 = &PTR_FUN_100e881a0;
          *(code **)(pCVar10 + 8) = CallbackPVPListOverTime;
          *(undefined8 *)(pCVar10 + 0x10) = 0;
          *(char **)(pCVar10 + 0x18) = param_1;
          *(undefined4 *)(pCVar10 + 0x20) = 0;
          UIWaitMgr::StartWait
                    (*(UIWaitMgr **)puVar6,(long)param_1,20000,"",(character *)0x0,
                     (CallbackFuncBase *)0x0,pCVar10,(CallbackFuncBase *)0x0,true);
        }
        puVar6 = PTR_s_instance_100f7da70;
        CGameSession::SendArenaGetTopPlayerData(*(CGameSession **)PTR_s_instance_100f7da70,2,0,0x14)
        ;
        pCVar14 = *(CGameSession **)puVar6;
        if (param_1[0x2f7] < '\0') {
          FUN_10000f614(&local_80,*(undefined8 *)(param_1 + 0x2e0),*(undefined8 *)(param_1 + 0x2e8))
          ;
        }
        else {
          uStack_78 = *(undefined8 *)(param_1 + 0x2e8);
          local_80 = *(void **)(param_1 + 0x2e0);
          local_70 = *(long *)(param_1 + 0x2f0);
        }
        CGameSession::SendArenaGetSearchFromTopList(pCVar14,&local_80,0);
        pvVar5 = local_80;
        lVar15 = local_70;
      }
      if (lVar15 < 0) {
        operator_delete(pvVar5);
      }
    }
  }
  return;
}

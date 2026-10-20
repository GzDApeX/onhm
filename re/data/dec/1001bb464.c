// ==== onClicked @ 1001bb464 ====

/* DlgAreaMap::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgAreaMap::onClicked(DlgAreaMap *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  DlgAreaMap *pDVar1;
  undefined *puVar2;
  undefined8 *puVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar7;
  uint *puVar8;
  uint uVar9;
  ZoneIndicator *pZVar10;
  undefined8 *puVar11;
  int *piVar12;
  long *plVar13;
  STOREM *pSVar14;
  CGameSession *this_00;
  undefined8 *puVar15;
  long lVar16;
  float fVar17;
  float fVar18;
  float local_80 [4];
  
  if (param_2 == *(character **)(this + 0x278)) {
    _b_ZoneRelease = 1;
    Close(this);
    puVar2 = PTR_s_instance_100f7dba0;
    pSVar14 = *(STOREM **)PTR_s_instance_100f7dba0;
    if (pSVar14 == (STOREM *)0x0) {
      pSVar14 = operator_new(0x6f8);
      STOREM::STOREM(pSVar14);
      (**(code **)(*(long *)pSVar14 + 0x10))(pSVar14,0);
    }
    FUN_1001bbd18(*(undefined8 *)(pSVar14 + 0x240),0,1);
    if (CStoreLotto::s_bHasLottoFreeChanceHL == '\x01') {
      CGameSession::SendClickedLottoHL(*(CGameSession **)PTR_s_instance_100f7da70);
      CStoreLotto::s_bHasLottoFreeChanceHL = '\0';
    }
    _b_OpenFromMap = 1;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x2f8) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x300) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x308) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x310) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x318) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 800) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x328) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x330) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x338) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x340) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x348) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x350) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x358) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x360) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x368) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x370) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x378) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x380) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x388) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x390) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x398) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x3a0) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x3a8) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x3b0) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x3b8) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x3c0) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x3c8) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x3d0) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x3d8) + 8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(*(long *)(this + 0x3e0) + 8) + 0x103) = 0;
    fVar17 = (float)_SCREEN_WIDTH;
    _b_PressZone = 0;
    *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 1;
    _scaling_X = fVar17 / 560.0;
    pSVar14 = *(STOREM **)puVar2;
    if (pSVar14 == (STOREM *)0x0) {
      pSVar14 = operator_new(0x6f8);
      STOREM::STOREM(pSVar14);
      (**(code **)(*(long *)pSVar14 + 0x10))(pSVar14,0);
    }
    FUN_1001bbd18(*(undefined8 *)(pSVar14 + 0x240),0,1);
    return;
  }
  if (param_2 == *(character **)(this + 0x288)) {
    _scaling_X = (float)_SCREEN_WIDTH / 560.0;
    Close(this);
    return;
  }
  if ((param_2 == *(character **)(this + 0x298)) && (*(int *)(this + 0x510) != 2)) {
    puVar15 = DlgWorldMap::s_mapAreaSubArea;
    if (DlgWorldMap::s_mapAreaSubArea == &DAT_100fd7498) {
      return;
    }
    do {
      if (**(int **)(this + 0x508) == *(int *)((long)puVar15 + 0x2c)) {
        fVar18 = *(float *)param_4;
        fVar17 = *(float *)(param_4 + 4);
        uVar9 = *(uint *)((long)puVar15 + 0x1c);
        lVar16 = 0x2f8;
        do {
          pZVar10 = *(ZoneIndicator **)(this + lVar16);
          if (((pZVar10 != (ZoneIndicator *)0x0) && (*(int **)(pZVar10 + 0x20) != (int *)0x0)) &&
             (**(int **)(pZVar10 + 0x20) == *(int *)(puVar15 + 4))) {
            local_80[0] = 0.0;
            local_80[1] = 0.0;
            local_80[2] = 0.0;
            local_80[3] = 0.0;
            iVar5 = GetAreaMapSubAreaHitRect
                              (this,pZVar10,*(int *)((long)puVar15 + 0x24),*(int *)(puVar15 + 5),
                               local_80 + 3,local_80 + 2,local_80 + 1,local_80);
            if (((iVar5 != 0) && (local_80[3] + -8.0 <= fVar18)) &&
               ((fVar18 <= local_80[3] + local_80[1] + 8.0 &&
                ((local_80[2] + -8.0 <= fVar17 && (fVar17 <= local_80[2] + local_80[0] + 8.0)))))) {
              *(undefined4 *)(this + 0x584) = **(undefined4 **)(this + 0x508);
              InitCurZone(this,uVar9,0);
              this[0x580] = (DlgAreaMap)0x1;
              (**(code **)(*(long *)this + 0x88))(this,1,1);
              return;
            }
            break;
          }
          lVar16 = lVar16 + 8;
        } while (lVar16 != 1000);
      }
      puVar3 = (undefined8 *)puVar15[1];
      if ((undefined8 *)puVar15[1] == (undefined8 *)0x0) {
        do {
          puVar11 = (undefined8 *)puVar15[2];
          bVar4 = puVar15 != (undefined8 *)*puVar11;
          puVar15 = puVar11;
        } while (bVar4);
      }
      else {
        do {
          puVar11 = puVar3;
          puVar3 = (undefined8 *)*puVar11;
        } while ((undefined8 *)*puVar11 != (undefined8 *)0x0);
      }
      puVar15 = puVar11;
      if (puVar11 == &DAT_100fd7498) {
        return;
      }
    } while( true );
  }
  if (param_2 == *(character **)(this + 0x290)) {
    _scaling_X = (float)_SCREEN_WIDTH / 560.0;
    this[0x53c] = (DlgAreaMap)0x1;
    (**(code **)(*(long *)this + 0x88))(this,0,1);
    if (*(long *)(this + 600) != 0) {
      pDVar1 = this + 600;
      FUN_1000889fc(*(undefined8 *)(*(long *)(_s_irrDevice + 0x20) + 0x148),pDVar1);
      (**(code **)(**(long **)(_s_irrDevice + 0x20) + 0x158))();
      plVar13 = *(long **)pDVar1;
      *(undefined8 *)pDVar1 = 0;
      if ((plVar13 != (long *)0x0) &&
         (iVar5 = (int)plVar13[1] + -1, *(int *)(plVar13 + 1) = iVar5, iVar5 == 0)) {
        (**(code **)(*plVar13 + 0x10))(plVar13);
        (**(code **)(*plVar13 + 8))(plVar13);
      }
    }
                    /* WARNING: Could not recover jumptable at 0x0001001bb938. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x368) + 0x88))
              (*(long **)(*(long *)PTR_s_instance_100f7db78 + 0x368),1,1);
    return;
  }
  if (param_2 == *(character **)(this + 0x2d0)) {
    if (*(long *)(this + 0x530) == 0) {
      return;
    }
    uVar9 = *(uint *)(*(long *)(this + 0x530) + 8);
    iVar5 = 2;
  }
  else if (param_2 == *(character **)(this + 0x2d8)) {
    if (*(long *)(this + 0x530) == 0) {
      return;
    }
    uVar9 = *(uint *)(*(long *)(this + 0x530) + 0xc);
    iVar5 = 3;
  }
  else if (param_2 == *(character **)(this + 0x2e0)) {
    if (*(uint **)(this + 0x530) == (uint *)0x0) {
      return;
    }
    uVar9 = **(uint **)(this + 0x530);
    iVar5 = 0;
  }
  else {
    if (param_2 != *(character **)(this + 0x2e8)) {
      iVar5 = BaseMenu::IsChildOf((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),
                                  *(character **)(*(long *)(this + 0x458) + 8),param_2);
      if (iVar5 != 0) {
        MapIndicator::SelectQuestByClickIndicator(*(MapIndicator **)(this + 0x458),param_2);
        return;
      }
      if (*(int *)(this + 0x510) == 2) {
        if (this[0x500] != (DlgAreaMap)0x1) {
          return;
        }
        lVar16 = 0;
        do {
          iVar5 = ZoneIndicator::onClicked
                            (SUB81(*(undefined8 *)(this + lVar16 + 0x2f8),0),(char *)0x0,
                             (character *)param_1,(int)param_2,(Cursor *)(ulong)(uint)param_3);
          if (iVar5 != 0) {
            this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
            uVar7 = ZoneMgr::GetCurDetailZone(*(ZoneMgr **)PTR_s_instance_100f7dbc0,5.0);
            puVar8 = (uint *)FUN_1001b71f4(this + 0x4d0,uVar7);
            uVar9 = *puVar8;
            puVar8 = (uint *)FUN_1001b71f4(this + 0x4d0,
                                           *(undefined8 *)(*(long *)(this + lVar16 + 0x2f8) + 0x20))
            ;
            CGameSession::SentBusTeleport(this_00,uVar9,*puVar8);
            this[0x500] = (DlgAreaMap)0x0;
            *(undefined4 *)(this + 0x504) = 0;
            return;
          }
          lVar16 = lVar16 + 8;
        } while (lVar16 != 0xf0);
        return;
      }
      if (*(int *)(this + 0x510) != 0) {
        return;
      }
      lVar16 = 0;
      while (iVar5 = ZoneIndicator::onClicked
                               (SUB81(*(undefined8 *)(this + lVar16 + 0x2f8),0),(char *)0x1,
                                (character *)param_1,(int)param_2,(Cursor *)(ulong)(uint)param_3),
            iVar5 == 0) {
        lVar16 = lVar16 + 8;
        if (lVar16 == 0xf0) {
          return;
        }
      }
      iVar5 = **(int **)(*(ZoneIndicator **)(this + lVar16 + 0x2f8) + 0x20);
      if (iVar5 == -1) {
        return;
      }
      if (*(int *)(this + 0x514) == iVar5) {
        ZoneIndicator::SetTracked(*(ZoneIndicator **)(this + lVar16 + 0x2f8),false);
        *(undefined8 *)(this + 0x514) = 0xffffffffffffffff;
        iVar5 = (**(code **)(**(long **)(this + 1000) + 0x278))();
        if (iVar5 != 0) {
          return;
        }
        ZoneIndicator::StartHide(*(ZoneIndicator **)(this + lVar16 + 0x2f8));
        return;
      }
      iVar6 = (**(code **)(**(long **)(this + 1000) + 0x278))();
      if (iVar6 != 1) {
        return;
      }
      if (*(int *)(this + 0x514) != -1) {
        lVar16 = 0;
        do {
          piVar12 = *(int **)(*(ZoneIndicator **)(this + lVar16 + 0x2f8) + 0x20);
          if ((piVar12 != (int *)0x0) && (*piVar12 == *(int *)(this + 0x514))) {
            ZoneIndicator::SetTracked(*(ZoneIndicator **)(this + lVar16 + 0x2f8),false);
            break;
          }
          lVar16 = lVar16 + 8;
        } while (lVar16 != 0xf0);
      }
      *(int *)(this + 0x514) = iVar5;
      *(undefined4 *)(this + 0x518) = **(undefined4 **)(this + 0x508);
      return;
    }
    if (*(long *)(this + 0x530) == 0) {
      return;
    }
    uVar9 = *(uint *)(*(long *)(this + 0x530) + 4);
    iVar5 = 1;
  }
  BeginChangeMap(this,uVar9,iVar5);
  return;
}

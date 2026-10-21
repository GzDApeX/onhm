// ==== Init @ 1001b0354 ====

/* DlgAchievement::Init() */

void __thiscall DlgAchievement::Init(DlgAchievement *this)

{
  DlgAchievement *pDVar1;
  undefined *puVar2;
  DlgAchievement *pDVar3;
  int iVar4;
  int iVar5;
  void *pvVar6;
  character *pcVar7;
  character *pcVar8;
  undefined8 uVar9;
  CTableCache *pCVar10;
  DlgAchievement *pDVar11;
  undefined8 *puVar12;
  ScrollCycle *pSVar13;
  long lVar14;
  BaseMenu *pBVar15;
  int iVar16;
  DlgAchievement *pDVar17;
  DlgAchievement *pDVar18;
  undefined8 uVar19;
  undefined1 local_2b4 [4];
  undefined8 local_2b0;
  undefined8 uStack_2a8;
  undefined8 local_2a0;
  undefined8 uStack_298;
  undefined8 uStack_290;
  undefined8 local_288;
  undefined8 uStack_280;
  undefined8 local_278;
  undefined8 uStack_270;
  undefined1 local_268;
  undefined7 uStack_267;
  void *local_160 [2];
  char local_149;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined5 uStack_130;
  undefined3 local_12b;
  undefined5 uStack_128;
  undefined8 uStack_123;
  undefined8 **local_118;
  undefined8 *local_110;
  DlgAchievement *local_108;
  undefined8 *local_100;
  char acStack_f8 [128];
  long local_78;
  
  puVar2 = PTR_s_instance_100f7da70;
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  CGameSession::SendGetAchievement(*(CGameSession **)PTR_s_instance_100f7da70);
  CGameSession::SendGetPlayerTitles(*(CGameSession **)puVar2);
  DlgBase::ClearControllerItems((DlgBase *)this);
  uVar19 = *(undefined8 *)(this + 0x128);
  *(ulong *)(this + 0x128) =
       CONCAT17((byte)((ulong)uVar19 >> 0x38) | (byte)((ulong)DAT_100d11ed8 >> 0x38),
                CONCAT16((byte)((ulong)uVar19 >> 0x30) | (byte)((ulong)DAT_100d11ed8 >> 0x30),
                         CONCAT15((byte)((ulong)uVar19 >> 0x28) |
                                  (byte)((ulong)DAT_100d11ed8 >> 0x28),
                                  CONCAT14((byte)((ulong)uVar19 >> 0x20) |
                                           (byte)((ulong)DAT_100d11ed8 >> 0x20),
                                           CONCAT13((byte)((ulong)uVar19 >> 0x18) |
                                                    (byte)((ulong)DAT_100d11ed8 >> 0x18),
                                                    CONCAT12((byte)((ulong)uVar19 >> 0x10) |
                                                             (byte)((ulong)DAT_100d11ed8 >> 0x10),
                                                             CONCAT11((byte)((ulong)uVar19 >> 8) |
                                                                      (byte)((ulong)DAT_100d11ed8 >>
                                                                            8),(byte)uVar19 |
                                                                               (byte)DAT_100d11ed8))
                                                   )))));
  pvVar6 = operator_new(0x100);
  lVar14 = *(long *)(this + 0x60);
  uVar19 = RenderFX::Find(*(RenderFX **)(lVar14 + 0x20),"group",*(character **)(this + 8));
  FUN_100188fb4(pvVar6,lVar14,uVar19,0,1,0,0);
  *(void **)(this + 0x228) = pvVar6;
  (**(code **)(**(long **)((long)pvVar6 + 0x48) + 0x260))
            (*(long **)((long)pvVar6 + 0x48),this + 0x288);
  pSVar13 = *(ScrollCycle **)(this + 0x228);
  pcVar7 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"group.logbar",
                          *(character **)(this + 8));
  ScrollCycle::RegistScrollBar(pSVar13,pcVar7,(character *)0x0);
  pSVar13 = *(ScrollCycle **)(this + 0x228);
  pcVar7 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"group.lineTop",
                          *(character **)(this + 8));
  pcVar8 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"group.lineBottom",
                          *(character **)(this + 8));
  ScrollCycle::RegistScrollArrow(pSVar13,pcVar7,pcVar8);
  uVar19 = *(undefined8 *)(*(long *)(this + 0x228) + 0x38);
  *(undefined8 *)(this + 0x150) = uVar19;
  *(undefined8 *)(this + 0x158) = uVar19;
  puVar2 = PTR_s_instance_100f7db78;
  uVar19 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                          "txtAchievementPoint",*(character **)(this + 8));
  *(undefined8 *)(this + 0xa08) = uVar19;
  uVar19 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtType",*(character **)(this + 8)
                         );
  *(undefined8 *)(this + 0xa10) = uVar19;
  uVar19 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtTypeSelect",
                          *(character **)(this + 8));
  *(undefined8 *)(this + 0xa18) = uVar19;
  uVar19 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtCompleted",
                          *(character **)(this + 8));
  *(undefined8 *)(this + 0xa20) = uVar19;
  uVar19 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btntypeleft",
                          *(character **)(this + 8));
  *(undefined8 *)(this + 0xa28) = uVar19;
  uVar19 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btntyperight",
                          *(character **)(this + 8));
  *(undefined8 *)(this + 0xa30) = uVar19;
  uVar19 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtCurTitle01",
                          *(character **)(this + 8));
  *(undefined8 *)(this + 0xa38) = uVar19;
  pBVar15 = *(BaseMenu **)(this + 0x60);
  uVar9 = CStringManager::GetString(0x7ed);
  BaseMenu::SetSWFText(pBVar15,uVar19,uVar9,0,0,0);
  uVar19 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtCurTitle02",
                          *(character **)(this + 8));
  *(undefined8 *)(this + 0xa40) = uVar19;
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0xa28),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0xa30),false,1);
  lVar14 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"desc",*(character **)(this + 8));
  FUN_1001b0b18(this + 0x298,*(undefined8 *)(this + 0x60),lVar14);
  *(undefined1 *)(*(long *)(this + 8) + 0x103) = 0;
  if (lVar14 != 0) {
    *(undefined1 *)(lVar14 + 0x103) = 0;
  }
  iVar4 = 1;
  do {
    _snprintf(acStack_f8,0x80,"item%02d");
    pcVar7 = (character *)
             RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),acStack_f8,
                            *(character **)(this + 8));
    if (pcVar7 != (character *)0x0) {
      uStack_2a8 = 0;
      local_2b0 = (DlgAchievement *)0x0;
      uStack_298 = 0;
      local_2a0 = 0;
      uStack_280 = 0;
      local_288 = 0;
      uStack_270 = 0;
      local_278 = 0;
      local_268 = 0;
      pBVar15 = (BaseMenu *)0x0;
      if (*(long *)puVar2 != 0) {
        pBVar15 = (BaseMenu *)(*(long *)puVar2 + 8);
      }
      AchElement::Init((AchElement *)&local_2b0,pBVar15,pcVar7);
      local_100 = *(undefined8 **)(this + 0x260);
      local_118 = &local_100;
      local_110 = &local_2b0;
      local_108 = this + 600;
      if (local_100 < *(undefined8 **)(this + 0x268)) {
        local_100[1] = uStack_2a8;
        *local_100 = local_2b0;
        local_100[7] = local_278;
        local_100[6] = uStack_280;
        local_100[9] = CONCAT71(uStack_267,local_268);
        local_100[8] = uStack_270;
        local_100[3] = uStack_298;
        local_100[2] = local_2a0;
        local_100[5] = local_288;
        local_100[4] = uStack_290;
        local_100 = local_100 + 10;
      }
      else {
        FUN_1001b34e8(&local_118);
      }
      *(undefined8 **)(this + 0x260) = local_100;
      ScrollCycle::AddElement(*(ScrollCycle **)(this + 0x228),pcVar7);
      DlgBase::PushControllerItem((DlgBase *)this,pcVar7,false,1);
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 != 8);
  ScrollCycle::AdjustElementParam(*(ScrollCycle **)(this + 0x228));
  this[0x256] = (DlgAchievement)0x0;
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x548),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x5c0),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x638),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x4c0),false,1);
  *(uint *)(this + 0x128) = *(uint *)(this + 0x128) | 0x30;
  pDVar1 = this + 0x278;
  local_2b0 = pDVar1;
  FUN_1001b3484(&local_2b0,*(undefined8 *)(this + 0x278));
  *(DlgAchievement **)(this + 0x270) = pDVar1;
  *(undefined8 *)(this + 0x280) = 0;
  *(undefined8 *)pDVar1 = 0;
  pCVar10 = DatabaseMgr::GetTable<Achievement>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  if ((pCVar10 != (CTableCache *)0x0) &&
     (iVar4 = (**(code **)(*(long *)pCVar10 + 0x10))(pCVar10), 0 < iVar4)) {
    iVar16 = 0;
    pDVar1 = this + 0x9b8;
    do {
      Achievement::Achievement((Achievement *)&local_2b0);
      iVar5 = (**(code **)(*(long *)pCVar10 + 0x20))(pCVar10,iVar16,&local_2b0);
      if (iVar5 != 0) {
        local_100 = (undefined8 *)CONCAT44(local_100._4_4_,(undefined4)local_2b0);
        local_118 = &local_100;
        lVar14 = FUN_1001b35ec(this + 0x270,this + 0x270,&DAT_100d11ef1,&local_118,local_2b4);
        _memcpy((void *)(lVar14 + 0x28),&local_2b0,0x150);
        std::string::operator=((string *)(lVar14 + 0x178),(string *)local_160);
        *(undefined8 *)(lVar14 + 0x198) = uStack_140;
        *(undefined8 *)(lVar14 + 400) = local_148;
        *(ulong *)(lVar14 + 0x1a8) = CONCAT35(local_12b,uStack_130);
        *(undefined8 *)(lVar14 + 0x1a0) = uStack_138;
        *(undefined8 *)(lVar14 + 0x1b5) = uStack_123;
        *(ulong *)(lVar14 + 0x1ad) = CONCAT53(uStack_128,local_12b);
        iVar5 = local_2b0._4_4_;
        pDVar3 = *(DlgAchievement **)pDVar1;
        pDVar17 = pDVar1;
        pDVar18 = pDVar1;
        if (*(DlgAchievement **)pDVar1 != (DlgAchievement *)0x0) {
          do {
            while (pDVar11 = pDVar3, pDVar18 = pDVar11, local_2b0._4_4_ < *(int *)(pDVar11 + 0x20))
            {
              pDVar3 = *(DlgAchievement **)pDVar11;
              pDVar17 = pDVar11;
              if (*(DlgAchievement **)pDVar11 == (DlgAchievement *)0x0) goto LAB_1001b0914;
            }
            if (local_2b0._4_4_ <= *(int *)(pDVar11 + 0x20)) goto LAB_1001b0974;
            pDVar3 = *(DlgAchievement **)(pDVar11 + 8);
          } while (*(DlgAchievement **)(pDVar11 + 8) != (DlgAchievement *)0x0);
          pDVar17 = pDVar11 + 8;
        }
LAB_1001b0914:
        pDVar11 = operator_new(0x40);
        *(int *)(pDVar11 + 0x20) = iVar5;
        *(undefined8 *)(pDVar11 + 0x30) = 0;
        *(undefined8 *)(pDVar11 + 0x38) = 0;
        *(undefined8 *)(pDVar11 + 0x28) = 0;
        *(undefined8 *)pDVar11 = 0;
        *(undefined8 *)(pDVar11 + 8) = 0;
        *(DlgAchievement **)(pDVar11 + 0x10) = pDVar18;
        *(DlgAchievement **)pDVar17 = pDVar11;
        if (**(long **)(this + 0x9b0) != 0) {
          *(long *)(this + 0x9b0) = **(long **)(this + 0x9b0);
        }
        FUN_10000b484(*(undefined8 *)(this + 0x9b8),pDVar11);
        *(long *)(this + 0x9c0) = *(long *)(this + 0x9c0) + 1;
LAB_1001b0974:
        local_108 = pDVar11 + 0x28;
        local_2b4 = (undefined1  [4])(undefined4)local_2b0;
        local_100 = *(undefined8 **)(pDVar11 + 0x30);
        local_118 = &local_100;
        local_110 = (undefined8 *)local_2b4;
        if (local_100 < *(undefined8 **)(pDVar11 + 0x38)) {
          *(undefined4 *)local_100 = (undefined4)local_2b0;
          puVar12 = (undefined8 *)((long)local_100 + 4);
        }
        else {
          FUN_10001aedc(&local_118);
          puVar12 = local_100;
        }
        *(undefined8 **)(pDVar11 + 0x30) = puVar12;
        pDVar3 = *(DlgAchievement **)pDVar1;
        pDVar17 = pDVar1;
        pDVar18 = pDVar1;
        if (*(DlgAchievement **)pDVar1 != (DlgAchievement *)0x0) {
          do {
            while (pDVar11 = pDVar3, pDVar18 = pDVar11, 0 < *(int *)(pDVar11 + 0x20)) {
              pDVar3 = *(DlgAchievement **)pDVar11;
              pDVar17 = pDVar11;
              if (*(DlgAchievement **)pDVar11 == (DlgAchievement *)0x0) goto LAB_1001b09e8;
            }
            if (-1 < *(int *)(pDVar11 + 0x20)) goto LAB_1001b07f8;
            pDVar3 = *(DlgAchievement **)(pDVar11 + 8);
          } while (*(DlgAchievement **)(pDVar11 + 8) != (DlgAchievement *)0x0);
          pDVar17 = pDVar11 + 8;
        }
LAB_1001b09e8:
        pDVar11 = operator_new(0x40);
        *(undefined4 *)(pDVar11 + 0x20) = 0;
        *(undefined8 *)(pDVar11 + 0x30) = 0;
        *(undefined8 *)(pDVar11 + 0x38) = 0;
        *(undefined8 *)(pDVar11 + 0x28) = 0;
        *(undefined8 *)pDVar11 = 0;
        *(undefined8 *)(pDVar11 + 8) = 0;
        *(DlgAchievement **)(pDVar11 + 0x10) = pDVar18;
        *(DlgAchievement **)pDVar17 = pDVar11;
        if (**(long **)(this + 0x9b0) != 0) {
          *(long *)(this + 0x9b0) = **(long **)(this + 0x9b0);
        }
        FUN_10000b484(*(undefined8 *)(this + 0x9b8),pDVar11);
        *(long *)(this + 0x9c0) = *(long *)(this + 0x9c0) + 1;
LAB_1001b07f8:
        local_108 = pDVar11 + 0x28;
        local_2b4 = (undefined1  [4])(undefined4)local_2b0;
        local_100 = *(undefined8 **)(pDVar11 + 0x30);
        local_118 = &local_100;
        local_110 = (undefined8 *)local_2b4;
        if (local_100 < *(undefined8 **)(pDVar11 + 0x38)) {
          *(undefined4 *)local_100 = (undefined4)local_2b0;
          *(undefined4 **)(pDVar11 + 0x30) = (undefined4 *)((long)local_100 + 4);
        }
        else {
          FUN_10001aedc(&local_118);
          *(undefined8 **)(pDVar11 + 0x30) = local_100;
        }
      }
      if (local_149 < '\0') {
        operator_delete(local_160[0]);
      }
      iVar16 = iVar16 + 1;
    } while (iVar16 != iVar4);
  }
  *(undefined8 *)(this + 0x9c8) = *(undefined8 *)(this + 0x9b0);
  ScrollCycle::Reset(*(ScrollCycle **)(this + 0x228));
  ScrollCycle::SetItems(*(ScrollCycle **)(this + 0x228),*(int *)(this + 0x280));
  UpdateAchievement(this);
  ChangeCurType(this,0);
  (**(code **)(*(long *)this + 0xd0))(this);
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

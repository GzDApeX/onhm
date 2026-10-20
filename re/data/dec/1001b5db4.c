// ==== Init @ 1001b5db4 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgAreaMap::Init() */

void __thiscall DlgAreaMap::Init(DlgAreaMap *this)

{
  undefined4 uVar1;
  uint uVar2;
  undefined *puVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  CTableCache *pCVar7;
  bool bVar8;
  long lVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  character *pcVar12;
  ZoneIndicator *this_00;
  ScaleBase *pSVar13;
  MapIndicator *this_01;
  CTableCache *pCVar14;
  CTableCache *pCVar15;
  ulong uVar16;
  DlgAreaMap *pDVar17;
  int *piVar18;
  DlgAreaMap *pDVar19;
  CTableCache *pCVar20;
  DlgAreaMap *pDVar21;
  long *plVar22;
  DlgAreaMap *pDVar23;
  ZoneMgr *this_02;
  BaseMenu *pBVar24;
  CTableCache *pCVar25;
  DlgAreaMap *pDVar26;
  CTableCache *pCVar27;
  DlgAreaMap *pDVar28;
  double dVar29;
  float fVar30;
  float fVar31;
  undefined4 local_3cc;
  int local_3c8;
  int iStack_3c4;
  long *local_3c0 [40];
  DlgAreaMap *local_280;
  DlgAreaMap *local_278;
  DlgAreaMap *local_270;
  uint local_268;
  undefined8 local_140;
  undefined8 uStack_138;
  int **local_130;
  DlgAreaMap **local_128;
  DlgAreaMap *local_120;
  int *local_118;
  char acStack_110 [128];
  long local_90;
  
  local_90 = *(long *)PTR____stack_chk_guard_100f7c500;
  *(undefined8 *)(this + 0x270) = *(undefined8 *)(this + 8);
  CaptureAreaMapStageBase(this);
  *(undefined8 *)(this + 0x278) = 0;
  cVar4 = DlgStore::s_bHasLottoFunc;
  puVar3 = PTR_s_instance_100f7db78;
  lVar9 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"btnLotto",
                         *(character **)(this + 8));
  if (cVar4 == '\x01') {
    local_278 = this + 0x278;
    *(long *)(this + 0x278) = lVar9;
    local_270 = this + 0x1b8;
    local_3c0[0] = *(long **)(this + 0x1c0);
    local_280 = (DlgAreaMap *)local_3c0;
    if (local_3c0[0] < *(long **)(this + 0x1c8)) {
      *local_3c0[0] = lVar9;
      *(long **)(this + 0x1c0) = local_3c0[0] + 1;
    }
    else {
      FUN_100015a00(&local_280);
      *(long **)(this + 0x1c0) = local_3c0[0];
    }
  }
  else {
    *(undefined1 *)(lVar9 + 0x103) = 0;
  }
  lVar9 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"txtMonthTicketLeftTime",
                         *(character **)(this + 8));
  *(long *)(this + 0x280) = lVar9;
  if (lVar9 != 0) {
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar3 + 8),lVar9,"",0,0,0);
  }
  lVar9 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnClose",*(character **)(this + 8)
                        );
  *(long *)(this + 0x288) = lVar9;
  local_278 = this + 0x148;
  *(long *)(this + 0x148) = lVar9;
  pDVar23 = this + 0x1b8;
  local_3c0[0] = *(long **)(this + 0x1c0);
  local_280 = (DlgAreaMap *)local_3c0;
  local_270 = pDVar23;
  if (local_3c0[0] < *(long **)(this + 0x1c8)) {
    *local_3c0[0] = lVar9;
    plVar22 = local_3c0[0] + 1;
  }
  else {
    FUN_100015a00(&local_280);
    plVar22 = local_3c0[0];
  }
  *(long **)(this + 0x1c0) = plVar22;
  pDVar21 = this + 8;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnscroll",*(character **)pDVar21)
  ;
  *(undefined8 *)(this + 0x298) = uVar10;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"scroll",*(character **)pDVar21);
  *(undefined8 *)(this + 0x2a0) = uVar10;
  lVar9 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btntoworldmap",
                         *(character **)pDVar21);
  local_278 = this + 0x290;
  *(long *)(this + 0x290) = lVar9;
  local_3c0[0] = *(long **)(this + 0x1c0);
  local_280 = (DlgAreaMap *)local_3c0;
  if (local_3c0[0] < *(long **)(this + 0x1c8)) {
    *local_3c0[0] = lVar9;
    plVar22 = local_3c0[0] + 1;
    local_270 = pDVar23;
  }
  else {
    local_270 = pDVar23;
    FUN_100015a00(&local_280);
    plVar22 = local_3c0[0];
  }
  *(long **)(this + 0x1c0) = plVar22;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"arrow",*(character **)(this + 8));
  *(undefined8 *)(this + 0x2a8) = uVar10;
  puVar11 = operator_new(0x48);
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"zonepage",
                          *(character **)(this + 8));
  lVar9 = 0;
  if (*(long *)puVar3 != 0) {
    lVar9 = *(long *)puVar3 + 8;
  }
  puVar11[1] = 0;
  *puVar11 = 0;
  puVar11[3] = 0;
  puVar11[2] = 0;
  puVar11[5] = 0;
  puVar11[4] = 0;
  puVar11[7] = 0;
  puVar11[6] = 0;
  *(undefined1 *)(puVar11 + 8) = 1;
  FUN_10017d9f4(puVar11,uVar10,lVar9,0);
  *(undefined8 **)(this + 0x450) = puVar11;
  BaseMenu::SetSWFText((BaseMenu *)puVar11[6],puVar11[4],"",0,0,0);
  pcVar12 = (character *)
            RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"horititle",
                           *(character **)(this + 8));
  *(character **)(this + 0x2b8) = pcVar12;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"areaname",pcVar12);
  *(undefined8 *)(this + 0x2b0) = uVar10;
  local_3c0[0] = (long *)((ulong)local_3c0[0] & 0xffffffffffff0000);
  plVar22 = *(long **)(this + 0x2b8);
  local_280 = (DlgAreaMap *)CONCAT62(local_280._2_6_,1);
  gameswf::tu_string::resize((tu_string *)&local_280,2);
  pDVar21 = local_270;
  if (local_280._0_1_ != (tu_string)0xff) {
    pDVar21 = (DlgAreaMap *)((ulong)&local_280 | 1);
  }
  pDVar21[2] = (DlgAreaMap)0x0;
  *(undefined2 *)pDVar21 = 0x795f;
  local_268 = local_268 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar22 + 0x40))(plVar22,&local_280,local_3c0);
  if (local_280._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_270,(long)(int)local_278);
  }
  dVar29 = (double)gameswf::as_value::to_number((as_value *)local_3c0);
  *(float *)(this + 0x2c4) = (float)dVar29;
  plVar22 = *(long **)(this + 0x2b8);
  local_280 = (DlgAreaMap *)CONCAT62(local_280._2_6_,1);
  gameswf::tu_string::resize((tu_string *)&local_280,7);
  pDVar21 = local_270;
  if (local_280._0_1_ != (tu_string)0xff) {
    pDVar21 = (DlgAreaMap *)((ulong)&local_280 | 1);
  }
  *(undefined8 *)pDVar21 = 0x7468676965685f;
  local_268 = local_268 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar22 + 0x40))(plVar22,&local_280,local_3c0);
  if (local_280._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_270,(long)(int)local_278);
  }
  dVar29 = (double)gameswf::as_value::to_number((as_value *)local_3c0);
  *(float *)(this + 0x2c8) = (float)dVar29;
  gameswf::as_value::drop_refs((as_value *)local_3c0);
  lVar9 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnobserver",
                         *(character **)(this + 8));
  local_278 = this + 1000;
  *(long *)(this + 1000) = lVar9;
  local_3c0[0] = *(long **)(this + 0x1c0);
  local_280 = (DlgAreaMap *)local_3c0;
  if (local_3c0[0] < *(long **)(this + 0x1c8)) {
    *local_3c0[0] = lVar9;
    plVar22 = local_3c0[0] + 1;
    local_270 = pDVar23;
  }
  else {
    local_270 = pDVar23;
    FUN_100015a00(&local_280);
    plVar22 = local_3c0[0];
  }
  *(long **)(this + 0x1c0) = plVar22;
  pDVar21 = this + 8;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnleft",*(character **)pDVar21);
  *(undefined8 *)(this + 0x2d0) = uVar10;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnright",*(character **)pDVar21);
  *(undefined8 *)(this + 0x2d8) = uVar10;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnup",*(character **)pDVar21);
  *(undefined8 *)(this + 0x2e0) = uVar10;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btndown",*(character **)pDVar21);
  *(undefined8 *)(this + 0x2e8) = uVar10;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"texttip",*(character **)pDVar21);
  local_278 = this + 0x2d0;
  *(undefined8 *)(this + 0x2f0) = uVar10;
  plVar22 = *(long **)(this + 0x1c0);
  local_280 = (DlgAreaMap *)local_3c0;
  if (plVar22 < *(long **)(this + 0x1c8)) {
    local_3c0[0] = plVar22 + 1;
    *plVar22 = *(long *)local_278;
  }
  else {
    local_3c0[0] = plVar22;
    local_270 = pDVar23;
    FUN_100015a00(&local_280);
  }
  local_278 = this + 0x2d8;
  *(long **)(this + 0x1c0) = local_3c0[0];
  local_280 = (DlgAreaMap *)local_3c0;
  if (local_3c0[0] < *(long **)(this + 0x1c8)) {
    *local_3c0[0] = *(long *)local_278;
    plVar22 = local_3c0[0] + 1;
  }
  else {
    local_270 = pDVar23;
    FUN_100015a00(&local_280);
    plVar22 = local_3c0[0];
  }
  local_278 = this + 0x2e0;
  *(long **)(this + 0x1c0) = plVar22;
  local_280 = (DlgAreaMap *)local_3c0;
  if (plVar22 < *(long **)(this + 0x1c8)) {
    local_3c0[0] = plVar22 + 1;
    *plVar22 = *(long *)local_278;
  }
  else {
    local_3c0[0] = plVar22;
    local_270 = pDVar23;
    FUN_100015a00(&local_280);
  }
  local_278 = this + 0x2e8;
  *(long **)(this + 0x1c0) = local_3c0[0];
  local_280 = (DlgAreaMap *)local_3c0;
  if (local_3c0[0] < *(long **)(this + 0x1c8)) {
    *local_3c0[0] = *(long *)local_278;
    plVar22 = local_3c0[0] + 1;
    local_270 = pDVar23;
  }
  else {
    local_270 = pDVar23;
    FUN_100015a00(&local_280);
    plVar22 = local_3c0[0];
  }
  *(long **)(this + 0x1c0) = plVar22;
  if (*(long *)(this + 0x2f0) != 0) {
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar3 + 8),*(long *)(this + 0x2f0),"",0,0,0);
  }
  CaptureAreaMapSideButtonBase(this);
  lVar9 = 0x5f;
  do {
    _sprintf(acStack_110,"zoneindicator%02d");
    this_00 = operator_new(0x70);
    *(undefined8 *)(this_00 + 0x20) = 0;
    this_00[0x30] = (ZoneIndicator)0x0;
    *(undefined4 *)(this_00 + 0x34) = 0;
    this_00[0x38] = (ZoneIndicator)0x0;
    *(undefined4 *)(this_00 + 100) = 0;
    *(undefined4 *)(this_00 + 0x68) = 0;
    *(undefined8 *)(this_00 + 8) = 0;
    *(undefined8 *)(this_00 + 0x10) = 0;
    *(undefined8 *)this_00 = 0;
    *(undefined8 *)(this_00 + 0x48) = 0;
    *(undefined8 *)(this_00 + 0x50) = 0;
    *(undefined8 *)(this_00 + 0x40) = 0;
    *(undefined8 *)(this_00 + 0x55) = 0;
    *(ZoneIndicator **)(this + lVar9 * 8) = this_00;
    pBVar24 = *(BaseMenu **)(this + 0x60);
    pcVar12 = (character *)
              RenderFX::Find(*(RenderFX **)(pBVar24 + 0x20),acStack_110,*(character **)(this + 8));
    ZoneIndicator::Init(this_00,pBVar24,pcVar12);
    lVar9 = lVar9 + 1;
  } while (lVar9 != 0x7d);
  _sprintf(acStack_110,"team%02d");
  pDVar23 = this + 8;
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),acStack_110,*(character **)pDVar23)
  ;
  *(undefined8 *)(this + 0x3f0) = uVar10;
  _sprintf(acStack_110,"team%02d");
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),acStack_110,*(character **)pDVar23)
  ;
  *(undefined8 *)(this + 0x3f8) = uVar10;
  _sprintf(acStack_110,"team%02d");
  uVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),acStack_110,*(character **)pDVar23)
  ;
  *(undefined8 *)(this + 0x400) = uVar10;
  CaptureRoleMarkerBaseScales(this);
  *(undefined1 *)(*(long *)(this + 0x270) + 0x103) = 0;
  uStack_138 = *(undefined8 *)(this + 0x2a0);
  local_140 = *(undefined8 *)(this + 0x298);
  pSVar13 = operator_new(0xd8);
  ScaleBase::ScaleBase(pSVar13);
  *(ScaleBase **)(this + 0x448) = pSVar13;
  (**(code **)(*(long *)pSVar13 + 0x10))(pSVar13,&local_140);
  pDVar23 = this + 0x448;
  ScaleBase::SetArea(*(ScaleBase **)pDVar23,-1472.0,-576.0,1792.0,1152.0);
  pSVar13 = *(ScaleBase **)pDVar23;
  *(undefined8 *)(pSVar13 + 0xbc) = _DAT_100d09e90;
  ScaleBase::SetDragSensitivity(pSVar13,0.6);
  FUN_1001b7130(*(undefined8 *)pDVar23);
  pcVar12 = (character *)
            RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"mapindicator",
                           *(character **)(this + 8));
  this_01 = operator_new(0x650);
  MapIndicator::MapIndicator(this_01);
  *(MapIndicator **)(this + 0x458) = this_01;
  pBVar24 = (BaseMenu *)0x0;
  if (*(long *)puVar3 != 0) {
    pBVar24 = (BaseMenu *)(*(long *)puVar3 + 8);
  }
  MapIndicator::Init(this_01,pBVar24,pcVar12,true,false);
  *(undefined8 *)(this + 0x4f0) = *(undefined8 *)(this + 0x4e8);
  pDVar23 = this + 0x4d8;
  local_280 = pDVar23;
  FUN_10000b79c(&local_280,*(undefined8 *)(this + 0x4d8));
  *(DlgAreaMap **)(this + 0x4d0) = pDVar23;
  *(undefined8 *)(this + 0x4e0) = 0;
  *(undefined8 *)pDVar23 = 0;
  *(undefined8 *)(this + 0x490) = *(undefined8 *)(this + 0x488);
  this_02 = *(ZoneMgr **)PTR_s_instance_100f7dbc0;
  pCVar14 = DatabaseMgr::GetTable<TeleportSpot>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  if (*(CTableCache **)(pCVar14 + 0x28) != pCVar14 + 0x30) {
    local_3c8 = 0;
    iStack_3c4 = 0;
    pDVar21 = this + 0x4e8;
    local_3cc = 0xffffffff;
    pCVar27 = *(CTableCache **)(pCVar14 + 0x28);
    do {
      if (*(int *)(pCVar27 + 0x5c) == 0) {
        FUN_1000459c4(&local_280);
        local_280 = (DlgAreaMap *)CONCAT44(local_280._4_4_,0xffffffff);
        pCVar15 = DatabaseMgr::GetTable<TeleportSpotDisplayinfo>
                            (*(DatabaseMgr **)PTR_s_instance_100f7da60);
        pCVar20 = *(CTableCache **)(pCVar15 + 0x28);
        if (pCVar20 != pCVar15 + 0x30) {
LAB_1001b661c:
          if (*(int *)(pCVar27 + 0x28) != *(int *)(pCVar20 + 0x20)) goto LAB_1001b6654;
          FUN_1000459c4(local_3c0);
          uVar16 = ZoneMgr::GetCurTopZoneFromMap
                             (this_02,*(uint *)(pCVar20 + 0x24),(Zone *)local_3c0,
                              *(float *)(pCVar20 + 0x28),*(float *)(pCVar20 + 0x2c));
          if ((uVar16 & 1) == 0) {
            FUN_1000458e8(local_3c0);
            goto LAB_1001b6654;
          }
          uVar1 = *(undefined4 *)(pCVar27 + 0x28);
          uVar5 = local_3c0[0]._0_4_;
          fVar30 = *(float *)(pCVar20 + 0x28);
          fVar31 = *(float *)(pCVar20 + 0x2c);
          ZoneMgr::GetZoneByPos((Zone *)this_02,(uint)&local_280,fVar30,0.0,fVar31,0.0);
          if ((int)local_280 == 0) {
            local_280 = (DlgAreaMap *)CONCAT44(local_280._4_4_,0xffffffff);
            local_3c8 = local_3c8 + 1;
          }
          else {
            local_118 = *(int **)(this + 0x4f0);
            local_130 = &local_118;
            local_128 = &local_280;
            if (local_118 < *(int **)(this + 0x4f8)) {
              *local_118 = (int)local_280;
              piVar18 = local_118 + 1;
              local_120 = pDVar21;
            }
            else {
              local_120 = pDVar21;
              FUN_10001aedc(&local_130);
              piVar18 = local_118;
            }
            *(int **)(this + 0x4f0) = piVar18;
            uVar2 = *(uint *)(*(long *)(this + 0x4e8) + (long)(iStack_3c4 - local_3c8) * 4);
            pDVar19 = *(DlgAreaMap **)(this + 0x4d8);
            pDVar17 = pDVar23;
            while (pDVar26 = pDVar17, pDVar28 = pDVar17, pDVar19 != (DlgAreaMap *)0x0) {
              while (pDVar17 = pDVar19, *(uint *)(pDVar17 + 0x1c) <= uVar2) {
                if (uVar2 <= *(uint *)(pDVar17 + 0x1c)) goto LAB_1001b67ac;
                pDVar19 = *(DlgAreaMap **)(pDVar17 + 8);
                if (*(DlgAreaMap **)(pDVar17 + 8) == (DlgAreaMap *)0x0) {
                  pDVar28 = pDVar17 + 8;
                  pDVar26 = pDVar17;
                  goto LAB_1001b6738;
                }
              }
              pDVar19 = *(DlgAreaMap **)pDVar17;
            }
LAB_1001b6738:
            pDVar17 = operator_new(0x38);
            *(uint *)(pDVar17 + 0x1c) = uVar2;
            *(undefined8 *)(pDVar17 + 0x20) = 0xffffffff;
            *(undefined8 *)(pDVar17 + 0x28) = 0;
            *(undefined4 *)(pDVar17 + 0x30) = 0xffffffff;
            *(undefined8 *)pDVar17 = 0;
            *(undefined8 *)(pDVar17 + 8) = 0;
            *(DlgAreaMap **)(pDVar17 + 0x10) = pDVar26;
            *(DlgAreaMap **)pDVar28 = pDVar17;
            if (**(long **)(this + 0x4d0) != 0) {
              *(long *)(this + 0x4d0) = **(long **)(this + 0x4d0);
            }
            FUN_10000b484(*(undefined8 *)(this + 0x4d8),pDVar17);
            *(long *)(this + 0x4e0) = *(long *)(this + 0x4e0) + 1;
LAB_1001b67ac:
            *(undefined4 *)(pDVar17 + 0x20) = uVar1;
            *(undefined4 *)(pDVar17 + 0x24) = uVar5;
            *(float *)(pDVar17 + 0x28) = fVar30;
            *(float *)(pDVar17 + 0x2c) = fVar31;
            *(undefined4 *)(pDVar17 + 0x30) = local_3cc;
          }
          iStack_3c4 = iStack_3c4 + 1;
          FUN_1000458e8(local_3c0);
        }
LAB_1001b67d0:
        FUN_1000459c4(local_3c0);
        uVar16 = ZoneMgr::GetCurTopZoneFromMap
                           (this_02,*(uint *)(pCVar27 + 0x48),(Zone *)local_3c0,
                            *(float *)(pCVar27 + 0x4c),*(float *)(pCVar27 + 0x54));
        if ((uVar16 & 1) != 0) {
          uVar1 = *(undefined4 *)(pCVar27 + 0x28);
          uVar5 = local_3c0[0]._0_4_;
          fVar30 = *(float *)(pCVar27 + 0x4c);
          fVar31 = *(float *)(pCVar27 + 0x54);
          uVar6 = (int)local_280;
          local_3cc = (int)local_280;
          ZoneMgr::GetZoneByPos((Zone *)this_02,(uint)&local_280,fVar30,0.0,fVar31,0.0);
          if ((int)local_280 == 0) {
            local_280 = (DlgAreaMap *)CONCAT44(local_280._4_4_,0xffffffff);
            local_3c8 = local_3c8 + 1;
          }
          else {
            local_118 = *(int **)(this + 0x4f0);
            local_130 = &local_118;
            local_128 = &local_280;
            if (local_118 < *(int **)(this + 0x4f8)) {
              *local_118 = (int)local_280;
              piVar18 = local_118 + 1;
              local_120 = pDVar21;
            }
            else {
              local_120 = pDVar21;
              FUN_10001aedc(&local_130);
              piVar18 = local_118;
            }
            *(int **)(this + 0x4f0) = piVar18;
            uVar2 = *(uint *)(*(long *)(this + 0x4e8) + (long)(iStack_3c4 - local_3c8) * 4);
            pDVar19 = *(DlgAreaMap **)(this + 0x4d8);
            pDVar17 = pDVar23;
            while (pDVar26 = pDVar17, pDVar28 = pDVar17, pDVar19 != (DlgAreaMap *)0x0) {
              while (pDVar17 = pDVar19, *(uint *)(pDVar17 + 0x1c) <= uVar2) {
                if (uVar2 <= *(uint *)(pDVar17 + 0x1c)) goto LAB_1001b6928;
                pDVar19 = *(DlgAreaMap **)(pDVar17 + 8);
                if (*(DlgAreaMap **)(pDVar17 + 8) == (DlgAreaMap *)0x0) {
                  pDVar28 = pDVar17 + 8;
                  pDVar26 = pDVar17;
                  goto LAB_1001b68b4;
                }
              }
              pDVar19 = *(DlgAreaMap **)pDVar17;
            }
LAB_1001b68b4:
            pDVar17 = operator_new(0x38);
            *(uint *)(pDVar17 + 0x1c) = uVar2;
            *(undefined8 *)(pDVar17 + 0x20) = 0xffffffff;
            *(undefined8 *)(pDVar17 + 0x28) = 0;
            *(undefined4 *)(pDVar17 + 0x30) = 0xffffffff;
            *(undefined8 *)pDVar17 = 0;
            *(undefined8 *)(pDVar17 + 8) = 0;
            *(DlgAreaMap **)(pDVar17 + 0x10) = pDVar26;
            *(DlgAreaMap **)pDVar28 = pDVar17;
            if (**(long **)(this + 0x4d0) != 0) {
              *(long *)(this + 0x4d0) = **(long **)(this + 0x4d0);
            }
            FUN_10000b484(*(undefined8 *)(this + 0x4d8),pDVar17);
            *(long *)(this + 0x4e0) = *(long *)(this + 0x4e0) + 1;
LAB_1001b6928:
            *(undefined4 *)(pDVar17 + 0x20) = uVar1;
            *(undefined4 *)(pDVar17 + 0x24) = uVar5;
            *(float *)(pDVar17 + 0x28) = fVar30;
            *(float *)(pDVar17 + 0x2c) = fVar31;
            *(undefined4 *)(pDVar17 + 0x30) = uVar6;
          }
          iStack_3c4 = iStack_3c4 + 1;
        }
        FUN_1000458e8(local_3c0);
        FUN_1000458e8(&local_280);
        pCVar15 = *(CTableCache **)(pCVar27 + 8);
        if (*(CTableCache **)(pCVar27 + 8) == (CTableCache *)0x0) goto LAB_1001b696c;
LAB_1001b695c:
        do {
          pCVar20 = pCVar15;
          pCVar15 = *(CTableCache **)pCVar20;
        } while (*(CTableCache **)pCVar20 != (CTableCache *)0x0);
      }
      else {
        pCVar15 = *(CTableCache **)(pCVar27 + 8);
        if (*(CTableCache **)(pCVar27 + 8) != (CTableCache *)0x0) goto LAB_1001b695c;
LAB_1001b696c:
        do {
          pCVar20 = *(CTableCache **)(pCVar27 + 0x10);
          bVar8 = pCVar27 != *(CTableCache **)pCVar20;
          pCVar27 = pCVar20;
        } while (bVar8);
      }
      pCVar27 = pCVar20;
    } while (pCVar20 != pCVar14 + 0x30);
  }
  this[0x500] = (DlgAreaMap)0x0;
  *(undefined4 *)(this + 0x504) = 0;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_90) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
LAB_1001b6654:
  pCVar7 = *(CTableCache **)(pCVar20 + 8);
  pCVar25 = pCVar20;
  if (*(CTableCache **)(pCVar20 + 8) == (CTableCache *)0x0) {
    do {
      pCVar20 = *(CTableCache **)(pCVar25 + 0x10);
      bVar8 = pCVar25 != *(CTableCache **)pCVar20;
      pCVar25 = pCVar20;
    } while (bVar8);
  }
  else {
    do {
      pCVar20 = pCVar7;
      pCVar7 = *(CTableCache **)pCVar20;
    } while (*(CTableCache **)pCVar20 != (CTableCache *)0x0);
  }
  if (pCVar20 == pCVar15 + 0x30) goto LAB_1001b67d0;
  goto LAB_1001b661c;
}

// ==== Init @ 10024e46c ====

/* DlgLeaderBoard::Init() */

void __thiscall DlgLeaderBoard::Init(DlgLeaderBoard *this)

{
  undefined8 *puVar1;
  undefined *puVar2;
  CLeaderBoard *this_00;
  undefined8 uVar3;
  long lVar4;
  character *pcVar5;
  void *pvVar6;
  character *pcVar7;
  ScrollCycle *pSVar8;
  long *plVar9;
  DlgLeaderBoard *pDVar10;
  DlgLeaderBoard *pDVar11;
  int iVar12;
  DlgLeaderBoard *pDVar13;
  double dVar14;
  undefined8 local_200;
  character *pcStack_1f8;
  undefined8 *local_1f0;
  ulong uStack_1e8;
  undefined8 local_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  character *local_1b8;
  character *local_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 **local_188;
  undefined8 *puStack_180;
  DlgLeaderBoard *local_178;
  undefined8 *local_170;
  char acStack_168 [256];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)PTR_s_instance_100f7da78 == 0) {
    this_00 = operator_new(0xb8);
    CLeaderBoard::CLeaderBoard(this_00);
  }
  puVar2 = PTR_s_instance_100f7db78;
  pDVar10 = this + 8;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"btnClose",
                         *(character **)pDVar10);
  *(undefined8 *)(this + 0x2f0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtTitle",*(character **)pDVar10);
  *(undefined8 *)(this + 0x2f8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtForThe1",*(character **)pDVar10)
  ;
  *(undefined8 *)(this + 0x300) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtTop10",*(character **)pDVar10);
  *(undefined8 *)(this + 0x308) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"TxtForThe2",*(character **)pDVar10)
  ;
  *(undefined8 *)(this + 0x310) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtTop20",*(character **)pDVar10);
  *(undefined8 *)(this + 0x318) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtForThe3",*(character **)pDVar10)
  ;
  *(undefined8 *)(this + 800) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtForChampion",
                         *(character **)pDVar10);
  *(undefined8 *)(this + 0x328) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtTimeLeft",*(character **)pDVar10
                        );
  *(undefined8 *)(this + 0x338) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtTimeLeftstr",
                         *(character **)pDVar10);
  *(undefined8 *)(this + 0x330) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtTimeLeftmin",
                         *(character **)pDVar10);
  *(undefined8 *)(this + 0x340) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtTheme",*(character **)pDVar10);
  *(undefined8 *)(this + 0x348) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtThemeName",
                         *(character **)pDVar10);
  *(undefined8 *)(this + 0x350) = uVar3;
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"groupSub.selfInfo.btnshare",
                         *(character **)pDVar10);
  *(long *)(this + 0x358) = lVar4;
  *(undefined1 *)(lVar4 + 0x103) = 0;
  *(undefined1 *)(*(long *)(this + 0x338) + 0x103) = 0;
  *(undefined1 *)(*(long *)(this + 0x340) + 0x103) = 0;
  _sprintf(acStack_168,"btnItem%d");
  pcVar5 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),acStack_168,*(character **)pDVar10)
  ;
  *(character **)(this + 0x360) = pcVar5;
  DlgBase::PushControllerItem((DlgBase *)this,pcVar5,false,1);
  _sprintf(acStack_168,"btnItem%d");
  pcVar5 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),acStack_168,*(character **)pDVar10)
  ;
  *(character **)(this + 0x368) = pcVar5;
  DlgBase::PushControllerItem((DlgBase *)this,pcVar5,false,1);
  _sprintf(acStack_168,"btnItem%d");
  pcVar5 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),acStack_168,*(character **)pDVar10)
  ;
  *(character **)(this + 0x370) = pcVar5;
  DlgBase::PushControllerItem((DlgBase *)this,pcVar5,false,1);
  pvVar6 = operator_new(0x100);
  lVar4 = *(long *)(this + 0x60);
  uVar3 = RenderFX::Find(*(RenderFX **)(lVar4 + 0x20),"groupSub",*(character **)pDVar10);
  FUN_100188fb4(pvVar6,lVar4,uVar3,0,1,0,0);
  *(void **)(this + 0x228) = pvVar6;
  iVar12 = 1;
  do {
    _snprintf(acStack_168,0x100,"groupSub.sub%02d");
    uStack_1a8 = 0;
    local_1b0 = (character *)0x0;
    uStack_198 = 0;
    uStack_1a0 = 0;
    uStack_1c8 = 0;
    local_1d0 = 0;
    local_1b8 = (character *)0x0;
    uStack_1c0 = 0;
    uStack_1e8 = 0;
    local_1f0 = (undefined8 *)0x0;
    uStack_1d8 = 0;
    local_1e0 = 0;
    pcStack_1f8 = (character *)0x0;
    local_200 = 0;
    lVar4 = *(long *)(this + 0x60);
    uVar3 = RenderFX::Find(*(RenderFX **)(lVar4 + 0x20),acStack_168,*(character **)(this + 8));
    FUN_10024eb98(&local_200,lVar4,uVar3);
    local_170 = *(undefined8 **)(this + 0x268);
    local_188 = &local_170;
    puStack_180 = &local_200;
    local_178 = this + 0x260;
    if (local_170 < *(undefined8 **)(this + 0x270)) {
      local_170[3] = uStack_1e8;
      local_170[2] = local_1f0;
      local_170[5] = uStack_1d8;
      local_170[4] = local_1e0;
      local_170[1] = pcStack_1f8;
      *local_170 = local_200;
      local_170[0xb] = uStack_1a8;
      local_170[10] = local_1b0;
      local_170[0xd] = uStack_198;
      local_170[0xc] = uStack_1a0;
      local_170[7] = uStack_1c8;
      local_170[6] = local_1d0;
      local_170[9] = local_1b8;
      local_170[8] = uStack_1c0;
      local_170 = local_170 + 0xe;
    }
    else {
      FUN_100251438(&local_188);
    }
    *(undefined8 **)(this + 0x268) = local_170;
    ScrollCycle::AddElement(*(ScrollCycle **)(this + 0x228),pcStack_1f8);
    DlgBase::PushControllerItem((DlgBase *)this,local_1b8,true,1);
    DlgBase::PushControllerItem((DlgBase *)this,local_1b0,true,1);
    iVar12 = iVar12 + 1;
  } while (iVar12 != 0xb);
  ScrollCycle::AdjustElementParam(*(ScrollCycle **)(this + 0x228));
  pDVar10 = this + 0x228;
  pSVar8 = *(ScrollCycle **)pDVar10;
  pDVar11 = this + 0x60;
  pDVar13 = this + 8;
  pcVar5 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)pDVar11 + 0x20),"groupSub.scrollBar",
                          *(character **)pDVar13);
  ScrollCycle::RegistScrollBar(pSVar8,pcVar5,(character *)0x0);
  pSVar8 = *(ScrollCycle **)pDVar10;
  pcVar5 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)pDVar11 + 0x20),"groupSub.scrollup",
                          *(character **)pDVar13);
  pcVar7 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)pDVar11 + 0x20),"groupSub.scrolldown",
                          *(character **)pDVar13);
  ScrollCycle::RegistScrollArrow(pSVar8,pcVar5,pcVar7);
  ScrollCycle::SetItems(*(ScrollCycle **)pDVar10,0);
  *(undefined8 *)(this + 0x140) = *(undefined8 *)(*(long *)pDVar10 + 0x48);
  lVar4 = *(long *)pDVar11;
  uVar3 = RenderFX::Find(*(RenderFX **)(lVar4 + 0x20),"groupSub.selfInfo",*(character **)pDVar13);
  FUN_10024eb98(this + 0x278,lVar4,uVar3);
  local_188 = (undefined8 **)((ulong)local_188 & 0xffffffffffff0000);
  plVar9 = *(long **)(this + 0x280);
  local_200 = CONCAT62(local_200._2_6_,1);
  gameswf::tu_string::resize((tu_string *)&local_200,7);
  puVar1 = local_1f0;
  if (local_200._0_1_ != (tu_string)0xff) {
    puVar1 = (undefined8 *)((ulong)&local_200 | 1);
  }
  *puVar1 = 0x7468676965685f;
  uStack_1e8 = uStack_1e8 & 0xfffffffffe000000 | 0xffffff;
  (**(code **)(*plVar9 + 0x40))(plVar9,&local_200,&local_188);
  if (local_200._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_1f0,(long)(int)pcStack_1f8);
  }
  dVar14 = (double)gameswf::as_value::to_number((as_value *)&local_188);
  *(float *)(this + 0x2e8) = (float)dVar14 + -5.0;
  plVar9 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btn",
                                  *(character **)(this + 0x280));
  if (plVar9 != (long *)0x0) {
    local_200 = CONCAT62(local_200._2_6_,1);
    gameswf::tu_string::resize((tu_string *)&local_200,7);
    puVar1 = local_1f0;
    if (local_200._0_1_ != (tu_string)0xff) {
      puVar1 = (undefined8 *)((ulong)&local_200 | 1);
    }
    *puVar1 = 0x7468676965685f;
    uStack_1e8 = uStack_1e8 & 0xfffffffffe000000 | 0xffffff;
    (**(code **)(*plVar9 + 0x40))(plVar9,&local_200,&local_188);
    if (local_200._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_1f0,(long)(int)pcStack_1f8);
    }
    dVar14 = (double)gameswf::as_value::to_number((as_value *)&local_188);
    *(float *)(this + 0x2e8) = (float)dVar14;
  }
  (**(code **)(*(long *)this + 0xd0))(this);
  pcVar5 = *(character **)(this + 8);
  pcVar5[0x103] = (character)0x0;
  *(undefined8 *)(this + 0x148) = *(undefined8 *)(this + 0x2f0);
  *(undefined8 *)(this + 0x150) = **(undefined8 **)(*(long *)(this + 0x228) + 0x98);
  *(uint *)(this + 0x128) = *(uint *)(this + 0x128) | 0x30;
  lVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnMoreFunc",pcVar5);
  if (lVar4 != 0) {
    *(undefined1 *)(lVar4 + 0x103) = 0;
  }
  gameswf::as_value::drop_refs((as_value *)&local_188);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

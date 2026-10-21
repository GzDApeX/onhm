// ==== Init @ 100289230 ====

/* DlgPVPTopList::Init() */

void __thiscall DlgPVPTopList::Init(DlgPVPTopList *this)

{
  DlgPVPTopList *pDVar1;
  undefined *puVar2;
  undefined8 uVar3;
  void *pvVar4;
  character *pcVar5;
  character *pcVar6;
  long lVar7;
  ScrollCycle *pSVar8;
  int iVar9;
  DlgPVPTopList *pDVar10;
  DlgPVPTopList *pDVar11;
  undefined8 local_1d0;
  character *pcStack_1c8;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined8 **local_178;
  undefined8 *puStack_170;
  DlgPVPTopList *local_168;
  undefined8 *local_160;
  char acStack_158 [256];
  long local_58;
  
  puVar2 = PTR_s_instance_100f7db78;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"btnClose",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x368) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtTitle",*(character **)(this + 8)
                        );
  *(undefined8 *)(this + 0x370) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtPVPType",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x378) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnLeft",*(character **)(this + 8))
  ;
  *(undefined8 *)(this + 0x380) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"btnRight",*(character **)(this + 8)
                        );
  *(undefined8 *)(this + 0x388) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtRank",*(character **)(this + 8))
  ;
  *(undefined8 *)(this + 0x390) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtPlayerName",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x398) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtGames",*(character **)(this + 8)
                        );
  *(undefined8 *)(this + 0x3a0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtWin",*(character **)(this + 8));
  *(undefined8 *)(this + 0x3a8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtLoss",*(character **)(this + 8))
  ;
  *(undefined8 *)(this + 0x3b0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtWinRate",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x3b8) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtRating",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x3c0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"txtChampion",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x3c8) = uVar3;
  lVar7 = *(long *)(this + 0x60);
  uVar3 = RenderFX::Find(*(RenderFX **)(lVar7 + 0x20),"subSearch",*(character **)(this + 8));
  FUN_10028973c(this + 0x278,lVar7,uVar3);
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"subSearch.btnSearchName",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2d0) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"subSearch.txtVaPlayer",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2d8) = uVar3;
  std::string::assign((char *)(this + 0x2e0));
  *(undefined8 *)(this + 0x2f8) = 0;
  std::string::assign((char *)(this + 0x300));
  *(undefined2 *)(this + 0x318) = 0xff00;
  *(undefined4 *)(this + 0x31c) = 0;
  *(undefined2 *)(this + 800) = 0;
  *(undefined8 *)(this + 0x32c) = 0;
  *(undefined8 *)(this + 0x324) = 0;
  *(undefined4 *)(this + 0x334) = 0;
  std::string::assign((char *)(this + 0x338));
  *(undefined2 *)(this + 0x350) = 0xff00;
  *(undefined4 *)(this + 0x354) = 0;
  *(undefined2 *)(this + 0x358) = 0;
  *(undefined8 *)(this + 0x35c) = 0;
  *(undefined4 *)(this + 0x364) = 0;
  pvVar4 = operator_new(0x100);
  lVar7 = *(long *)(this + 0x60);
  uVar3 = RenderFX::Find(*(RenderFX **)(lVar7 + 0x20),"groupSub",*(character **)(this + 8));
  FUN_100188fb4(pvVar4,lVar7,uVar3,0,1,0,0);
  *(void **)(this + 0x228) = pvVar4;
  iVar9 = 1;
  do {
    _snprintf(acStack_158,0x100,"groupSub.scroll.sub%02d");
    local_180 = 0;
    uStack_198 = 0;
    local_1a0 = 0;
    uStack_188 = 0;
    local_190 = 0;
    uStack_1b8 = 0;
    local_1c0 = 0;
    uStack_1a8 = 0;
    local_1b0 = 0;
    pcStack_1c8 = (character *)0x0;
    local_1d0 = 0;
    lVar7 = *(long *)(this + 0x60);
    uVar3 = RenderFX::Find(*(RenderFX **)(lVar7 + 0x20),acStack_158,*(character **)(this + 8));
    FUN_10028973c(&local_1d0,lVar7,uVar3);
    local_160 = *(undefined8 **)(this + 0x268);
    local_178 = &local_160;
    puStack_170 = &local_1d0;
    local_168 = this + 0x260;
    if (local_160 < *(undefined8 **)(this + 0x270)) {
      local_160[1] = pcStack_1c8;
      *local_160 = local_1d0;
      local_160[3] = uStack_1b8;
      local_160[2] = local_1c0;
      local_160[10] = local_180;
      local_160[7] = uStack_198;
      local_160[6] = local_1a0;
      local_160[9] = uStack_188;
      local_160[8] = local_190;
      local_160[5] = uStack_1a8;
      local_160[4] = local_1b0;
      local_160 = local_160 + 0xb;
    }
    else {
      FUN_10028c0b0(&local_178);
    }
    *(undefined8 **)(this + 0x268) = local_160;
    ScrollCycle::AddElement(*(ScrollCycle **)(this + 0x228),pcStack_1c8);
    iVar9 = iVar9 + 1;
  } while (iVar9 != 9);
  ScrollCycle::AdjustElementParam(*(ScrollCycle **)(this + 0x228));
  pDVar1 = this + 0x228;
  pSVar8 = *(ScrollCycle **)pDVar1;
  pDVar11 = this + 0x60;
  pDVar10 = this + 8;
  pcVar5 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)pDVar11 + 0x20),"groupSub.scrollbar",
                          *(character **)pDVar10);
  pcVar6 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)pDVar11 + 0x20),"groupSub.btnScrollBar",
                          *(character **)pDVar10);
  ScrollCycle::RegistScrollBar(pSVar8,pcVar5,pcVar6);
  pSVar8 = *(ScrollCycle **)pDVar1;
  pcVar5 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)pDVar11 + 0x20),"groupSub.scrollup",
                          *(character **)pDVar10);
  pcVar6 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)pDVar11 + 0x20),"groupSub.scrolldown",
                          *(character **)pDVar10);
  ScrollCycle::RegistScrollArrow(pSVar8,pcVar5,pcVar6);
  ScrollCycle::SetItems(*(ScrollCycle **)pDVar1,0);
  *(undefined8 *)(this + 0x140) = *(undefined8 *)(*(long *)pDVar1 + 0x48);
  (**(code **)(*(long *)this + 0xd0))(this);
  *(undefined1 *)(*(long *)pDVar10 + 0x103) = 0;
  *(undefined8 *)(this + 0x148) = *(undefined8 *)(this + 0x368);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2d0),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x380),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x388),false,1);
  *(undefined8 *)(this + 0x150) = **(undefined8 **)(*(long *)pDVar1 + 0x98);
  *(uint *)(this + 0x128) = *(uint *)(this + 0x128) | 0x30;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

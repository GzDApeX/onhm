// ==== RegisterDisplayCallback @ 10025065c ====

/* DlgLeaderBoard::RegisterDisplayCallback(void (*)(gameswf::render_state&, void*)) */

void __thiscall
DlgLeaderBoard::RegisterDisplayCallback
          (DlgLeaderBoard *this,_func_void_render_state_ptr_void_ptr *param_1)

{
  DlgLeaderBoard *pDVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  character *pcVar4;
  long lVar5;
  long lVar6;
  int *local_80;
  int *local_78;
  undefined8 **local_70;
  int **local_68;
  DlgLeaderBoard *local_60;
  undefined8 *local_58;
  
  lVar5 = 0;
  lVar6 = 0;
  pDVar1 = this + 0x28;
  do {
    pcVar4 = *(character **)(*(long *)(this + 0x260) + lVar5 + 0x28);
    local_78 = operator_new(0x90);
    uVar2 = *(undefined8 *)(this + 0x60);
    *local_78 = (int)lVar6;
    *(undefined8 *)(local_78 + 2) = uVar2;
    *(undefined1 *)(local_78 + 4) = 0;
    local_58 = *(undefined8 **)(this + 0x30);
    local_70 = &local_58;
    local_68 = &local_78;
    local_60 = pDVar1;
    if (local_58 < *(undefined8 **)(this + 0x38)) {
      *local_58 = local_78;
      puVar3 = local_58 + 1;
    }
    else {
      FUN_100015a00(&local_70);
      puVar3 = local_58;
    }
    *(undefined8 **)(this + 0x30) = puVar3;
    RenderFX::RegisterDisplayCallback
              (*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar4,param_1,local_78);
    pcVar4 = *(character **)(*(long *)(this + 0x260) + lVar5 + 0x50);
    local_78 = operator_new(0x90);
    uVar2 = *(undefined8 *)(this + 0x60);
    *local_78 = (int)lVar6 + 100;
    *(undefined8 *)(local_78 + 2) = uVar2;
    *(undefined1 *)(local_78 + 4) = 0;
    local_58 = *(undefined8 **)(this + 0x30);
    if (local_58 < *(undefined8 **)(this + 0x38)) {
      *local_58 = local_78;
      puVar3 = local_58 + 1;
      local_70 = &local_58;
      local_68 = &local_78;
      local_60 = pDVar1;
    }
    else {
      local_70 = &local_58;
      local_68 = &local_78;
      local_60 = pDVar1;
      FUN_100015a00(&local_70);
      puVar3 = local_58;
    }
    *(undefined8 **)(this + 0x30) = puVar3;
    RenderFX::RegisterDisplayCallback
              (*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar4,param_1,local_78);
    lVar6 = lVar6 + 1;
    lVar5 = lVar5 + 0x70;
  } while (lVar6 != 10);
  pcVar4 = *(character **)(this + 0x2a0);
  local_78 = operator_new(0x90);
  uVar2 = *(undefined8 *)(this + 0x60);
  *local_78 = 200;
  *(undefined8 *)(local_78 + 2) = uVar2;
  *(undefined1 *)(local_78 + 4) = 0;
  local_58 = *(undefined8 **)(this + 0x30);
  local_70 = &local_58;
  local_68 = &local_78;
  if (local_58 < *(undefined8 **)(this + 0x38)) {
    *local_58 = local_78;
    puVar3 = local_58 + 1;
    local_60 = pDVar1;
  }
  else {
    local_60 = pDVar1;
    FUN_100015a00(&local_70);
    puVar3 = local_58;
  }
  *(undefined8 **)(this + 0x30) = puVar3;
  RenderFX::RegisterDisplayCallback
            (*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar4,param_1,local_78);
  pcVar4 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"itemIcon1",
                          *(character **)(this + 0x360));
  if (pcVar4 != (character *)0x0) {
    local_80 = operator_new(0x90);
    uVar2 = *(undefined8 *)(this + 0x60);
    *local_80 = 10000;
    *(undefined8 *)(local_80 + 2) = uVar2;
    *(undefined1 *)(local_80 + 4) = 0;
    local_58 = *(undefined8 **)(this + 0x30);
    local_70 = &local_58;
    if (local_58 < *(undefined8 **)(this + 0x38)) {
      *local_58 = local_80;
      puVar3 = local_58 + 1;
      local_68 = &local_80;
      local_60 = pDVar1;
    }
    else {
      local_68 = &local_80;
      local_60 = pDVar1;
      FUN_100015a00(&local_70);
      puVar3 = local_58;
    }
    *(undefined8 **)(this + 0x30) = puVar3;
    RenderFX::RegisterDisplayCallback
              (*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar4,param_1,local_80);
  }
  pcVar4 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"itemIcon1",
                          *(character **)(this + 0x368));
  if (pcVar4 != (character *)0x0) {
    local_80 = operator_new(0x90);
    uVar2 = *(undefined8 *)(this + 0x60);
    *local_80 = 0x2711;
    *(undefined8 *)(local_80 + 2) = uVar2;
    *(undefined1 *)(local_80 + 4) = 0;
    local_58 = *(undefined8 **)(this + 0x30);
    local_70 = &local_58;
    if (local_58 < *(undefined8 **)(this + 0x38)) {
      *local_58 = local_80;
      puVar3 = local_58 + 1;
      local_68 = &local_80;
      local_60 = pDVar1;
    }
    else {
      local_68 = &local_80;
      local_60 = pDVar1;
      FUN_100015a00(&local_70);
      puVar3 = local_58;
    }
    *(undefined8 **)(this + 0x30) = puVar3;
    RenderFX::RegisterDisplayCallback
              (*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar4,param_1,local_80);
  }
  pcVar4 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"itemIcon1",
                          *(character **)(this + 0x370));
  if (pcVar4 != (character *)0x0) {
    local_80 = operator_new(0x90);
    uVar2 = *(undefined8 *)(this + 0x60);
    *local_80 = 0x2712;
    *(undefined8 *)(local_80 + 2) = uVar2;
    *(undefined1 *)(local_80 + 4) = 0;
    local_58 = *(undefined8 **)(this + 0x30);
    local_70 = &local_58;
    if (local_58 < *(undefined8 **)(this + 0x38)) {
      *local_58 = local_80;
      puVar3 = local_58 + 1;
      local_68 = &local_80;
      local_60 = pDVar1;
    }
    else {
      local_68 = &local_80;
      local_60 = pDVar1;
      FUN_100015a00(&local_70);
      puVar3 = local_58;
    }
    *(undefined8 **)(this + 0x30) = puVar3;
    RenderFX::RegisterDisplayCallback
              (*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar4,param_1,local_80);
  }
  return;
}

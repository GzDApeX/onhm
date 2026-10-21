// ==== RegisterDisplayCallback @ 10028b930 ====

/* DlgPVPTopList::RegisterDisplayCallback(void (*)(gameswf::render_state&, void*)) */

void __thiscall
DlgPVPTopList::RegisterDisplayCallback
          (DlgPVPTopList *this,_func_void_render_state_ptr_void_ptr *param_1)

{
  DlgPVPTopList *pDVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  character *pcVar4;
  long lVar5;
  long lVar6;
  undefined4 *local_78;
  undefined8 **ppuStack_70;
  undefined4 **local_68;
  DlgPVPTopList *local_60;
  undefined8 *local_58;
  
  lVar5 = 0;
  pDVar1 = this + 0x28;
  lVar6 = 0x18;
  do {
    pcVar4 = *(character **)(*(long *)(this + 0x260) + lVar6);
    local_78 = operator_new(0x90);
    uVar2 = *(undefined8 *)(this + 0x60);
    *local_78 = (int)lVar5;
    *(undefined8 *)(local_78 + 2) = uVar2;
    *(undefined1 *)(local_78 + 4) = 0;
    local_58 = *(undefined8 **)(this + 0x30);
    ppuStack_70 = &local_58;
    local_68 = &local_78;
    local_60 = pDVar1;
    if (local_58 < *(undefined8 **)(this + 0x38)) {
      *local_58 = local_78;
      puVar3 = local_58 + 1;
    }
    else {
      FUN_100015a00(&ppuStack_70);
      puVar3 = local_58;
    }
    *(undefined8 **)(this + 0x30) = puVar3;
    RenderFX::RegisterDisplayCallback
              (*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar4,param_1,local_78);
    lVar5 = lVar5 + 1;
    lVar6 = lVar6 + 0x58;
  } while (lVar5 != 8);
  pcVar4 = *(character **)(this + 0x290);
  local_78 = operator_new(0x90);
  uVar2 = *(undefined8 *)(this + 0x60);
  *local_78 = 8;
  *(undefined8 *)(local_78 + 2) = uVar2;
  *(undefined1 *)(local_78 + 4) = 0;
  local_58 = *(undefined8 **)(this + 0x30);
  ppuStack_70 = &local_58;
  local_68 = &local_78;
  if (local_58 < *(undefined8 **)(this + 0x38)) {
    *local_58 = local_78;
    puVar3 = local_58 + 1;
    local_60 = pDVar1;
  }
  else {
    local_60 = pDVar1;
    FUN_100015a00(&ppuStack_70);
    puVar3 = local_58;
  }
  *(undefined8 **)(this + 0x30) = puVar3;
  RenderFX::RegisterDisplayCallback
            (*(RenderFX **)(*(long *)(this + 0x60) + 0x20),pcVar4,param_1,local_78);
  return;
}

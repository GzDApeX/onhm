// ==== RegisterDisplayCallback @ 100378984 ====

/* CPageAuction::RegisterDisplayCallback(void (*)(gameswf::render_state&, void*)) */

void __thiscall
CPageAuction::RegisterDisplayCallback
          (CPageAuction *this,_func_void_render_state_ptr_void_ptr *param_1)

{
  long lVar1;
  undefined *puVar2;
  character *pcVar3;
  undefined8 *puVar4;
  BaseBag *pBVar5;
  CPageAuction *pCVar6;
  undefined4 *local_b8;
  undefined8 **ppuStack_b0;
  undefined4 **local_a8;
  CPageAuction *local_a0;
  undefined8 *local_98;
  char local_90 [72];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_90[0x28] = '\0';
  local_90[0x29] = '\0';
  local_90[0x2a] = '\0';
  local_90[0x2b] = '\0';
  local_90[0x2c] = '\0';
  local_90[0x2d] = '\0';
  local_90[0x2e] = '\0';
  local_90[0x2f] = '\0';
  local_90[0x20] = '\0';
  local_90[0x21] = '\0';
  local_90[0x22] = '\0';
  local_90[0x23] = '\0';
  local_90[0x24] = '\0';
  local_90[0x25] = '\0';
  local_90[0x26] = '\0';
  local_90[0x27] = '\0';
  local_90[0x38] = '\0';
  local_90[0x39] = '\0';
  local_90[0x3a] = '\0';
  local_90[0x3b] = '\0';
  local_90[0x3c] = '\0';
  local_90[0x3d] = '\0';
  local_90[0x3e] = '\0';
  local_90[0x3f] = '\0';
  local_90[0x30] = '\0';
  local_90[0x31] = '\0';
  local_90[0x32] = '\0';
  local_90[0x33] = '\0';
  local_90[0x34] = '\0';
  local_90[0x35] = '\0';
  local_90[0x36] = '\0';
  local_90[0x37] = '\0';
  local_90[8] = '\0';
  local_90[9] = '\0';
  local_90[10] = '\0';
  local_90[0xb] = '\0';
  local_90[0xc] = '\0';
  local_90[0xd] = '\0';
  local_90[0xe] = '\0';
  local_90[0xf] = '\0';
  local_90[0] = '\0';
  local_90[1] = '\0';
  local_90[2] = '\0';
  local_90[3] = '\0';
  local_90[4] = '\0';
  local_90[5] = '\0';
  local_90[6] = '\0';
  local_90[7] = '\0';
  local_90[0x18] = '\0';
  local_90[0x19] = '\0';
  local_90[0x1a] = '\0';
  local_90[0x1b] = '\0';
  local_90[0x1c] = '\0';
  local_90[0x1d] = '\0';
  local_90[0x1e] = '\0';
  local_90[0x1f] = '\0';
  local_90[0x10] = '\0';
  local_90[0x11] = '\0';
  local_90[0x12] = '\0';
  local_90[0x13] = '\0';
  local_90[0x14] = '\0';
  local_90[0x15] = '\0';
  local_90[0x16] = '\0';
  local_90[0x17] = '\0';
  _sprintf(local_90,"bagdragdisplaycallback%02d");
  puVar2 = PTR_s_instance_100f7db78;
  pCVar6 = this + 8;
  pBVar5 = *(BaseBag **)(this + 0x3c8);
  pcVar3 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),local_90,
                          *(character **)pCVar6);
  BaseBag::RegisterDisplayCallback(pBVar5,param_1,0,pcVar3);
  _sprintf(local_90,"bagdragdisplaycallback%02d");
  pBVar5 = *(BaseBag **)(this + 0x3d0);
  pcVar3 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),local_90,*(character **)pCVar6);
  BaseBag::RegisterDisplayCallback(pBVar5,param_1,0x11,pcVar3);
  _sprintf(local_90,"bagdragdisplaycallback%02d");
  pBVar5 = *(BaseBag **)(this + 0x3d8);
  pcVar3 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),local_90,*(character **)pCVar6);
  BaseBag::RegisterDisplayCallback(pBVar5,param_1,0x22,pcVar3);
  local_b8 = operator_new(0x90);
  lVar1 = 0;
  if (*(long *)puVar2 != 0) {
    lVar1 = *(long *)puVar2 + 8;
  }
  *local_b8 = 0x33;
  *(long *)(local_b8 + 2) = lVar1;
  *(undefined1 *)(local_b8 + 4) = 0;
  local_a0 = this + 0x28;
  local_98 = *(undefined8 **)(this + 0x30);
  ppuStack_b0 = &local_98;
  local_a8 = &local_b8;
  if (local_98 < *(undefined8 **)(this + 0x38)) {
    *local_98 = local_b8;
    puVar4 = local_98 + 1;
  }
  else {
    FUN_100015a00(&ppuStack_b0);
    puVar4 = local_98;
  }
  *(undefined8 **)(this + 0x30) = puVar4;
  RenderFX::RegisterDisplayCallback
            (*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(this + 0x458),param_1,local_b8);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

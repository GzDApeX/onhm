// ==== RegisterDisplayCallback @ 10037b5fc ====

/* CPageAuctionList::RegisterDisplayCallback(void (*)(gameswf::render_state&, void*)) */

void __thiscall
CPageAuctionList::RegisterDisplayCallback
          (CPageAuctionList *this,_func_void_render_state_ptr_void_ptr *param_1)

{
  long lVar1;
  undefined *puVar2;
  long lVar3;
  undefined8 *puVar4;
  long lVar5;
  long lVar6;
  int *local_78;
  undefined8 **ppuStack_70;
  int **local_68;
  CPageAuctionList *local_60;
  undefined8 *local_58;
  
  puVar2 = PTR_s_instance_100f7db78;
  lVar5 = 0;
  do {
    lVar6 = *(long *)(*(long *)(this + 0x630) + lVar5 * 8);
    local_78 = operator_new(0x90);
    lVar3 = *(long *)puVar2;
    lVar1 = 0;
    if (lVar3 != 0) {
      lVar1 = lVar3 + 8;
    }
    *local_78 = (int)lVar5 + 0x3b;
    *(long *)(local_78 + 2) = lVar1;
    *(undefined1 *)(local_78 + 4) = 0;
    local_58 = *(undefined8 **)(this + 0x30);
    ppuStack_70 = &local_58;
    local_68 = &local_78;
    local_60 = this + 0x28;
    if (local_58 < *(undefined8 **)(this + 0x38)) {
      *local_58 = local_78;
      puVar4 = local_58 + 1;
    }
    else {
      FUN_100015a00(&ppuStack_70);
      puVar4 = local_58;
    }
    *(undefined8 **)(this + 0x30) = puVar4;
    RenderFX::RegisterDisplayCallback
              (*(RenderFX **)(*(long *)puVar2 + 0x28),*(character **)(lVar6 + 0x80),param_1,local_78
              );
    lVar5 = lVar5 + 1;
  } while (lVar5 != 8);
  return;
}

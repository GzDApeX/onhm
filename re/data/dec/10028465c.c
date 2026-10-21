// ==== ServerOPCodeCallback @ 10028465c ====

/* WARNING: Type propagation algorithm not settling */
/* DlgOPCodeInfo::ServerOPCodeCallback(void*) */

void __thiscall DlgOPCodeInfo::ServerOPCodeCallback(DlgOPCodeInfo *this,void *param_1)

{
  long lVar1;
  long *plVar2;
  long *plVar3;
  undefined4 uVar4;
  undefined **local_180;
  undefined8 local_178;
  undefined1 *puStack_170;
  undefined8 local_168;
  long lStack_160;
  undefined8 local_158;
  undefined2 local_150;
  undefined4 local_14c [65];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lStack_160 = 0;
  local_168 = 0;
  local_150 = (undefined2)*(undefined4 *)(*(long *)(this + 600) + 0x10);
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_180 = &PTR_FUN_100e709f8;
  if (*(int *)param_1 == 2) {
    local_14c[0]._0_1_ = 1;
  }
  else {
    if (*(int *)param_1 != 4) {
      uVar4 = *(undefined4 *)(*(long *)(this + 0x270) + 0x10);
      local_158 = 4;
      goto LAB_100284738;
    }
    local_14c[0]._0_1_ = 0;
  }
  lStack_160 = 1;
  uVar4 = *(undefined4 *)(*(long *)(this + 0x270) + 0x10);
  local_158 = 5;
LAB_100284738:
  local_178 = 0x100;
  *(undefined4 *)((long)local_14c + lStack_160) = uVar4;
  lStack_160 = lStack_160 + 4;
  puStack_170 = (undefined1 *)local_14c;
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_180);
  plVar3 = *(long **)(this + 600);
  lVar1 = *plVar3;
  plVar2 = (long *)plVar3[1];
  *(long **)(lVar1 + 8) = plVar2;
  *plVar2 = lVar1;
  *(long *)(this + 0x268) = *(long *)(this + 0x268) + -1;
  operator_delete(plVar3);
  plVar3 = *(long **)(this + 0x270);
  lVar1 = *plVar3;
  plVar2 = (long *)plVar3[1];
  *(long **)(lVar1 + 8) = plVar2;
  *plVar2 = lVar1;
  *(long *)(this + 0x280) = *(long *)(this + 0x280) + -1;
  operator_delete(plVar3);
  *(undefined4 *)param_1 = 0x68;
  local_180 = &PTR_FUN_100e709f8;
  if ((puStack_170 != (undefined1 *)0x0) && ((undefined4 *)puStack_170 != local_14c)) {
    operator_delete__(puStack_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

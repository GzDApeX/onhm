// ==== ShowMsgBox @ 100175628 ====

/* CArena::ShowMsgBox(CArena::type_msg_arena, bool) */

void __thiscall CArena::ShowMsgBox(CArena *this,int param_2,ulong param_3)

{
  int iVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  DlgMsgBox *this_00;
  long lVar4;
  undefined4 uVar5;
  
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  if (lVar4 == 0) {
    return;
  }
  if ((param_3 & 1) == 0) {
    if (param_2 == -1) {
      return;
    }
    this_00 = *(DlgMsgBox **)(lVar4 + 0x3d0);
    if (this_00 == (DlgMsgBox *)0x0) {
      return;
    }
    iVar1 = (**(code **)(*(long *)this_00 + 0xa0))(this_00);
    if (iVar1 == 0) {
      return;
    }
    if ((param_2 != 2) && (*(int *)(this + 0x418) != param_2)) {
      return;
    }
    DlgMsgBox::CancelMsg(this_00,this);
    uVar5 = 0xffffffff;
  }
  else if (param_2 == 1) {
    if (*(int *)this != 3) {
      return;
    }
    puVar2 = operator_new(0x20);
    *puVar2 = &PTR_FUN_100e7bee8;
    puVar2[1] = MsgBoxCallback;
    puVar2[2] = 0;
    puVar2[3] = this;
    lVar4 = *(long *)(lVar4 + 0x3d0);
    if (lVar4 == 0) {
      return;
    }
    uVar3 = CStringManager::GetString(0x429);
    uVar5 = 1;
    DlgMsgBox::ShowMsg(lVar4,uVar3,puVar2,6,2,0,0,1,1,"","",0,0x10,DAT_100fe3360,DAT_100fe3360,0);
  }
  else {
    if (param_2 != 0) {
      return;
    }
    if (*(int *)this != 1) {
      return;
    }
    puVar2 = operator_new(0x20);
    *puVar2 = &PTR_FUN_100e7bee8;
    puVar2[1] = MsgBoxCallback;
    puVar2[2] = 0;
    puVar2[3] = this;
    lVar4 = *(long *)(lVar4 + 0x3d0);
    if (lVar4 == 0) {
      return;
    }
    uVar3 = CStringManager::GetString(0x429);
    DlgMsgBox::ShowMsg(lVar4,uVar3,puVar2,6,2,0,0,1,1,"","",0,0x10,DAT_100fe3360,DAT_100fe3360,0);
    uVar5 = 0;
  }
  *(undefined4 *)(this + 0x418) = uVar5;
  return;
}
